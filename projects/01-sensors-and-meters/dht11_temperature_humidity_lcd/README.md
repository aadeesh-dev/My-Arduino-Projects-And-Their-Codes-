# DHT11 Temperature & Humidity Monitor (16x2 I2C LCD)

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano · **Sketch:** [`dht11_temperature_humidity_lcd.ino`](./dht11_temperature_humidity_lcd.ino)

Reads real-time ambient **temperature (°C)** and **relative humidity (%)** from a **DHT11** digital sensor and displays both readings cleanly on a **16×2 I2C LCD** screen.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|---|
| **DHT11 Sensor** | `VCC` (`+`) | `5V` | 3.3V–5V supported |
| **DHT11 Sensor** | `DATA` (`OUT`) | `D2` (Digital Pin 2) | Add 10 kΩ pull-up to 5V if using bare 4-pin DHT11 |
| **DHT11 Sensor** | `GND` (`-`) | `GND` | Common ground |
| **16×2 I2C LCD** | `VCC` | `5V` | Needs 5V for bright contrast |
| **16×2 I2C LCD** | `GND` | `GND` | Common ground |
| **16×2 I2C LCD** | `SDA` | `A4` (Analog Pin 4) | Hardware I2C Data line on Uno/Nano |
| **16×2 I2C LCD** | `SCL` | `A5` (Analog Pin 5) | Hardware I2C Clock line on Uno/Nano |

---

## Components Required

- 1 × Arduino Uno (or Nano)
- 1 × DHT11 Temperature & Humidity Sensor Module (3-pin PCB)
- 1 × 16×2 Character LCD with PCF8574 I2C Backpack (`0x27`)
- Jumper wires

## Required Libraries

Install these from **Arduino IDE → Sketch → Include Library → Manage Libraries**:
- **LCD_I2C** (by Blackhack)
- **DHT sensor library** (by Adafruit)
- **Adafruit Unified Sensor** (by Adafruit — dependency of DHT)

---

## Troubleshooting

- **Blank blocks on LCD?** Rotate the blue contrast knob on the back of the I2C module.
- **No text at all?** Your LCD might use address `0x3F` instead of `0x27`. Run [`i2c_bus_scanner`](../i2c_bus_scanner/) to check, then update `LCD_I2C lcd(0x27, 16, 2);`.
- **"Sensor Error! Check DHT11 wire"?** Double-check that `DATA` goes to Pin `2` and wait 2 seconds between readings.
