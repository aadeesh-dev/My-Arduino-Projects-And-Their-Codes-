# ESP8266 BMP280 Live Weather Web Server

> **Difficulty:** Intermediate · **Board:** NodeMCU 1.0 (ESP-12E / ESP8266) · **Sketch:** [`esp8266_bmp280_weather_webserver.ino`](./esp8266_bmp280_weather_webserver.ino)

Reads **Temperature (°C)**, **Barometric Pressure (hPa)**, and **Altitude (m)** from a Bosch **BMP280** I2C sensor and serves a clean, styled HTML dashboard over your local Wi-Fi network.

---

## Wiring Guide (Where to Join Each Wire)

| BMP280 Sensor Pin | Connect To NodeMCU ESP8266 | Notes |
|---|---|---|
| `VCC` | `3V3` | **BMP280 is a 3.3V sensor** |
| `GND` | `GND` | Common ground |
| `SCL` | `D1` (`GPIO 5`) | Hardware I2C Clock |
| `SDA` | `D2` (`GPIO 4`) | Hardware I2C Data |
| `SDO` | `GND` (optional) | Sets I2C address to `0x76` (`3V3` = `0x77`) |

---

## Setup Instructions

1. Install the **ESP8266 Board Core** in Arduino IDE (*Boards Manager → esp8266*).
2. Install **Adafruit BMP280 Library** and **Adafruit Unified Sensor** from *Manage Libraries*.
3. Edit `ssid` and `password` inside [`esp8266_bmp280_weather_webserver.ino`](./esp8266_bmp280_weather_webserver.ino).
4. Upload to **NodeMCU 1.0 (ESP-12E Module)**, open **Serial Monitor (`115200` baud)**, and visit the printed `http://<IP_ADDRESS>/` in your browser!
