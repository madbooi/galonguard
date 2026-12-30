# GalonGuard — Complete Build Checklist (Shopee & Tokopedia Only)

Updated architecture: **1/2" threaded inline union manifold** (turbidity + flow) + **non-invasive `SCT-013` clip-on AC current clamp** on the UV ballast cord + **ESP32 9,000-hour lamp runtime counter**.  
Zero $40 narrowband UV-C photodiodes, zero steel drilling, zero exposed 220V wiring.

---

## 1. Core Electronics (Shopee & Tokopedia Only)

| # | Part | Qty | Direct Shopee / Tokopedia Link | Est. Price | Purpose |
| :---: | :--- | :---: | :--- | :---: | :--- |
| 1 | **ESP32 DevKit** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/esp32-esp32s-esp-32-chip-wifi-bluetooth-dual-core-esp8266-esp-32s) · [CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/esp32-esp-32-devkitc-v4-wroom-32u-wifi-bluetooth-development-board) | Rp 65k–85k | Brain + Wi-Fi AP + 9,000h lamp runtime counter |
| 2 | **SCT-013 Non-Invasive AC Current Clamp (10A or 30A)** | 1 | [Shopee (AIFRobotic — pick 10A)](https://shopee.co.id/SCT-013-10A-30A-50A-100A-Non-invasive-AC-Current-Sensor-AIFRobotic-i.214108565.13749669256) · [RajaCell (Tokopedia 30A)](https://www.tokopedia.com/rajacell/30a-sct-013-030-non-invasive-ac-current-sensor-arus-clamp-transformer) | Rp 40k–55k | Clips around insulated UV ballast wire — detects dead/unplugged UV lamp safely |
| 3 | **Analog Optical Turbidity Sensor** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/turbidity-sensor-module-deteksi-kualitas-kejernihan-air-for-arduino) | Rp 110k–160k | Inline water clarity check (catches cloudy water that shields *E. coli*) |
| 4 | **YF-S201 Water Flow Sensor (1/2")** | 1 | [Tokopedia (e-overflow)](https://www.tokopedia.com/e-overflow/yf-s201-water-flow-sensor-aliran-air-flowmeter-1-30-l-min-1-2-inch) · [Tokopedia (tokoasia)](https://www.tokopedia.com/tokoasia-jkt/yf-s201-water-flow-sensor-1-2-0-5inch-aliran-air-1730717958206097359) | Rp 30k–50k | Verifies water flow speed stays within UV sterilization dose |
| 5 | **WS2812B 12-LED Ring (5V)** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/round-led-rgb-12bit-ws2812-ws2812b-5050-builtin-driver-neopixel) | Rp 19k–25k | Glass-mounted Green → Red status ring |
| 6 | **Breadboard 400-Tie** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/breadboard-400-point-transparant-project-proto-bread-board-protoboard) | Rp 8k–15k | Solderless prototyping board |
| 7 | **Jumper Wires (40pcs, 20cm)** | 2 sets | [CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/kabel-jumper-40pcs-20cm-male-to-female-female-to-female-male-to-male-dupont-kabel-koneksi-untuk-breadboard-1731756147310626366) | Rp 12k–20k | Pick **1× Male-to-Male** + **1× Male-to-Female** |
| 8 | **Resistors: 10kΩ, 20kΩ, 330Ω (1/4W)** | 1 pack each | [10kΩ / 20kΩ — Shopee](https://shopee.co.id/Resistor-10k-11k-12k-15k-18k-20k-22k-27k-30k-33k-1-4W-1-Metal-Film-0.25W-10k-33k-Taiwan-per-10-pcs-ElanTech-i.303264371.53771670238) · [330Ω / 10kΩ — CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/10x-resistor-1-4w-1-metal-film-value-1k-10k-220-330-4k7-10-100-470-ohm-untuk-arduino-elektronika-diy-1732355104787957310) | Rp 5k–10k | **5V → 3.3V dividers** (10k + 20k), **SCT-013 1.65V DC bias** (2× 10k), LED line (330Ω) |
| 9 | *(Optional)* **ESP32 Screw Terminal Breakout** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/38pin-esp-32-breakout-board-for-esp32-terminal-power-gpio-expansion) | Rp 35k–40k | Match pin count so wires never pop loose during Bali depot field demos |

**Estimated Core Total:** **~Rp 290,000 – Rp 380,000 (~$18–$24)** — *cheaper* than the old UV-sensor + UV-flashlight cart!

---

## 2. Power, Cables & Local Demo Materials (~Rp 20k at Bali *Toko Bangunan*)
- **USB data cable** (must support data, not charge-only) + **5V power bank** (portable depot demos).
- **1/2" PVC union / T-fitting + short 1/2" hose** — demonstrates the 5-minute threaded inline install on camera.
- **1× 10µF electrolytic capacitor** (Rp 500 at any electronics store, optional smoothing for SCT-013 bias midpoint).
- **2 clear cups + clean water + 2 drops of milk/coffee** — instant clean-vs-cloudy turbidity demo.
- **Desk lamp / fan AC cord** (with a single insulated wire separated, *never* bare copper!) — safely triggers the `SCT-013` clamp on your desk to show `ON → OFF` ballast detection live on camera.
- **Printed QR sticker** pointing to `http://192.168.4.1`.
