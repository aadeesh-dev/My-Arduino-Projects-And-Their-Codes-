# OLED Face ID Animation (64x64 Bitmap Frame Player)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`oled_face_id_animation.ino`](./oled_face_id_animation.ino)

Renders a smooth **28-frame Face ID scan animation** (`64×64` px monochrome bitmaps stored in `PROGMEM` Flash memory) centered on a `128×64` I2C SSD1306 OLED screen.

---

## Wiring Guide (Where to Join Each Wire)

| SSD1306 OLED Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|
| `VCC` | `5V` (or `3.3V`) | Check module regulator label |
| `GND` | `GND` | Common ground |
| `SDA` | `A4` | Hardware I2C Data |
| `SCL` | `A5` | Hardware I2C Clock |

---

## Required Libraries

Install from **Arduino Library Manager**:
- **Adafruit GFX Library**
- **Adafruit SSD1306**
