# Contributing to Arduino Projects & Guides

Thank you for checking out or contributing to this repository! Whether you're fixing a wiring typo, adding a new sensor project, or improving beginner explanations, your contributions are always welcome.

---

## Project Structure Rules

Every project lives under `projects/<category>/<project_name>/` and follows strict **Arduino IDE + CI/CD** conventions:

1. **Matching Folder & Sketch Name:**  
   The `.ino` file name **must** exactly match its parent folder name:
   ```text
   projects/01-sensors-and-meters/my_new_sensor/
   ├── my_new_sensor.ino
   └── README.md
   ```
2. **Header Wiring Table in the `.ino` File:**  
   Include a clear ASCII wiring table at the very top of your `.ino` file showing exactly where each sensor/module pin connects on the Arduino or ESP8266.
3. **Beginner-Friendly Code Comments:**  
   Explain *what* each setup step, library, pin mode, and math formula does so a first-time maker can follow along easily.
4. **Project `README.md`:**  
   Include a `README.md` inside the project folder listing components required, required libraries, pinout table, and any setup/calibration notes.
5. **No Hardcoded Secrets:**  
   Never commit personal Wi-Fi SSIDs, Wi-Fi passwords, or API keys. Always use `"YOUR_WIFI_SSID"`, `"YOUR_WIFI_PASSWORD"`, and `"YOUR_API_KEY"`.

---

## Testing Your Changes Locally

Before opening a Pull Request, run the validation script and (optionally) test compilation with `arduino-cli`:

```bash
python3 scripts/check_repo.py
```

If you have `arduino-cli` installed:

```bash
arduino-cli compile --fqbn arduino:avr:uno --library ./libraries/RFID --library ./libraries/RadioHead projects/01-sensors-and-meters/my_new_sensor/my_new_sensor.ino
```

---

## Pull Request Process

1. Fork the repository and create a feature branch (`git checkout -b feat/add-servo-radar`).
2. Commit clear, descriptive changes.
3. Ensure GitHub Actions (`Compile All Sketches` and `Repository Quality Checks`) pass on your PR.
