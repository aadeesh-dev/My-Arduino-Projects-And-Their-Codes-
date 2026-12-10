/*
  ==============================================================================
  PROJECT: Wireless 433MHz RF Countdown Launcher — Handheld Remote (Transmitter)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  Pairs with `rf_receiver_launcher.ino`. When you press the remote trigger
  button, this Arduino transmits the wireless 433 MHz ASK message `"START"`
  using the RadioHead (`RH_ASK`) library and plays a short confirmation beep.
  A 1-second cooldown prevents accidental double-triggers.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  433MHz RF TX VCC         -> 5V
  433MHz RF TX GND         -> GND
  433MHz RF TX DATA        -> Digital Pin 12 (Default RadioHead RH_ASK TX pin)
  Trigger Pushbutton Pin 1 -> Digital Pin 4 (uses internal INPUT_PULLUP)
  Trigger Pushbutton Pin 2 -> GND
  Feedback Buzzer (+)      -> Digital Pin 9
  Feedback Buzzer (-)      -> GND
  ------------------------------------------------------------------------------
  Tip: Solder a 17.3 cm straight wire antenna to the RF transmitter's ANT pad
  for reliable long-range outdoor triggering!

  REQUIRED LIBRARIES:
  - SPI (built into Arduino IDE)
  - RadioHead (included in this repository's `libraries/RadioHead/` folder)
  ==============================================================================
*/

#include <RH_ASK.h> // RadioHead Amplitude Shift Keying (433MHz RF) library
#include <SPI.h>    // Required by RadioHead for compilation on AVR boards

// Create default RH_ASK object (2000 bps, TX = Pin 12, RX = Pin 11, PTT = Pin 10)
RH_ASK rf;

#define BUTTON_PIN 4 // Trigger pushbutton connected between Pin 4 and GND
#define BUZZER_PIN 9 // Buzzer gives an audio beep whenever a packet is sent

void setup() {
  // Start Serial Monitor at 9600 baud for status logging
  Serial.begin(9600);

  // Initialize the 433MHz RF transmitter driver
  if (!rf.init()) {
    Serial.println(F("RF Transmitter init failed!"));
  }

  // Enable internal pull-up resistor on Pin 4 (HIGH when unpressed, LOW when pressed)
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println(F("RF Remote Transmitter Ready!"));
}

void loop() {
  // static variables keep their values across loop() iterations
  static unsigned long lastSendTime = 0; // Timestamp of the last RF transmission
  static bool lastButtonState = HIGH;    // Previous button state for edge detection

  // Read current button state (LOW means pressed)
  bool buttonState = digitalRead(BUTTON_PIN);

  // Trigger only on a fresh press (HIGH -> LOW) AND at least 1000ms since last send
  if (buttonState == LOW && lastButtonState == HIGH && millis() - lastSendTime > 1000) {
    const char *msg = "START"; // Message payload expected by the receiver sketch

    // Send the bytes over 433MHz RF and wait until transmission finishes
    rf.send((uint8_t *)msg, strlen(msg));
    rf.waitPacketSent();

    Serial.println(F("RF Packet Sent: START"));
    tone(BUZZER_PIN, 1000, 150); // Short 1000 Hz confirmation beep (150 ms)
    lastSendTime = millis();     // Start 1-second cooldown
  }

  // Save current state for the next loop check
  lastButtonState = buttonState;
}
