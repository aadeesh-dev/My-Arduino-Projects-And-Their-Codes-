# Ultrasonic Distance Meter (0.96" OLED Display)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`ultrasonic_distance_meter_oled.ino`](./ultrasonic_distance_meter_oled.ino)

Measures distance to any nearby surface using an **HC-SR04** ultrasonic sensor and renders live readings in **centimeters (cm)** and **inches (in)** on a crisp **128×64 I2C SSD1306 OLED** screen.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|---|
| **HC-SR04 Ultrasonic** | `VCC` | `5V` | Requires 5V |
| **HC-SR04 Ultrasonic** | `GND` | `GND` | Ground |
| **HC-SR04 Ultrasonic** | `TRIG` | `D9` (Digital Pin 9) | Sends 10 µs trigger pulse |
| **HC-SR04 Ultrasonic** | `ECHO` | `D10` (Digital Pin 10) | Receives echo pulse |
| **SSD1306 OLED (128×64)** | `VCC` | `5V` (or `3.3V` if 3.3V-only) | Check module silkscreen |
| **SSD1306 OLED (128×64)** | `GND` | `GND` | Common ground |
| **SSD1306 OLED (128×64)** | `SDA` | `A4` (Analog Pin 4) | Hardware I2C Data |
| **SSD1306 OLED (128×64)** | `SCL` | `A5` (Analog Pin 5) | Hardware I2C Clock |

> **Design Note:** We moved `TRIG`/`ECHO` from pins `1`/`2` to `9`/`10` so the hardware UART `TX` pin (`D1`) stays free for clean Serial Monitor debugging.

---

## Components Required

- 1 × Arduino Uno (or Nano)
- 1 × HC-SR04 Ultrasonic Distance Sensor
- 1 × 0.96" 128×64 I2C OLED Display (SSD1306, `0x3C`)
- Breadboard & jumper wires

## Required Libraries

Install from **Arduino IDE → Manage Libraries**:
- **Adafruit GFX Library**
- **Adafruit SSD1306**
