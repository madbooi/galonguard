/*
 * GalonGuard — Bench Prototype Firmware (ESP32 DevKit V1)
 * Author: Sammy Alimam (Bali, Indonesia)
 *
 * Libraries to install in Arduino IDE (Library Manager):
 *   1. Adafruit NeoPixel (by Adafruit)
 *   2. ESP32 Board Package (by Espressif Systems)
 *
 * Wiring summary (see WIRING.md):
 *   - GUVA-S12SD OUT  -> GPIO 34 (ADC1, 3.3V native)
 *   - Turbidity A0    -> 10k/20k divider -> GPIO 35 (ADC1)
 *   - YF-S201 Yellow  -> 10k/20k divider -> GPIO 27 (Interrupt)
 *   - WS2812B DIN     -> 330 ohm -> GPIO 26 (12-LED Ring)
 *
 * Live Phone QR Demo:
 *   1. Connect phone to Wi-Fi: "GalonGuard-Demo" (pass: "galonguard")
 *   2. Open http://192.168.4.1 (or print a QR code for http://192.168.4.1)
 */

#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

// --- Pin Definitions ---
constexpr uint8_t PIN_UV        = 34;
constexpr uint8_t PIN_TURBIDITY = 35;
constexpr uint8_t PIN_FLOW      = 27;
constexpr uint8_t PIN_LED_RING  = 26;
constexpr uint8_t NUM_LEDS      = 12;

// --- Calibration Thresholds (Tune via Serial Monitor @ 115200 baud) ---
// GUVA-S12SD: ~0 mV dark, ~150-900 mV under UV flashlight/lamp
constexpr int UV_MIN_SAFE_MV       = 120;   // Below this = UV-C lamp fault
// Turbidity sensor (via 10k/20k divider): ~2600-2900 mV in clean water, drops as water gets cloudy
constexpr int TURBIDITY_MIN_CLR_MV = 2100;  // Below this = cloudy / fouled sleeve
// YF-S201 calibration: ~7.5 pulses per second per L/min
constexpr float FLOW_PULSES_PER_LPM = 7.5f;

// --- Wi-Fi SoftAP Credentials ---
const char* AP_SSID = "GalonGuard-Demo";
const char* AP_PASS = "galonguard";

Adafruit_NeoPixel ring(NUM_LEDS, PIN_LED_RING, NEO_GRB + NEO_KHZ800);
WebServer server(80);

// --- Flow Interrupt State ---
volatile uint32_t flowPulseCount = 0;
unsigned long lastSampleMs = 0;

// --- Live Telemetry State ---
int uvMv = 0;
int turbMv = 0;
float flowLpm = 0.0f;
float estNtu = 0.5f;
bool uvOk = false;
bool clarityOk = false;
String statusCode = "FAULT_UV";
String statusTitle = "UV-C Lamp Fault";
String statusDetail = "UV irradiance below safe threshold";

void IRAM_ATTR onFlowPulse() {
  flowPulseCount++;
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

  // Read flow pulses safely
  noInterrupts();
  uint32_t pulses = flowPulseCount;
  flowPulseCount = 0;
  interrupts();
  flowLpm = (pulses / dtSec) / FLOW_PULSES_PER_LPM;

  // Read analog optical sensors (mV)
  uvMv = readAveragedMilliVolts(PIN_UV);
  turbMv = readAveragedMilliVolts(PIN_TURBIDITY);

  // Rough bench NTU mapping (higher mV = clearer water)
  if (turbMv >= 2600) {
    estNtu = 0.6f;
  } else if (turbMv <= 1200) {
    estNtu = 9.5f;
  } else {
    estNtu = 0.6f + ((2600.0f - turbMv) / 1400.0f) * 8.9f;
  }

  uvOk = (uvMv >= UV_MIN_SAFE_MV);
  clarityOk = (turbMv >= TURBIDITY_MIN_CLR_MV);

  if (uvOk && clarityOk) {
    statusCode = "SAFE";
    statusTitle = "Verified Safe";
    statusDetail = "UV-C active · Water clear";
    setRingColor(0, 180, 75);    // Safe Green
  } else if (!uvOk) {
    statusCode = "FAULT_UV";
    statusTitle = "UV-C Lamp Fault";
    statusDetail = "UV irradiance below safe threshold — replace or inspect lamp";
    setRingColor(210, 25, 20);   // Fault Red
  } else {
    statusCode = "FAULT_TURB";
    statusTitle = "Filter Check Needed";
    statusDetail = "Cloudy water or fouled quartz sleeve detected";
    setRingColor(210, 25, 20);   // Fault Red
  }

  // Calibration output for Serial Monitor (115200 baud)
  Serial.printf("UV: %4d mV (%s) | Turb: %4d mV (~%.1f NTU, %s) | Flow: %.2f L/min | State: %s\n",
                uvMv, uvOk ? "OK" : "LOW",
                turbMv, estNtu, clarityOk ? "CLR" : "CLOUDY",
                flowLpm, statusCode.c_str());
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>GalonGuard Live Status</title>
<style>
  :root { --bg:#F4F7F6; --ink:#0F1F22; --muted:#445A5E; --safe:#0F7B4D; --fault:#C22E24; }
  * { box-sizing:border-box; }
  body { margin:0; font-family:system-ui,-apple-system,sans-serif; background:var(--bg); color:var(--ink); padding:20px; }
  main { max-width:420px; margin:0 auto; display:grid; gap:16px; }
  header { display:flex; justify-content:space-between; align-items:baseline; }
  h1 { margin:0; font-size:1.35rem; }
  .depot { font-size:.85rem; color:var(--muted); }
  .banner { padding:20px; border-radius:12px; color:#fff; background:var(--safe); transition:background .2s; }
  .banner.fault { background:var(--fault); }
  .banner h2 { margin:0; font-size:1.5rem; }
  .banner p { margin:6px 0 0; font-size:.95rem; opacity:.95; }
  .grid { display:grid; grid-template-columns:1fr 1fr; gap:12px; }
  .card { background:#fff; border:1px solid #C5D3D5; border-radius:10px; padding:14px; }
  .label { font-size:.8rem; color:var(--muted); }
  .val { font-size:1.35rem; font-weight:700; margin-top:4px; }
  footer { font-size:.8rem; color:var(--muted); line-height:1.4; }
</style>
</head>
<body>
<main>
  <header>
    <h1>GalonGuard</h1>
    <span class="depot">Bench Prototype · Live</span>
  </header>
  <section id="banner" class="banner">
    <h2 id="title">Connecting...</h2>
    <p id="detail">Reading ESP32 sensors</p>
  </section>
  <section class="grid">
    <div class="card"><div class="label">UV Sensor</div><div class="val" id="uv">-- mV</div></div>
    <div class="card"><div class="label">Clarity (Est.)</div><div class="val" id="ntu">-- NTU</div></div>
    <div class="card"><div class="label">Water Flow</div><div class="val" id="flow">-- L/min</div></div>
    <div class="card"><div class="label">Turbidity Raw</div><div class="val" id="turb">-- mV</div></div>
  </section>
  <footer>Physical-layer UV-C, clarity, and flow monitor. Complements (does not replace) Kemenkes SLHS lab testing.</footer>
</main>
<script>
async function poll() {
  try {
    const r = await fetch('/api/status', { cache: 'no-store' });
    const d = await r.json();
    const b = document.getElementById('banner');
    b.className = 'banner' + (d.status === 'SAFE' ? '' : ' fault');
    document.getElementById('title').textContent = d.title;
    document.getElementById('detail').textContent = d.detail;
    document.getElementById('uv').textContent = d.uvMv + ' mV';
    document.getElementById('ntu').textContent = d.ntu.toFixed(1) + ' NTU';
    document.getElementById('flow').textContent = d.flowLpm.toFixed(1) + ' L/min';
    document.getElementById('turb').textContent = d.turbMv + ' mV';
  } catch (e) {}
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
  String json = "{";
  json += "\"status\":\"" + statusCode + "\",";
  json += "\"title\":\"" + statusTitle + "\",";
  json += "\"detail\":\"" + statusDetail + "\",";
  json += "\"uvMv\":" + String(uvMv) + ",";
  json += "\"turbMv\":" + String(turbMv) + ",";
  json += "\"ntu\":" + String(estNtu, 2) + ",";
  json += "\"flowLpm\":" + String(flowLpm, 2);
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  pinMode(PIN_FLOW, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, RISING);

  ring.begin();
  ring.setBrightness(55);  // Safe USB power draw
  setRingColor(20, 60, 140); // Boot blue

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
