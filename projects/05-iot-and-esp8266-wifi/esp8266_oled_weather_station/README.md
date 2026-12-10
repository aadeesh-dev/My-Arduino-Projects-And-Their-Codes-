# ESP8266 OLED Weather Station (OpenWeatherMap + NTP + DHT11)

> **Difficulty:** Intermediate-Advanced · **Board:** NodeMCU 1.0 (ESP-12E / ESP8266) · **Sketch:** [`esp8266_oled_weather_station.ino`](./esp8266_oled_weather_station.ino)

A multi-screen desktop weather station for ESP8266 + 128×64 SSD1306 OLED combining live internet weather & 3-day forecasts (via **OpenWeatherMap**), network-synced time (via **NTP**), and indoor room temperature/humidity (via **DHT11**).

---

## Wiring Guide (Where to Join Each Wire)

| Component | Pin | Connect To NodeMCU ESP8266 | Notes |
|---|---|---|---|
| **SSD1306 OLED (128×64)** | `VCC` / `GND` | `3V3` / `GND` | Power |
| **SSD1306 OLED (128×64)** | `SDA` | `D2` (`GPIO 4`) | I2C Data |
| **SSD1306 OLED (128×64)** | `SCL` | `D1` (`GPIO 5`) | I2C Clock |
| **DHT11 Sensor** | `VCC` / `GND` | `3V3` / `GND` | Power |
| **DHT11 Sensor** | `DATA` | `D3` (`GPIO 0`) | Sensor data |

---

## Required Libraries

Install from **Arduino Library Manager**:
- **ESP8266 Weather Station** (by ThingPulse)
- **ESP8266 and ESP32 OLED driver for SSD1306 displays** (by ThingPulse)
- **Json Streaming Parser** (by Daniel Eichhorn)
- **DHT sensor library** + **Adafruit Unified Sensor** (by Adafruit)

---

## Configuration Before Upload

1. Set `WIFI_SSID` and `WIFI_PWD` to your Wi-Fi network.
2. Create a free API key on [OpenWeatherMap](https://openweathermap.org/api) and set `OPEN_WEATHER_MAP_APP_ID`.
3. Update `TZ` (`5.5` = IST) and `OPEN_WEATHER_MAP_LOCATION_ID` for your city.
