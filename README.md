# Arduino & ESP8266 Projects Collection

[![Compile All Sketches](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-/actions/workflows/compile-sketches.yml/badge.svg)](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-/actions/workflows/compile-sketches.yml)
[![Repository Quality Checks](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-/actions/workflows/docs-and-quality.yml/badge.svg)](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-/actions/workflows/docs-and-quality.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](./LICENSE)
[![Docs](https://img.shields.io/badge/Docs-Wiki%20%26%20Guides-brightgreen.svg)](./docs/wiki/Home.md)
[![Pages](https://img.shields.io/badge/GitHub%20Pages-Live%20Docs-orange.svg)](https://aadeesh-dev.github.io/My-Arduino-Projects-And-Their-Codes-/)

**Author:** Aadeesh Jain  
A curated, production-grade collection of **23 Arduino Uno & NodeMCU ESP8266 hardware projects** (26 compilable sketches) organized by domain. Built to be **accessible to beginners** (pin-by-pin wiring tables + line-by-line explanations) while implementing **advanced embedded & robotics engineering** under the hood (non-blocking Finite State Machines, Median + EMA DSP filtering, 100 Hz motor slew-rate ramping, CRC-checked RF packets, EEPROM persistence, and JSON REST + mDNS IoT dashboards).

---

## Repository Structure

```text
├── projects/
│   ├── 01-sensors-and-meters/          # Light, rain, DHT11, ultrasonic & I2C utilities
│   ├── 02-automation-and-smart-systems/# Touchless dispenser, dustbin, RFID lock, blind stick, railway, sunrise alarm
│   ├── 03-robotics-and-rf/             # Bluetooth RC cars (L298N & AFMotor) + 433MHz RF launcher
│   ├── 04-displays-and-digital-logic/  # I2C LCD, MAX7219 LED matrix, OLED Face ID & logic gates
│   └── 05-iot-and-esp8266-wifi/        # Wi-Fi web servers, BMP280, OpenWeatherMap & Siri-ready controls
├── libraries/                          # Bundled non-registry libraries (RFID, RadioHead)
├── scripts/                            # Automated repository & secret hygiene validator
└── .github/                            # CI/CD workflows (arduino-cli builds) & issue/PR templates
```

---

## Project Catalog

### 1. Sensors & Meters (`Arduino Uno / Nano`)

| Project | Description | Key Hardware | Level |
|---|---|---|---|
| [Automatic LDR Street Light](./projects/01-sensors-and-meters/automatic_ldr_street_light/) | Dusk-to-dawn automatic street light controller | LDR Sensor Module, LED, 220 Ω | Beginner |
| [DHT11 Temp & Humidity LCD](./projects/01-sensors-and-meters/dht11_temperature_humidity_lcd/) | Live room temperature (°C) & humidity (%) monitor | DHT11, 16×2 I2C LCD | Beginner |
| [I2C Bus Scanner](./projects/01-sensors-and-meters/i2c_bus_scanner/) | Finds hexadecimal I2C addresses (`0x27`, `0x3C`, `0x76`) | Any I2C Sensor/Display | Beginner |
| [Rain Detection Alarm](./projects/01-sensors-and-meters/rain_detection_alarm/) | Analog raindrop sensor buzzer alarm | Rain Sensor Module, Active Buzzer | Beginner |
| [Ultrasonic Distance Meter (OLED)](./projects/01-sensors-and-meters/ultrasonic_distance_meter_oled/) | Live distance in cm & inches on a crisp OLED screen | HC-SR04, 0.96" SSD1306 OLED | Beginner |
| [Ultrasonic Height Meter (LCD)](./projects/01-sensors-and-meters/ultrasonic_height_meter_lcd/) | Measures distance in cm + feet & inches | HC-SR04, 16×2 I2C LCD, Servo | Beginner |

### 2. Automation & Smart Systems (`Arduino Uno / Nano`)

| Project | Description | Key Hardware | Level |
|---|---|---|---|
| [Automatic Handwash Dispenser](./projects/02-automation-and-smart-systems/automatic_handwash_dispenser/) | Contactless hand-triggered liquid/sanitizer pump | HC-SR04, 5V Relay, DC Pump | Beginner |
| [Automatic Railway Crossing](./projects/02-automation-and-smart-systems/automatic_railway_crossing/) | Dual-IR train detection opening/closing barrier gates | 2 × IR Sensors, 2 × Servo Motors | Beginner |
| [Smart RFID Door Lock](./projects/02-automation-and-smart-systems/rfid_door_lock/) | Card-authenticated servo lock with 5s auto-relock | RC522 RFID (3.3V), Servo, LEDs | Intermediate |
| [Smart Blind Stick](./projects/02-automation-and-smart-systems/smart_blind_stick/) | Assistive obstacle detector (v1 buzzer + v2 motor/LEDs) | HC-SR04, Buzzer, Vibration Motor | Beginner |
| [Smart Ultrasonic Dustbin](./projects/02-automation-and-smart-systems/smart_ultrasonic_dustbin/) | Touchless dustbin lid that opens for 3 seconds | HC-SR04, Servo Motor | Beginner |
| [Sunrise Wake-Up Alarm](./projects/02-automation-and-smart-systems/sunrise_wake_up_alarm/) | Morning light alarm with dismiss lockout & night reset | LDR + 10 kΩ, Buzzer, Pushbutton | Intermediate |

### 3. Robotics & Wireless RF (`Arduino Uno / Nano`)

| Project | Description | Key Hardware | Level |
|---|---|---|---|
| [Bluetooth RC Car (AFMotor Shield)](./projects/03-robotics-and-rf/bluetooth_rc_car_adafruit_shield/) | 4WD Bluetooth rover using L293D Motor Shield v1 | HC-05, Adafruit Motor Shield v1 | Beginner |
| [Bluetooth RC Car (L298N + RGB + Horn)](./projects/03-robotics-and-rf/bluetooth_rc_car_l298n/) | PWM speed control, RGB headlights, horn & 5s failsafe | HC-05, L298N, RGB LED, Buzzer | Intermediate |
| [Wireless RF Countdown Launcher](./projects/03-robotics-and-rf/wireless_rf_countdown_launcher/) | 433MHz remote + dual-relay LCD countdown controller | 433MHz TX/RX, 2-Ch Relay, LCD | Intermediate |

### 4. Displays & Digital Logic (`Arduino Uno / Nano`)

| Project | Description | Key Hardware | Level |
|---|---|---|---|
| [I2C LCD Scrolling Greeting](./projects/04-displays-and-digital-logic/i2c_lcd_scrolling_greeting/) | Custom 5×8 smiley bitmap + scrolling welcome text | 16×2 I2C LCD (`0x27`) | Beginner |
| [XOR & XNOR Logic Gates Simulator](./projects/04-displays-and-digital-logic/logic_gates_xor_xnor_simulator/) | Interactive boolean truth-table demonstrator | 4 × Pushbuttons, 2 × LEDs | Beginner |
| [MAX7219 LED Matrix Scroller](./projects/04-displays-and-digital-logic/max7219_led_matrix_scroller/) | Smooth scrolling marquee across 6 chained 8×8 matrices | 6 × MAX7219 (`FC16_HW`) | Beginner |
| [OLED Face ID Animation](./projects/04-displays-and-digital-logic/oled_face_id_animation/) | 28-frame `PROGMEM` bitmap animation player | 128×64 I2C SSD1306 OLED | Beginner |

### 5. IoT & ESP8266 Wi-Fi (`NodeMCU 1.0 / ESP-12E`)

| Project | Description | Key Hardware | Level |
|---|---|---|---|
| [ESP8266 BMP280 Weather Web Server](./projects/05-iot-and-esp8266-wifi/esp8266_bmp280_weather_webserver/) | Serves live temp, pressure & altitude HTML dashboard | NodeMCU ESP8266, BMP280 (`0x76`) | Intermediate |
| [ESP8266 OLED Weather Station](./projects/05-iot-and-esp8266-wifi/esp8266_oled_weather_station/) | 5-screen OLED station: OpenWeatherMap + NTP + DHT11 | NodeMCU ESP8266, SSD1306, DHT11 | Intermediate |
| [ESP8266 Multi-LED Home Automation](./projects/05-iot-and-esp8266-wifi/esp8266_wifi_led_home_automation/) | Wi-Fi HTTP routes (`/red`, `/green`, `/yellow`) for Siri | NodeMCU ESP8266, 3 × LEDs | Beginner |
| [ESP8266 School Bell Web Controller](./projects/05-iot-and-esp8266-wifi/esp8266_wifi_school_bell_webserver/) | Glassmorphic web UI to trigger a school bell relay | NodeMCU ESP8266, Relay / LED | Intermediate |

---

## Quick-Start Wiring Cheat Sheet

New to Arduino wiring? Start here (and read the full guide in the **[Project Wiki](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-/wiki)**):

| Bus / Signal | Arduino Uno / Nano | NodeMCU ESP8266 | Common Mistake to Avoid |
|---|---|---|---|
| **I2C (`SDA` / `SCL`)** | `A4` (`SDA`) / `A5` (`SCL`) | `D2` (`SDA`) / `D1` (`SCL`) | Swapping SDA & SCL or wrong `0x27`/`0x3C` address |
| **SPI (`MOSI/MISO/SCK`)** | `D11` / `D12` / `D13` (`SS=D10`) | `D7` / `D6` / `D5` (`SS=D8`) | Powering RC522 RFID with `5V` instead of **`3.3V`** |
| **UART (`RX` / `TX`)** | `D0` (`RX`) / `D1` (`TX`) | `RX` / `TX` | Leaving HC-05 plugged in while uploading code |
| **Pushbuttons (`INPUT_PULLUP`)** | Any Digital Pin ↔ `GND` | Any safe GPIO ↔ `GND` | Pressed reads `LOW` (`0`), released reads `HIGH` (`1`) |
| **LEDs** | Digital Pin → `220 Ω` → `+` → `GND` | GPIO → `220 Ω` → `+` → `GND` | Omitting the 220 Ω current-limiting resistor |

---

## Installing Dependencies

### 1. Standard Libraries (via Arduino IDE Library Manager or `arduino-cli`)

```bash
arduino-cli lib install "Servo" "LCD_I2C" "DHT sensor library" "Adafruit Unified Sensor" \
  "Adafruit GFX Library" "Adafruit SSD1306" "Adafruit BMP280 Library" \
  "MD_Parola" "MD_MAX72XX" "Adafruit Motor Shield library" \
  "ESP8266 Weather Station" "ESP8266 and ESP32 OLED driver for SSD1306 displays" \
  "Json Streaming Parser"
```

### 2. Bundled Custom Libraries

Copy [`libraries/RFID/`](./libraries/RFID/) and [`libraries/RadioHead/`](./libraries/RadioHead/) into your Arduino sketchbook's `libraries/` folder (`~/Documents/Arduino/libraries/` on macOS, `Documents\Arduino\libraries\` on Windows).

---

## CI/CD & Quality Guarantees

Every push and pull request automatically runs two GitHub Actions workflows:

- **[`compile-sketches.yml`](./.github/workflows/compile-sketches.yml)** — Compiles every Arduino Uno sketch (`arduino:avr:uno`) and every ESP8266 sketch (`esp8266:esp8266:nodemcuv2`) using `arduino-cli`.
- **[`docs-and-quality.yml`](./.github/workflows/docs-and-quality.yml)** — Runs [`scripts/check_repo.py`](./scripts/check_repo.py) to verify matching folder/sketch names, wiring guide documentation, and zero leaked Wi-Fi credentials or API keys.

---

## License

Released under the [MIT License](./LICENSE).
