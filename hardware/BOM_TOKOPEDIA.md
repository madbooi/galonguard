# GalonGuard — Tokopedia Indonesia Bench Prototype BOM

**Target Budget:** ~Rp 345,000 – Rp 395,000 (~$22–$25 USD)  
**Purpose:** Build a real, working Green-to-Red + live QR phone demo on your desk and at Bali refill depots before committing to custom PCBs or narrowband 254nm AlGaN/SiC photodiodes.

---

## 1. Exact Tokopedia Shopping List

| # | Item | Exact Tokopedia Search Keyword | Qty | Est. Price (IDR) | Notes |
| :---: | :--- | :--- | :---: | :---: | :--- |
| 1 | **ESP32 DevKit V1 (30-pin, Type-C or Micro-USB)** | `ESP32 DevKit V1 30 pin Type C` | 1 | Rp 65,000 – 85,000 | Built-in Wi-Fi + ADC1 pins (`GPIO 34`, `35`) |
| 2 | **GUVA-S12SD UV Sensor Module (240–370nm)** | `GUVA-S12SD UV sensor module` | 1 | Rp 33,000 – 50,000 | Runs natively on **3.3V**; proves optical UV readout on bench |
| 3 | **Optical Turbidity Sensor Module (Analog)** | `Sensor turbidity kekeruhan air arduino` | 1 | Rp 110,000 – 155,000 | Includes waterproof optical probe + driver board |
| 4 | **YF-S201 Water Flow Sensor (1/2 inch)** | `YF-S201 water flow sensor 1/2 inch` | 1 | Rp 40,000 – 55,000 | Hall-effect pulse output; fits standard depot tubing |
| 5 | **WS2812B 12-LED Ring (5V)** | `WS2812B LED ring 12 bit 5V` | 1 | Rp 18,000 – 28,000 | Bright Green/Red status ring visible on camera & through glass |
| 6 | **Breadboard 400-tie + Jumper Wires (M-M & M-F)** | `Breadboard 400 titik kabel jumper` | 1 set | Rp 22,000 – 30,000 | Fast solderless prototyping |
| 7 | **Resistors: 10kΩ (×2), 20kΩ (×2), 330Ω (×1)** | `Resistor 10k 20k 330 ohm 1/4 watt` | 1 pack | Rp 5,000 – 10,000 | **Mandatory 5V → 3.3V voltage dividers** so you don't fry ESP32 pins |
| 8 | **365nm / UV Mini Flashlight (Bench Test Source)** | `Senter UV 365nm mini` | 1 | Rp 20,000 – 35,000 | Safe desk UV source to trigger `GUVA-S12SD` on camera |
| 9 | **PVC Pipe + End-Cap + Black Electrical Tape** | Local *toko bangunan* (Bali) | 1 | Rp 15,000 – 25,000 | Light-tight optical hood mock-up for demo video |

**Estimated Total:** **~Rp 328,000 – Rp 473,000** (typically **~Rp 360,000** if bundled from 1–2 Surabaya/Jakarta electronics stores on Tokopedia to save *ongkir*).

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
