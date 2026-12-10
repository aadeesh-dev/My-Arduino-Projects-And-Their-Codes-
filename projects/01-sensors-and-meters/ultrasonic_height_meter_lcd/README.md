# Ultrasonic Height & Distance Meter (16x2 I2C LCD)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`ultrasonic_height_meter_lcd.ino`](./ultrasonic_height_meter_lcd.ino)

Calculates distance in **centimeters** and converts it into **feet and inches** (`ft` + `in`), displaying both simultaneously on a **16×2 I2C LCD** — great for building a wall-mounted digital height meter! Includes an optional centered servo mount on Pin 11.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|---|
| **HC-SR04 Ultrasonic** | `VCC` | `5V` | Power |
| **HC-SR04 Ultrasonic** | `GND` | `GND` | Ground |
| **HC-SR04 Ultrasonic** | `TRIG` | `D9` (Digital Pin 9) | Trigger output |
| **HC-SR04 Ultrasonic** | `ECHO` | `D10` (Digital Pin 10) | Echo input |
| **16×2 I2C LCD** | `VCC` | `5V` | Power |
| **16×2 I2C LCD** | `GND` | `GND` | Ground |
| **16×2 I2C LCD** | `SDA` | `A4` | Hardware I2C Data |
| **16×2 I2C LCD** | `SCL` | `A5` | Hardware I2C Clock |
| **Servo (Optional)** | Signal (Orange) | `D11` (PWM Pin 11) | Centers at 90° on startup |
| **Servo (Optional)** | VCC / GND | `5V` / `GND` | Optional mount |

---

## Required Libraries

- **LCD_I2C** (by Blackhack) — install from Library Manager
- **Servo** (built into Arduino IDE)
