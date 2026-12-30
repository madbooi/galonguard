# GalonGuard — Tokopedia Indonesia Bench Prototype BOM

**Target Budget:** ~Rp 345,000 – Rp 395,000 (~$22–$25 USD)  
**Purpose:** Build a real, working Green-to-Red + live QR phone demo on your desk and at Bali refill depots before committing to custom PCBs or narrowband 254nm AlGaN/SiC photodiodes.

---

## 1. Verified Direct Product Listings (Indonesia)

| # | Item | Direct Store Listing | Est. Price (IDR) | Notes |
| :---: | :--- | :--- | :---: | :--- |
| 1 | **ESP32 DevKitC V4 (ESP32-WROOM-32D)** | [Digiware Store (Surabaya)](https://digiwarestore.com/id/internet-of-things-iot/esp32-devkitc-v4-esp32-wroom-32d-micro-usb-432457.html) | Rp 65,000 – 95,000 | Built-in Wi-Fi + ADC1 (`GPIO 34`, `35`) |
| 2 | **GUVA-S12SD UV Sensor Module (240–370nm)** | [CNC Store Bandung](https://cncstorebandung.com/product/wcmcu-guva-s12sd-ultraviolet-sensor-module-sensor-intensitas-sinar-matahari-uv-high-sensitivity-untuk-arduino-iot/) · [Digiware Store](https://digiwarestore.com/en/light-imaging/sensor-ultraviolet-uv-module-guva-s12sd-292013.html) | Rp 28,500 – 135,500 | Runs natively on **3.3V**; CNC Store is cheapest |
| 3 | **Analog Optical Turbidity Sensor** | [Digiware Store (Surabaya)](https://digiwarestore.com/id/sensor-other/analog-turbidity-sensor-for-arduino-296297.html) | Rp 110,000 – 175,000 | Waterproof probe + driver board |
| 4 | **YF-S201 Water Flow Sensor (1/2 inch)** | [CNC Store Bandung](https://cncstorebandung.com/product/yf-s201-water-flow-sensor-aliran-air-hall-1-2-1-30l-min-2-0mpa/) | Rp 30,000 – 50,000 | Hall-effect pulse output; fits standard 1/2" pipe |
| 5 | **WS2812B 12-LED Ring (5V)** | [RajaCell ID (Tokopedia Surabaya)](https://www.tokopedia.com/rajacell-id/round-led-rgb-12bit-ws2812-ws2812b-5050-builtin-driver-neopixel) | Rp 19,000 – 25,000 | Bright Green/Red status ring |
| 6 | **Breadboard 400-Tie** | [RajaCell ID (Tokopedia)](https://www.tokopedia.com/rajacell-id/breadboard-400-point-transparant-project-proto-bread-board-protoboard) · [Digiware Store](https://digiwarestore.com/id/accessory-other/breadboard-400-tie-point-623332.html) | Rp 8,000 – 15,000 | Solderless prototyping |
| 7 | **Jumper Wires (Male-to-Male 65pcs / 20cm)** | [Digiware Store (65pcs)](https://digiwarestore.com/id/jump-wire/kabel-jumper-arduino-male-to-male-dupont-isi-65-kabel-panjang-mix-331129.html) · [CNC Store (65pcs)](https://cncstorebandung.com/product/65pcs-jumper-cable-male-to-male-for-breadboard/) | Rp 12,000 – 20,000 | Grab 1 set M-F too if needed for sensors |
| 8 | **Resistors 10kΩ & 20kΩ (1/4W, 10 pcs)** | [ElanTech (Shopee)](https://shopee.co.id/Resistor-10k-11k-12k-15k-18k-20k-22k-27k-30k-33k-1-4W-1-Metal-Film-0.25W-10k-33k-Taiwan-per-10-pcs-ElanTech-i.303264371.53771670238) | Rp 3,000 – 8,000 | **Mandatory 5V → 3.3V divider** (also add 330Ω for LED ring) |
| 9 | **365nm UV Mini Flashlight (Bench Test Source)** | [Shopee Indonesia](https://shopee.co.id/365nm-UV-Flashlight-Professional-Ultraviolet-Blacklight-for-Fluorescence-Detection-Authentication-Scorpion-Hunting-and-Pet-Stain-Finding-i.1306539248.51961272653) | Rp 45,000 – 85,000 | Safe desk UV source to trigger `GUVA-S12SD` on camera |
| 10 | **PVC Pipe + End-Cap + Black Electrical Tape** | Local *toko bangunan* (Bali) | Rp 15,000 – 25,000 | Light-tight optical hood mock-up |

**Tip to save *ongkir* to Bali:** **Digiware Store** and **RajaCell ID** are both based in **Surabaya** (right across the strait from Bali — 1–2 day shipping), and **CNC Store Bandung** also has an official Tokopedia store (`tokopedia.com/cncstorebandung`) so you can bundle multiple parts into 1–2 carts.

---

## 2. Critical Hardware Safety Notes (Read Before Powering On)

1. **Protect Your ESP32 Pins (5V → 3.3V):**
   - ESP32 GPIO & ADC pins are **3.3V MAX**.
   - The **Turbidity module (`A0`)** and **YF-S201 (`Signal`)** run on **5V**. Never wire their signal pins straight to the ESP32!
   - Use a simple **10kΩ + 20kΩ resistor divider** on both signal lines (`5V × 20k / (10k + 20k) = 3.33V` — completely safe).
2. **Never Use ADC2 Pins With Wi-Fi:**
   - On ESP32, `ADC2` stops working whenever Wi-Fi is turned on.
   - Always use **ADC1 pins** (`GPIO 34` for UV, `GPIO 35` for Turbidity).
3. **UV-C Eye & Skin Safety:**
   - Real depot 254nm UV-C germicidal lamps cause instant eye/skin burns if viewed bare. **Never open a live depot UV lamp housing to look at the bulb.**
   - On your desk, test the `GUVA-S12SD` safely with a low-power 365nm UV flashlight or indirect daylight (keep UV light pointed away from eyes).
4. **Bench-to-Production Sensor Upgrade (Honest Pitch Note):**
   - The `GUVA-S12SD` (240–370nm) is ideal for the Rp 350k bench proof-of-concept.
   - Commercial v1 replaces it with a **narrowband 254nm AlGaN/SiC UV-C photodiode** so non-germicidal visible/UV-A light cannot cause false greens.
