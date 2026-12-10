# ESP8266 Wi-Fi Multi-LED Home Automation (Siri Shortcuts Ready)

> **Difficulty:** Beginner-Intermediate · **Board:** NodeMCU 1.0 (ESP-12E / ESP8266) · **Sketch:** [`esp8266_wifi_led_home_automation.ino`](./esp8266_wifi_led_home_automation.ino)

Hosts a fast web server on NodeMCU ESP8266 to toggle three independent LEDs (or relay channels) over Wi-Fi via browser buttons or voice automation like **Apple Siri Shortcuts**.

---

## Wiring Guide (Where to Join Each Wire)

| Component | Pin | Connect To NodeMCU ESP8266 | Notes |
|---|---|---|---|
| **Red LED** | `+` / `-` | `D1` (`GPIO 5`, via **220 Ω**) / `GND` | Toggled by `/red` |
| **Green LED** | `+` / `-` | `D2` (`GPIO 4`, via **220 Ω**) / `GND` | Toggled by `/green` |
| **Yellow LED** | `+` / `-` | `D3` (`GPIO 0`, via **220 Ω**) / `GND` | Toggled by `/yellow` |

---

## Connecting with Apple Siri Shortcuts

1. Update `ssid` and `password` inside [`wifi_info.h`](./wifi_info.h) and upload the sketch.
2. Check **Serial Monitor (`115200` baud)** for the ESP8266's local IP address (e.g. `192.168.1.42`).
3. In the iPhone **Shortcuts** app, create a shortcut named *"Toggle Red Light"* → add **Get Contents of URL** → set URL to `http://192.168.1.42/red`.
4. Say *"Hey Siri, Toggle Red Light"*!
