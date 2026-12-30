/*
 * GalonGuard v2 — Bench Prototype Firmware (ESP32 DevKit V1)
 * Author: Sammy Alimam (Bali, Indonesia)
 *
 * Architecture:
 *   1. SCT-013 AC Current Clamp (GPIO 34, ADC1) -> detects UV ballast ON/OFF non-invasively
 *   2. Onboard EEPROM / Preferences Counter     -> tracks 9,000-hour UV-C germicidal lamp life
 *   3. Inline Optical Turbidity (GPIO 35, ADC1) -> detects cloudy water (>2.0 NTU)
 *   4. Inline YF-S201 Flow (GPIO 27, Interrupt) -> checks dispense flow speed for UV dose
 *   5. WS2812B 12-LED Ring (GPIO 26) + Live Wi-Fi QR Heartbeat Page (http://192.168.4.1)
 *
 * Libraries (Arduino IDE Library Manager):
 *   - Adafruit NeoPixel (by Adafruit)
 *   - ESP32 Board Package (by Espressif Systems)
 */

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Adafruit_NeoPixel.h>

// --- Pin Definitions ---
constexpr uint8_t PIN_CT_CLAMP  = 34; // SCT-013-010/030 (1.65V biased)
constexpr uint8_t PIN_TURBIDITY = 35; // Via 10k/20k divider
constexpr uint8_t PIN_FLOW      = 27; // Via 10k/20k divider
constexpr uint8_t PIN_LED_RING  = 26;
constexpr uint8_t NUM_LEDS      = 12;

// --- Calibration Thresholds (Tune via Serial Monitor @ 115200 baud) ---
// SCT-013 peak-to-peak mV threshold when UV ballast / bench test lamp is ON
constexpr int CT_MIN_ACTIVE_PP_MV  = 18;    // Below this = UV ballast OFF / dead bulb
constexpr uint32_t LAMP_MAX_HOURS  = 9000;  // Standard germicidal UV-C lamp lifespan
// Turbidity (via 10k/20k divider): ~2600-2900 mV in clean water, drops in cloudy water
constexpr int TURBIDITY_MIN_CLR_MV = 2100;  // Below this = cloudy water (>2 NTU)
// YF-S201: ~7.5 pulses/sec per L/min
constexpr float FLOW_PULSES_PER_LPM = 7.5f;
constexpr float FLOW_MAX_UV_LPM     = 12.0f; // Max safe flow for 12 GPM UV dose

const char* AP_SSID = "GalonGuard-Demo";
const char* AP_PASS = "galonguard";

Adafruit_NeoPixel ring(NUM_LEDS, PIN_LED_RING, NEO_GRB + NEO_KHZ800);
WebServer server(80);
Preferences prefs;

volatile uint32_t flowPulseCount = 0;
unsigned long lastSampleMs = 0;
unsigned long lastSaveMs = 0;

// Live Telemetry
int ctPeakToPeakMv = 0;
int turbMv = 0;
float flowLpm = 0.0f;
float estNtu = 0.6f;
uint32_t lampRunSeconds = 0;

bool ballastOn = false;
bool lampLifeOk = true;
bool clarityOk = false;
bool flowOk = true;

String statusCode = "FAULT_UV";
String statusTitle = "UV Maintenance Needed";
String statusDetail = "UV ballast off or lamp past 9,000h";

void IRAM_ATTR onFlowPulse() {
  flowPulseCount++;
}

// Samples ~2 full 50Hz AC cycles (40ms) to measure SCT-013 peak-to-peak mV
int readCtPeakToPeakMv() {
  int minMv = 4095;
  int maxMv = 0;
  unsigned long start = millis();
  while (millis() - start < 45) {
    int v = analogReadMilliVolts(PIN_CT_CLAMP);
    if (v < minMv) minMv = v;
    if (v > maxMv) maxMv = v;
  }
  return maxMv - minMv;
}

int readAveragedMilliVolts(uint8_t pin, uint8_t samples = 16) {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < samples; i++) {
    sum += analogReadMilliVolts(pin);
    delay(2);
  }
  return static_cast<int>(sum / samples);
}

void setRingColor(uint8_t r, uint8_t g, uint8_t b) {
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    ring.setPixelColor(i, ring.Color(r, g, b));
  }
  ring.show();
}

void updateSensors() {
  unsigned long now = millis();
  if (now - lastSampleMs < 1000) return;

  float dtSec = (now - lastSampleMs) / 1000.0f;
  lastSampleMs = now;

  noInterrupts();
  uint32_t pulses = flowPulseCount;
  flowPulseCount = 0;
  interrupts();
  flowLpm = (pulses / dtSec) / FLOW_PULSES_PER_LPM;

  ctPeakToPeakMv = readCtPeakToPeakMv();
  turbMv = readAveragedMilliVolts(PIN_TURBIDITY);

  ballastOn = (ctPeakToPeakMv >= CT_MIN_ACTIVE_PP_MV);
  if (ballastOn) {
    lampRunSeconds += static_cast<uint32_t>(dtSec);
    // Persist runtime every 10 minutes to protect flash wear
    if (now - lastSaveMs >= 600000UL) {
      prefs.putULong("lampSec", lampRunSeconds);
      lastSaveMs = now;
    }
  }

  uint32_t lampHours = lampRunSeconds / 3600UL;
  lampLifeOk = (lampHours < LAMP_MAX_HOURS);
  clarityOk  = (turbMv >= TURBIDITY_MIN_CLR_MV);
  flowOk     = (flowLpm <= FLOW_MAX_UV_LPM);

  if (turbMv >= 2600) {
    estNtu = 0.6f;
  } else if (turbMv <= 1200) {
    estNtu = 9.5f;
  } else {
    estNtu = 0.6f + ((2600.0f - turbMv) / 1400.0f) * 8.9f;
  }

  if (ballastOn && lampLifeOk && clarityOk && flowOk) {
    statusCode = "ACTIVE";
    statusTitle = "UV & Filtration Active";
    statusDetail = "UV ballast on · Water clear · Live heartbeat";
    setRingColor(0, 180, 75);
  } else if (!ballastOn || !lampLifeOk) {
    statusCode = "FAULT_UV";
    statusTitle = "UV Maintenance Needed";
    statusDetail = !ballastOn ? "UV ballast power off — check bulb/ballast" : "UV lamp exceeded 9,000h lifespan";
    setRingColor(210, 25, 20);
  } else if (!clarityOk) {
    statusCode = "FAULT_TURB";
    statusTitle = "Filter Flush Needed";
    statusDetail = "Cloudy water (>2.0 NTU) detected in inline manifold";
    setRingColor(210, 25, 20);
  } else {
    statusCode = "FAULT_FLOW";
    statusTitle = "Flow Rate Too High";
    statusDetail = "Dispense speed exceeds safe UV exposure dose";
    setRingColor(210, 25, 20);
  }

  Serial.printf("CT_PP: %3d mV (%s) | Lamp: %lu/%luh | Turb: %4d mV (~%.1f NTU) | Flow: %.2f L/min | %s\n",
                ctPeakToPeakMv, ballastOn ? "ON " : "OFF",
                static_cast<unsigned long>(lampHours), static_cast<unsigned long>(LAMP_MAX_HOURS),
                turbMv, estNtu, flowLpm, statusCode.c_str());
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>GalonGuard Live Heartbeat</title>
<style>
  :root { --bg:#F4F7F6; --ink:#0F1F22; --muted:#445A5E; --safe:#0F7B4D; --fault:#C22E24; --off:#5A6B6E; }
  * { box-sizing:border-box; }
  body { margin:0; font-family:system-ui,-apple-system,sans-serif; background:var(--bg); color:var(--ink); padding:20px; }
  main { max-width:420px; margin:0 auto; display:grid; gap:14px; }
  header { display:flex; justify-content:space-between; align-items:baseline; }
  h1 { margin:0; font-size:1.35rem; }
  .depot { font-size:.82rem; color:var(--muted); }
  .banner { padding:20px; border-radius:12px; color:#fff; background:var(--safe); transition:background .2s; }
  .banner.fault { background:var(--fault); }
  .banner.offline { background:var(--off); }
  .banner h2 { margin:0; font-size:1.4rem; }
  .banner p { margin:6px 0 0; font-size:.92rem; opacity:.95; }
  .grid { display:grid; grid-template-columns:1fr 1fr; gap:10px; }
  .card { background:#fff; border:1px solid #C5D3D5; border-radius:10px; padding:12px; }
  .label { font-size:.78rem; color:var(--muted); }
  .val { font-size:1.25rem; font-weight:700; margin-top:4px; }
  .check { background:#E8EFEF; border-radius:10px; padding:12px; font-size:.84rem; color:var(--ink); line-height:1.45; }
  footer { font-size:.78rem; color:var(--muted); line-height:1.4; }
</style>
</head>
<body>
<main>
  <header>
    <h1>GalonGuard</h1>
    <span class="depot" id="hb">Connecting...</span>
  </header>
  <section id="banner" class="banner">
    <h2 id="title">Connecting...</h2>
    <p id="detail">Reading inline manifold &amp; UV ballast</p>
  </section>
  <section class="grid">
    <div class="card"><div class="label">UV Ballast</div><div class="val" id="uv">--</div></div>
    <div class="card"><div class="label">Lamp Life</div><div class="val" id="hrs">-- h</div></div>
    <div class="card"><div class="label">Clarity (Est.)</div><div class="val" id="ntu">-- NTU</div></div>
    <div class="card"><div class="label">Dispense Flow</div><div class="val" id="flow">-- L/min</div></div>
  </section>
  <section class="check">
    <strong>Customer check:</strong> Inspect filling nozzle &amp; cap seal, and confirm the monthly Kemenkes SLHS lab certificate on the wall.
  </section>
  <footer>Monitors UV ballast power, 9,000h lamp life, clarity, and flow. Complements — does not replace — Kemenkes SLHS lab testing.</footer>
</main>
<script>
let lastOk = Date.now();
async function poll() {
  try {
    const r = await fetch('/api/status', { cache: 'no-store' });
    const d = await r.json();
    lastOk = Date.now();
    const b = document.getElementById('banner');
    b.className = 'banner' + (d.status === 'ACTIVE' ? '' : ' fault');
    document.getElementById('hb').textContent = 'Live · just now';
    document.getElementById('title').textContent = d.title;
    document.getElementById('detail').textContent = d.detail;
    document.getElementById('uv').textContent = d.ballastOn ? 'ON (' + d.ctMv + 'mV)' : 'OFF';
    document.getElementById('hrs').textContent = d.lampHours + ' / 9000h';
    document.getElementById('ntu').textContent = d.ntu.toFixed(1) + ' NTU';
    document.getElementById('flow').textContent = d.flowLpm.toFixed(1) + ' L/min';
  } catch (e) {
    if (Date.now() - lastOk > 4000) {
      document.getElementById('banner').className = 'banner offline';
      document.getElementById('hb').textContent = 'Offline';
      document.getElementById('title').textContent = 'Monitor Offline';
      document.getElementById('detail').textContent = 'No live signal — cannot verify UV status';
    }
  }
}
poll();
setInterval(poll, 1000);
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleStatusApi() {
  uint32_t lampHours = lampRunSeconds / 3600UL;
  String json = "{";
  json += "\"status\":\"" + statusCode + "\",";
  json += "\"title\":\"" + statusTitle + "\",";
  json += "\"detail\":\"" + statusDetail + "\",";
  json += "\"ballastOn\":" + String(ballastOn ? "true" : "false") + ",";
  json += "\"ctMv\":" + String(ctPeakToPeakMv) + ",";
  json += "\"lampHours\":" + String(lampHours) + ",";
  json += "\"ntu\":" + String(estNtu, 2) + ",";
  json += "\"flowLpm\":" + String(flowLpm, 2);
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  prefs.begin("galonguard", false);
  lampRunSeconds = prefs.getULong("lampSec", 0);

  pinMode(PIN_FLOW, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, RISING);

  ring.begin();
  ring.setBrightness(55);
  setRingColor(20, 60, 140);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("GalonGuard AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/api/status", handleStatusApi);
  server.begin();
}

void loop() {
  server.handleClient();
  updateSensors();
}
