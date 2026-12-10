# Troubleshooting FAQ

### 1. My 16×2 I2C LCD lights up, but shows blank boxes or nothing at all
- Turn the blue **contrast potentiometer** on the back I2C module clockwise/counter-clockwise until blocks/text appear.
- Verify your module's I2C address (`0x27` vs `0x3F`) by flashing [`i2c_bus_scanner`](../../projects/01-sensors-and-meters/i2c_bus_scanner/).

### 2. Upload fails with `avrdude: stk500_recv(): programmer is not responding`
- If you are using an **HC-05 Bluetooth module** on pins `D0` (`RX`) and `D1` (`TX`), unplug those two jumper wires while uploading, then plug them back in after upload succeeds.
- Verify you selected the right **Board** and **Port** under **Tools** in Arduino IDE.

### 3. `RF` or `RFID` sketch fails to compile (`RFID.h: No such file` or `RH_ASK.h: No such file`)
- Copy both folders from [`libraries/`](../../libraries/) (`RFID/` and `RadioHead/`) into `~/Documents/Arduino/libraries/` (macOS) or `Documents\Arduino\libraries\` (Windows).

### 4. My ESP8266 `.local` URL (e.g. `http://schoolbell.local`) doesn't open on Android
- macOS, iOS, and modern Windows 10/11 support mDNS (`.local`) out of the box. On older Android devices, check **Serial Monitor (`115200` baud)** for the numeric IP address (e.g. `http://192.168.1.42`).
