# GalonGuard — Complete Build Checklist (Shopee & Tokopedia Only)

Everything you could possibly need to build, test, film, and carry the working **GalonGuard** bench prototype to Bali refill water depots — with verified direct **Tokopedia** and **Shopee** product links only.

---

## 1. Core Electronics (Buy Online — Shopee / Tokopedia)

| # | Part | Qty | Direct Tokopedia / Shopee Link | Est. Price | Why You Need It |
| :---: | :--- | :---: | :--- | :---: | :--- |
| 1 | **ESP32 DevKit** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/esp32-esp32s-esp-32-chip-wifi-bluetooth-dual-core-esp8266-esp-32s) · [CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/esp32-esp-32-devkitc-v4-wroom-32u-wifi-bluetooth-development-board) | Rp 65k–85k | Brain + Wi-Fi AP for live QR phone page |
| 2 | **GUVA-S12SD UV Sensor (240–370nm)** | 1 | [Shopee (Surabaya)](https://shopee.co.id/GUVA-S12SD-UV-Sensor-Ultraviolet-Intensity-Detection-Module-i.272713392.9102273375) | Rp 30k–50k | Reads UV intensity through quartz end-cap (3.3V native) |
| 3 | **Analog Optical Turbidity Sensor** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/turbidity-sensor-module-deteksi-kualitas-kejernihan-air-for-arduino) | Rp 110k–160k | Detects cloudy water / fouled sleeve |
| 4 | **YF-S201 Water Flow Sensor (1/2")** | 1 | [Tokopedia (e-overflow)](https://www.tokopedia.com/e-overflow/yf-s201-water-flow-sensor-aliran-air-flowmeter-1-30-l-min-1-2-inch) · [Tokopedia (tokoasia)](https://www.tokopedia.com/tokoasia-jkt/yf-s201-water-flow-sensor-1-2-0-5inch-aliran-air-1730717958206097359) | Rp 30k–50k | Verifies active water dispense flow |
| 5 | **WS2812B 12-LED Ring (5V)** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/round-led-rgb-12bit-ws2812-ws2812b-5050-builtin-driver-neopixel) | Rp 19k–25k | Bright Green → Red status ring for camera & depot |
| 6 | **Breadboard 400-Tie** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/breadboard-400-point-transparant-project-proto-bread-board-protoboard) | Rp 8k–15k | Solderless prototyping board |
| 7 | **Jumper Wires (40pcs M-M + M-F)** | 2 sets | [CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/kabel-jumper-40pcs-20cm-male-to-female-female-to-female-male-to-male-dupont-kabel-koneksi-untuk-breadboard-1731756147310626366) | Rp 12k–20k | Pick **1× Male-to-Male** + **1× Male-to-Female** (20cm) |
| 8 | **Resistors 10kΩ, 20kΩ, 330Ω (1/4W)** | 1 pack each | [10kΩ / 20kΩ — Shopee](https://shopee.co.id/Resistor-10k-11k-12k-15k-18k-20k-22k-27k-30k-33k-1-4W-1-Metal-Film-0.25W-10k-33k-Taiwan-per-10-pcs-ElanTech-i.303264371.53771670238) · [330Ω / 10kΩ — CNC Store (Tokopedia)](https://www.tokopedia.com/cncstorebandung/10x-resistor-1-4w-1-metal-film-value-1k-10k-220-330-4k7-10-100-470-ohm-untuk-arduino-elektronika-diy-1732355104787957310) | Rp 5k–10k | **Mandatory 5V → 3.3V divider** (10k + 20k) + LED protection (330Ω) |
| 9 | **365nm UV Mini Flashlight** | 1 | [Shopee](https://shopee.co.id/365nm-UV-Flashlight-Professional-Ultraviolet-Blacklight-for-Fluorescence-Detection-Authentication-Scorpion-Hunting-and-Pet-Stain-Finding-i.1306539248.51961272653) | Rp 45k–85k | Safe desk UV light source to test `GUVA-S12SD` on camera |
| 10 | *(Optional)* **ESP32 Screw Terminal Breakout Board** | 1 | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/38pin-esp-32-breakout-board-for-esp32-terminal-power-gpio-expansion) | Rp 35k–40k | Match pin count (30-pin vs 38-pin) so wires never pop loose during Bali depot field demos |

---

## 2. Power, Cables & Tools (Check What You Already Have at Home)

- **USB Data Cable (Micro-USB or Type-C — match your ESP32):** MUST be a **data-capable** cable, NOT a cheap charge-only cable (charge-only cables won't show a COM port on Windows).
- **5V Power Bank:** Lets you carry the working GalonGuard rig into Bali refill depots with zero wall outlet needed.
- **Small Flathead / Phillips Screwdriver:** Needed if you get the screw terminal shield or to adjust the turbidity board's potentiometer.
- **Scissors / Cutter & Double-Sided Tape:** For trimming the optical hood and mounting the LED ring cleanly for your pitch video.
- *(Optional if you want permanent wiring later):* Soldering iron + tin + heat-shrink tubing + basic digital multimeter (super handy to verify the `3.33V` voltage divider output before plugging into GPIO 35/27).

---

## 3. Physical Mock-Up & Demo Materials (Local Bali *Toko Bangunan* / Kitchen — ~Rp 20k)

- **Short 1/2" or 3/4" PVC Pipe (~15–20 cm) + 1 PVC End-Cap:** Simulates the UV chamber quartz end-cap hood on camera.
- **Black Electrical Tape (*Isolasi Hitam*):** Wraps the `GUVA-S12SD` hood so room light cannot leak in (makes your Green → Red demo 100% reliable!).
- **Zip Ties (*Kabel Ties*) or Hose Clamp:** Lets you physically snap/clamp the hood onto a pipe in 5 seconds on camera.
- **2 Clear Plastic Cups + Clean Water + 2 Drops of Milk/Coffee:** Instant desk turbidity fault demo (dip probe in clean cup = **Green**, dip in milky cup = **Red**).
- **Printed QR Code Sticker:** Print a QR code pointing to `http://192.168.4.1` so you can scan it live on your phone during the Blue Ocean / NatGeo Slingshot video.

---

## 4. Free Software Needed on Your ThinkPad

1. **Arduino IDE 2.x** (free)
2. **ESP32 Board Package** (by Espressif Systems, via Boards Manager)
3. **CP2102 or CH340 USB-to-Serial Driver** (depends on which USB chip your ESP32 board uses)
4. **Adafruit NeoPixel Library** (via Arduino Library Manager)
5. Firmware file: `galonguard_firmware.ino` (already in this folder)
