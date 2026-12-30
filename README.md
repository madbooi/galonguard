# GalonGuard

**5-minute 1/2" inline union monitor & clip-on UV ballast sensor for Indonesian refill water depots (*Depot Air Minum Isi Ulang* / DAMIU).**

- **Live Site:** `https://madbooi.github.io/galonguard/`
- **Author:** Sammy Alimam (Bali, Indonesia)
- **Status:** Open-source hardware prototype & Bali field build (Jan 2027)

## Architecture (Zero Pipe Cutting, Zero Expensive 254nm SiC Sensors)
1. **UV Ballast Power + 9,000-Hour Lamp Lifespan:** Non-invasive `SCT-013` AC current clamp clipped onto the UV ballast power cord detects dead/unplugged ballasts instantly, paired with an onboard ESP32 EEPROM runtime counter that flags bulbs exceeding their 9,000-hour germicidal lifespan.
2. **Inline Water Clarity & UV Dose Speed:** Single threaded **1/2" inline union manifold** (screws into the existing outlet union before the filling faucet) housing an optical turbidity sensor and `YF-S201` Hall-effect flow sensor.
3. **Tamper-Evident Live Heartbeat QR:** Public QR page shows `"UV & Filtration Active"` (never claiming post-nozzle sterility) with a live timestamp. Unplugging the device automatically flips the public QR page to `"Monitor Offline"`.

## Realistic Commercial Model
- **Bench Prototype BOM:** ~Rp 330,000 ($21) using off-the-shelf Tokopedia/Shopee parts (`hardware/BOM_TOKOPEDIA.md`).
- **Commercial Go-To-Market:** Hardware-as-a-Service (**Rp 250k refundable deposit + Rp 95k/month**, covering IP65 enclosure, live QR heartbeat, and free replacement warranty) or **$89 (Rp 1.4M)** direct sale (~94–97% below $1,500–$4,500 industrial UV monitors).

## Honest Scope
GalonGuard verifies the UV & filtration stage 24/7 between scheduled lab checks. It complements — and does not replace — official Kemenkes *Sertifikat Laik Higiene Sanitasi* (SLHS) microbiological lab inspections or post-nozzle jug/cap hygiene.
