# Wiring Basics & Pinouts

## 1. Arduino Uno / Nano vs. NodeMCU ESP8266

| Feature | Arduino Uno / Nano | NodeMCU ESP8266 (ESP-12E) |
|---|---|---|
| **Logic Voltage** | `5V` | **`3.3V` ONLY** (never feed 5V into GPIO!) |
| **I2C (`SDA` / `SCL`)** | `A4` (`SDA`) / `A5` (`SCL`) | `D2` (`GPIO 4`) / `D1` (`GPIO 5`) |
| **SPI (`MOSI/MISO/SCK/SS`)** | `D11` / `D12` / `D13` / `D10` | `D7` / `D6` / `D5` / `D8` |
| **Hardware UART (`RX` / `TX`)** | `D0` (`RX`) / `D1` (`TX`) | `RX` / `TX` |
| **PWM Pins** | `3, 5, 6, 9, 10, 11` | Almost all digital GPIOs (`D1`–`D8`) |
| **Serial Monitor Baud** | `9600` (most sketches) | `115200` |

---

## 2. Golden Rules for Beginners

1. **Always share a common `GND`:** When powering motors, servos, or relays from an external battery pack, connect the battery `-` wire to the Arduino's `GND` pin. Without a common ground reference, control signals cannot work.
2. **Never power motors or pumps from the Arduino `5V` pin:** Use an L298N driver, Motor Shield, or 5V Relay with an external power supply.
3. **Always use a `220 Ω` resistor on LEDs:** Connect `Pin -> 220 Ω -> LED (+) -> LED (-) -> GND` to prevent burning out the LED or GPIO pin.
4. **Check 3.3V sensors carefully:** The **MFRC522 RFID reader** and **BMP280** must connect to **`3.3V`**, never `5V`.
5. **Unplug HC-05 Bluetooth `TX`/`RX` while uploading code:** Because HC-05 shares `D0`/`D1` with the USB-to-Serial programmer on Arduino Uno, leaving it plugged in causes `avrdude` upload errors.
