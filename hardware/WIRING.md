# GalonGuard — ESP32 Wiring Guide

## Pin Mapping Table (ESP32 DevKit V1)

| Module | Module Pin | Connect To | Protection / Note |
| :--- | :--- | :--- | :--- |
| **GUVA-S12SD (UV)** | `VCC` | `3V3` | Native 3.3V sensor |
| **GUVA-S12SD (UV)** | `GND` | `GND` | Common ground |
| **GUVA-S12SD (UV)** | `OUT` | `GPIO 34` (ADC1_CH6) | Direct (output stays <1.2V) |
| **Turbidity Module** | `VCC` | `VIN` (5V USB) | Needs 5V for IR LED + op-amp |
| **Turbidity Module** | `GND` | `GND` | Common ground |
| **Turbidity Module** | `A0` (Analog) | **10kΩ → `GPIO 35` ← 20kΩ → `GND`** | **5V → 3.3V divider required** (set switch on board to `A`) |
| **YF-S201 (Flow)** | Red (`VCC`) | `VIN` (5V USB) | Needs 5V |
| **YF-S201 (Flow)** | Black (`GND`) | `GND` | Common ground |
| **YF-S201 (Flow)** | Yellow (`SIG`) | **10kΩ → `GPIO 27` ← 20kΩ → `GND`** | **5V → 3.3V divider required** |
| **WS2812B 12-LED Ring** | `5V` | `VIN` (5V USB) | Keep brightness ≤ 60/255 when USB-powered |
| **WS2812B 12-LED Ring** | `GND` | `GND` | Common ground |
| **WS2812B 12-LED Ring** | `DIN` | **330Ω → `GPIO 26`** | Series resistor protects first LED |

---

## Voltage Divider Wiring (Use for BOTH Turbidity `A0` and YF-S201 `Yellow`)

```text
Sensor 5V Output ──[ 10kΩ ]──┬──> ESP32 GPIO (35 or 27)
                             │
                          [ 20kΩ ]
                             │
                            GND
```

*Math check:* `5.0V × (20kΩ / (10kΩ + 20kΩ)) = 3.33V` max at the ESP32 pin.

---

## Quick 3-Minute Bench Test Sequence (For Your Competition Video)

1. Plug ESP32 into laptop/powerbank via USB.
2. Connect your phone to Wi-Fi network **`GalonGuard-Demo`** (password: `galonguard`).
3. Open **`http://192.168.4.1`** on your phone (or scan a printed QR code pointing to `http://192.168.4.1`).
4. **Green State:** Shine the UV test flashlight into the light-tight PVC hood + dip the turbidity probe in clean tap water → LED ring turns **SOLID GREEN**, phone shows **VERIFIED SAFE**.
5. **Fault #1 (Silent UV-C Burnout):** Turn off or block the UV flashlight → within 1 second, LED ring flips **SOLID RED**, phone flips to **UV-C LAMP FAULT**.
6. **Fault #2 (Cloudy Water / Fouled Sleeve):** Dip the turbidity probe into water mixed with 2 drops of milk or coffee → LED ring flips **SOLID RED**, phone flips to **HIGH TURBIDITY / CHECK FILTER**.
