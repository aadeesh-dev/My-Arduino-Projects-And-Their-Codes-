# Bundled Custom Arduino Libraries

Most libraries used across this repository are installed directly from the **Arduino IDE Library Manager** (see the root [README](../README.md) or each project's `README.md`).

However, two legacy / third-party libraries are **not** available in the official Arduino Library Registry under the exact APIs used here, so they are bundled in this folder for plug-and-play builds and CI/CD:

| Library Folder | Used By | Origin / Author |
|---|---|---|
| [`RFID/`](./RFID/) | [`rfid_door_lock`](../projects/02-automation-and-smart-systems/rfid_door_lock/) | RC522 `RFID.h` (Miguel Balboa / Dr. Leong / B2CQSHOP / YFRobot) |
| [`RadioHead/`](./RadioHead/) | [`wireless_rf_countdown_launcher`](../projects/03-robotics-and-rf/wireless_rf_countdown_launcher/) | AirSpayce RadioHead (`RH_ASK.h`) 433MHz RF driver |

## How to Install Locally

Copy `RFID/` and `RadioHead/` into your Arduino sketchbook libraries folder:

- **macOS:** `~/Documents/Arduino/libraries/`
- **Windows:** `Documents\Arduino\libraries\`
- **Linux:** `~/Arduino/libraries/`

Or pass `--library ./libraries/RFID --library ./libraries/RadioHead` when compiling with `arduino-cli`.
