# I2C Bus Address Scanner Utility

> **Difficulty:** Beginner · **Board:** Arduino Uno / Nano / Mega / ESP8266 · **Sketch:** [`i2c_bus_scanner.ino`](./i2c_bus_scanner.ino)

An essential hardware debugging tool for any I2C project (16×2 LCD backpacks, OLED displays, BMP280 sensors, RTC modules). It probes all valid 7-bit I2C addresses (`0x08` to `0x77`) and prints every responding device's hexadecimal address in the Serial Monitor.

---

## Wiring Guide (Where to Join Each Wire)

| I2C Device Pin | Arduino Uno / Nano | NodeMCU ESP8266 | Notes |
|---|---|---|---|
| `VCC` | `5V` (or `3.3V` for 3.3V modules) | `3V3` | Check your module's voltage rating! |
| `GND` | `GND` | `GND` | Common ground |
| `SDA` (Data) | `A4` | `D2` (GPIO 4) | Hardware I2C Data |
| `SCL` (Clock) | `A5` | `D1` (GPIO 5) | Hardware I2C Clock |

---

## Required Libraries

- **Wire** (built into the Arduino IDE).

---

## How to Use

1. Connect your I2C display or sensor using the table above.
2. Upload [`i2c_bus_scanner.ino`](./i2c_bus_scanner.ino).
3. Open **Tools → Serial Monitor** and set baud rate to **`9600`**.
4. You will see output like:
   ```text
   I2C Scanner: Scanning addresses 0x08 to 0x77...
   Found I2C device at decimal 39 (0x27)
   Scan complete.
   Total I2C device(s) found: 1
   ```
5. Press the **RESET** button on your board whenever you want to re-scan.
