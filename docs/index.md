# Arduino & ESP8266 Projects Documentation Hub

Welcome to the documentation hub for **Aadeesh Jain's Arduino & ESP8266 Projects Collection** — **23 hardware projects (26 compilable sketches)** engineered with both **beginner-friendly pin-by-pin wiring guides** and **advanced embedded systems & robotics architecture**.

---

## Documentation Guides

- **[Wiring Basics & Pinouts](./wiki/Wiring-Basics-and-Pinouts.md)** — Pin mapping tables, common mistakes, 3.3V vs 5V safety, and upload tips
- **[Control Theory & DSP Guide](./wiki/Control-Theory-and-DSP-Guide.md)** — Median + EMA filtering, Schmitt Trigger hysteresis, Finite State Machines, and 100 Hz motor slew-rate ramping
- **[Troubleshooting FAQ](./wiki/Troubleshooting-FAQ.md)** — Fast fixes for LCD contrast, HC-05 upload locks, mDNS, and custom libraries
- **[Browse All Projects on GitHub](https://github.com/aadeesh-dev/My-Arduino-Projects-And-Their-Codes-)**

---

## Engineering Highlights Across the Repository

| Technique | Where Used | Benefit |
|---|---|---|
| **3/5-Sample Median + EMA DSP** | Ultrasonic meters, dustbin, dispenser, blind stick | Rejects acoustic multipath spikes & sensor jitter |
| **100 Hz Slew-Rate Limiter + Deadband** | Bluetooth RC Cars (`L298N` & `AFMotor`) | Eliminates battery brownouts, wheel slip & stalling |
| **CRC-Protected 433 MHz RF + Abort FSM** | Wireless RF Countdown Launcher | Blocks RF noise false triggers; `RESET` aborts firing mid-hold |
| **EEPROM Key Store + 3-Strike Lockout** | Smart RFID Door Lock | Saves UIDs across power loss + 15s brute-force lockout |
| **Bidirectional Crossing FSM** | Automatic Railway Crossing | Handles trains from either direction + carriage gaps |
| **JSON REST APIs + mDNS + Watchdogs** | ESP8266 Weather & Smart Home | Zero-flicker live dashboards & `.local` Siri Shortcuts |
