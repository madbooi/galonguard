# GalonGuard — ESP32 Wiring Guide (v2: SCT-013 + Inline Turbidity/Flow)

## Pin Mapping Table (ESP32 DevKit V1)

| Module | Module Pin | Connect To | Protection / Note |
| :--- | :--- | :--- | :--- |
| **SCT-013-010 / 030 (UV Ballast Clamp)** | Tip (`3.5mm jack`) | `GPIO 34` (ADC1_CH6) | Voltage-output CT (1V RMS max, built-in burden resistor) |
| **SCT-013-010 / 030** | Sleeve (`3.5mm jack`) | **1.65V Bias Midpoint** (`3V3 —[10kΩ]—┬—[10kΩ]— GND`) | Centers AC sine wave at 1.65V so ESP32 reads both halves safely |
| **Turbidity Module** | `VCC` / `GND` | `VIN` (5V USB) / `GND` | Set board switch to `A` (Analog) |
| **Turbidity Module** | `A0` (Analog) | **10kΩ → `GPIO 35` ← 20kΩ → `GND`** | **Mandatory 5V → 3.3V divider** (`3.33V` max) |
| **YF-S201 (1/2" Flow)** | Red / Black | `VIN` (5V USB) / `GND` | Screws into existing 1/2" outlet union |
| **YF-S201 (1/2" Flow)** | Yellow (`SIG`) | **10kΩ → `GPIO 27` ← 20kΩ → `GND`** | **Mandatory 5V → 3.3V divider** |
| **WS2812B 12-LED Ring** | `5V` / `GND` | `VIN` (5V USB) / `GND` | Keep brightness ≤ 55/255 on USB |
| **WS2812B 12-LED Ring** | `DIN` | **330Ω → `GPIO 26`** | Protects first LED |

---

## 1. 5V → 3.3V Voltage Divider (Turbidity `A0` & YF-S201 `Yellow`)

```text
Sensor 5V Output ──[ 10kΩ ]──┬──> ESP32 GPIO (35 or 27)
                             │
                          [ 20kΩ ]
                             │
                            GND
```

## 2. 1.65V DC Bias Midpoint for `SCT-013` (Safe, Zero Exposed 220V)

```text
3V3 ──[ 10kΩ ]──┬──> SCT-013 Sleeve (GND ref)
                ├──> (optional 10µF cap to GND)
             [ 10kΩ ]
                │
               GND

SCT-013 Tip ───────> ESP32 GPIO 34 (ADC1_CH6)
```

> **AC Clamp Tip:** Always clip the `SCT-013` around **ONE insulated wire only** (Live *or* Neutral — never both wires together inside a 2-core cable, because opposite currents cancel out to 0A). Never strip or touch bare 220V copper; clip only over intact insulation.
