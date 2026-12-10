/*
  ==============================================================================
  PROJECT: Interactive Digital Logic Gates Simulator (XOR & XNOR)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Demonstrates digital boolean logic gates in hardware using pushbuttons as
  binary inputs (0 = unpressed, 1 = pressed) and LEDs as outputs:
  - XOR Gate  (A ^ B): LED turns ON only when A and B are DIFFERENT (0,1 or 1,0).
  - XNOR Gate !(C ^ D): LED turns ON only when C and D are IDENTICAL (0,0 or 1,1).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  XOR Input Button A       -> Digital Pin 5 <-> GND (INPUT_PULLUP)
  XOR Input Button B       -> Digital Pin 4 <-> GND (INPUT_PULLUP)
  XNOR Input Button C      -> Digital Pin 2 <-> GND (INPUT_PULLUP)
  XNOR Input Button D      -> Digital Pin 3 <-> GND (INPUT_PULLUP)
  XOR Output LED (+)       -> Digital Pin 6 (via a 220 Ohm resistor)
  XOR Output LED (-)       -> GND
  XNOR Output LED (+)      -> Digital Pin 7 (via a 220 Ohm resistor)
  XNOR Output LED (-)      -> GND
  ------------------------------------------------------------------------------
  Note: No external pull-up/pull-down resistors are needed for the buttons
  because we enable the Arduino's built-in `INPUT_PULLUP` resistors!

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

// Input button pins for the XOR gate
const int btnXOR1 = 5;
const int btnXOR2 = 4;

// Input button pins for the XNOR gate
const int btnXNOR1 = 2;
const int btnXNOR2 = 3;

// Output LED pins showing the logic gate results
const int ledXOR = 6;
const int ledXNOR = 7;

void setup() {
  // Enable internal pull-up resistors: unpressed button = HIGH (1), pressed = LOW (0)
  pinMode(btnXOR1, INPUT_PULLUP);
  pinMode(btnXOR2, INPUT_PULLUP);
  pinMode(btnXNOR1, INPUT_PULLUP);
  pinMode(btnXNOR2, INPUT_PULLUP);

  // Set both LED pins as outputs
  pinMode(ledXOR, OUTPUT);
  pinMode(ledXNOR, OUTPUT);
}

void loop() {
  // Read button states and invert (!) so: Pressed = true (1), Unpressed = false (0)
  bool a = !digitalRead(btnXOR1);
  bool b = !digitalRead(btnXOR2);
  bool c = !digitalRead(btnXNOR1);
  bool d = !digitalRead(btnXNOR2);

  // XOR operation (Exclusive OR): true when inputs differ
  bool xorResult = a ^ b;

  // XNOR operation (Exclusive NOR): true when inputs match (opposite of XOR)
  bool xnorResult = !(c ^ d);

  // Light up each LED according to its boolean logic result (HIGH = 1, LOW = 0)
  digitalWrite(ledXOR, xorResult);
  digitalWrite(ledXNOR, xnorResult);

  // Brief delay for stable input polling
  delay(20);
}
