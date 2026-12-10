# ESP8266 Wi-Fi Automatic School Bell Web Controller

> **Difficulty:** Intermediate · **Board:** NodeMCU 1.0 (ESP-12E / ESP8266) · **Sketch:** [`esp8266_wifi_school_bell_webserver.ino`](./esp8266_wifi_school_bell_webserver.ino)

A glassmorphic Wi-Fi web controller built on **NodeMCU ESP8266** to ring or silence an **Automatic School Bell** (via a relay module or bench-test LED on pin `D3`). Includes the standalone HTML/CSS/JS UI design prototype inside [`web_mockup/`](./web_mockup/).

---

## Wiring Guide (Where to Join Each Wire)

| Component | Pin | Connect To NodeMCU ESP8266 | Notes |
|---|---|---|---|
| **Relay Module / Test LED** | `IN` (or LED `+` via **220 Ω**) | `D3` (`GPIO 0`) | Keep `D3` HIGH/floating during boot |
| **Relay Module / Test LED** | `VCC` / `GND` | `3V3` (or `Vin`) / `GND` | Common ground |
| **School Bell Load** | `COM` & `NO` | Relay switched contacts | Wire in series with bell power |

---

## Setup & Usage

1. Set `ssid` and `password` in [`esp8266_wifi_school_bell_webserver.ino`](./esp8266_wifi_school_bell_webserver.ino).
2. Upload to **NodeMCU 1.0 (ESP-12E Module)** and open **Serial Monitor (`115200` baud)**.
3. Open `http://<ESP8266_IP>/` on any phone/computer on the same Wi-Fi network and click **ON** or **OFF**.
