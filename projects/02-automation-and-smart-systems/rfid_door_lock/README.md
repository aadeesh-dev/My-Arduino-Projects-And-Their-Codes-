# Smart RFID Door Lock

> **Difficulty:** Intermediate · **Board:** Arduino Uno / Nano · **Sketch:** [`rfid_door_lock.ino`](./rfid_door_lock.ino)

An access-control door lock powered by an **RC522 13.56 MHz RFID reader** over SPI, a **Servo** deadbolt actuator, status LEDs, and an automatic **5-second auto-relock timer**.

![RFID Door Lock Wiring Schematic](./assets/schematic.webp)

---

## Wiring Guide (Where to Join Each Wire)

| Component | Module / Wire Pin | Connect To Arduino Uno/Nano | Notes |
|---|---|---|---|
| **MFRC522 RFID Reader** | `3.3V` | `3.3V` | **NEVER connect RC522 to 5V!** |
| **MFRC522 RFID Reader** | `RST` | `D9` | Reset pin |
| **MFRC522 RFID Reader** | `GND` | `GND` | Common ground |
| **MFRC522 RFID Reader** | `IRQ` | *Not connected* | Unused |
| **MFRC522 RFID Reader** | `MISO` | `D12` | Hardware SPI Master-In Slave-Out |
| **MFRC522 RFID Reader** | `MOSI` | `D11` | Hardware SPI Master-Out Slave-In |
| **MFRC522 RFID Reader** | `SCK` | `D13` | Hardware SPI Clock |
| **MFRC522 RFID Reader** | `SDA` (`SS`) | `D10` | SPI Slave Select |
| **Door Lock Servo** | Signal (Orange) | `D3` | Rotates `0°` (lock) ↔ `100°` (unlock) |
| **Door Lock Servo** | `VCC` (Red) / `GND` (Brown) | `5V` / `GND` | Servo power |
| **Red LED (Denied)** | Anode (`+`) | `D5` (via **220 Ω resistor**) | Flashes twice on unknown card |
| **Green LED (Granted)** | Anode (`+`) | `D6` (via **220 Ω resistor**) | Flashes twice on valid card |
| **Both LEDs** | Cathode (`-`) | `GND` | Ground return |

---

## Required Libraries

- **SPI** & **Servo** (built into the Arduino IDE)
- **RFID** — included in this repository at [`libraries/RFID/`](../../../libraries/RFID/) (copy into your `Documents/Arduino/libraries/` folder).

---

## Registering Your Own RFID Cards

1. Upload [`rfid_door_lock.ino`](./rfid_door_lock.ino) and open **Serial Monitor (`9600` baud)**.
2. Tap your RFID card or keychain fob on the RC522 antenna.
3. Copy the printed `Card ID: ...` number into the `accessGranted[]` array at the top of the sketch and re-upload!
