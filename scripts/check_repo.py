#!/usr/bin/env python3
"""Validate Arduino repository structure, documentation, and secret hygiene."""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent.parent
PROJECTS_DIR = ROOT / "projects"

# Patterns that should never be committed with real personal values
FORBIDDEN_PATTERNS = [
    (re.compile(r"Abhas-AirFiber", re.IGNORECASE), "Hardcoded personal Wi-Fi SSID"),
    (re.compile(r"Amanagam123", re.IGNORECASE), "Hardcoded Wi-Fi password"),
    (re.compile(r"FTTH-E7A2", re.IGNORECASE), "Hardcoded personal Wi-Fi SSID"),
    (re.compile(r"20101980"), "Hardcoded Wi-Fi password"),
    (re.compile(r"ad89f501cfa4aee3e70621e73d4c802b", re.IGNORECASE), "Hardcoded OpenWeatherMap API key"),
]


def main() -> int:
    errors: list[str] = []

    if not PROJECTS_DIR.is_dir():
        print("ERROR: Missing projects/ directory")
        return 1

    ino_files = sorted(PROJECTS_DIR.rglob("*.ino"))
    if not ino_files:
        print("ERROR: No .ino sketches found under projects/")
        return 1

    print(f"Found {len(ino_files)} Arduino/ESP8266 sketches.")

    # 1. Verify Arduino IDE rule: <folder>/<folder>.ino
    for ino in ino_files:
        if ino.stem != ino.parent.name:
            errors.append(
                f"Sketch filename mismatch (Arduino IDE requires matching folder): {ino.relative_to(ROOT)}"
            )

        content = ino.read_text(encoding="utf-8", errors="replace")

        # 2. Verify header wiring guide exists in every sketch
        if "WIRING GUIDE" not in content:
            errors.append(f"Missing WIRING GUIDE header comment in {ino.relative_to(ROOT)}")

        # 3. Verify no hardcoded personal secrets
        for pattern, label in FORBIDDEN_PATTERNS:
            if pattern.search(content):
                errors.append(f"{label} found in {ino.relative_to(ROOT)}")

    # Check headers too for secrets
    for hdr in sorted(PROJECTS_DIR.rglob("*.h")):
        content = hdr.read_text(encoding="utf-8", errors="replace")
        for pattern, label in FORBIDDEN_PATTERNS:
            if pattern.search(content):
                errors.append(f"{label} found in {hdr.relative_to(ROOT)}")

    # 4. Verify every top-level project folder has a README.md
    for category in sorted(PROJECTS_DIR.iterdir()):
        if not category.is_dir():
            continue
        for project in sorted(category.iterdir()):
            if not project.is_dir():
                continue
            readme = project / "README.md"
            if not readme.is_file():
                errors.append(f"Missing README.md in {project.relative_to(ROOT)}")
            else:
                text = readme.read_text(encoding="utf-8", errors="replace")
                if "Wiring Guide" not in text:
                    errors.append(f"Missing 'Wiring Guide' section in {readme.relative_to(ROOT)}")

    if errors:
        print("\nValidation FAILED:")
        for err in errors:
            print(f"  - {err}")
        return 1

    print("All structure, documentation, and secret checks PASSED!")
    return 0


if __name__ == "__main__":
    sys.exit(main())
