/*
  ==============================================================================
  PROJECT: Wireless 433MHz RF Countdown Launcher — Receiver Unit (RadioHead ASK)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate-Advanced
  ==============================================================================

  HOW IT WORKS:
  Receives wireless `"START"` commands from `rf_transmitter_remote.ino` (or uses
  local control buttons) to run a programmable countdown timer on a 16x2 I2C LCD:
  - Zero-Lock safety: Timer refuses to start if set to 00:00.
  - Plays countdown warning beeps during the last 5 seconds.
  - Triggers an external music/sound module at T-3 seconds (Pin 2).
  - Fires dual active-LOW relays for 5 seconds when the timer hits 00:00.

  SAFETY NOTE: Keep igniters/loads disconnected during bench testing! Verify
  relay behavior with LEDs or a multimeter before connecting any pyrotechnic
  or high-current igniter circuit.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  433MHz RF RX VCC         -> 5V
  433MHz RF RX GND         -> GND
  433MHz RF RX DATA        -> Digital Pin 3
  Relay Module IN1         -> Digital Pin 10 (Active LOW)
  Relay Module IN2         -> Digital Pin 11 (Active LOW)
  Relay Module VCC / GND   -> 5V / GND
  Buzzer (+)               -> Digital Pin 9
  Buzzer (-)               -> GND
  Music Trigger Module     -> Digital Pin 2 (pulses HIGH for 200ms at T-3s)
  START/PAUSE Button       -> Digital Pin 4 <-> GND (INPUT_PULLUP)
  DEC (-) Timer Button     -> Digital Pin 5 <-> GND (INPUT_PULLUP)
  INC (+) Timer Button     -> Digital Pin 6 <-> GND (INPUT_PULLUP)
  RESET Button             -> Digital Pin 7 <-> GND (INPUT_PULLUP)
  16x2 I2C LCD VCC / GND   -> 5V / GND
  16x2 I2C LCD SDA / SCL   -> Analog Pin A4 / A5
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Wire & SPI (built into Arduino IDE)
  - LCD_I2C (by Blackhack — from Arduino Library Manager)
  - RadioHead (included in this repository's `libraries/RadioHead/` folder)
  ==============================================================================
*/

#include <Wire.h>              // I2C bus for the 16x2 LCD
#include <LCD_I2C.h>           // Driver for PCF8574 16x2 I2C LCD (consistent across repo)
#include <RH_ASK.h>            // RadioHead 433MHz ASK wireless library
#include <SPI.h>               // Required by RadioHead

// Configure RadioHead ASK receiver: 2000 bps, RX on Pin 3, TX disabled (-1), PTT disabled (-1)
RH_ASK rf(2000, 3, -1, -1);

// ===== Pin Assignments =====
const uint8_t RELAY1_PIN = 10; // Output relay 1 (Active LOW: LOW = ON, HIGH = OFF)
const uint8_t RELAY2_PIN = 11; // Output relay 2 (Active LOW: LOW = ON, HIGH = OFF)
const uint8_t BUZZER_PIN = 9;  // Piezo/passive buzzer for countdown beeps
const uint8_t MUSIC_PIN = 2;   // Triggers an external sound/music player at T-3 seconds

const uint8_t SW_RESET_PIN = 7; // Pushbutton: resets timer to 00:00
const uint8_t SW_INC_PIN = 6;   // Pushbutton: increases timer (+5s under 1m, +30s above)
const uint8_t SW_DEC_PIN = 5;   // Pushbutton: decreases timer
const uint8_t SW_START_PIN = 4; // Pushbutton: starts or pauses the countdown

// ===== Timing & Limits =====
const unsigned long RELAY_HOLD_MS = 5000UL;     // Keep relays energized for 5 seconds on fire
const unsigned long TIMER_MAX_SECONDS = 3600UL; // Maximum countdown limit (60 minutes)
const unsigned long DEBOUNCE_MS = 150;          // Button debounce filter (150 ms)
const unsigned int BUZZER_BEEP_MS = 120;        // Short beep duration (ms)
const unsigned int BUZZER_FINAL_MS = 1000;      // Long final launch beep duration (ms)

// ===== LCD Object =====
LCD_I2C lcd(0x27, 16, 2); // 16x2 I2C LCD at address 0x27

// ===== System State Variables =====
unsigned long remainingSeconds = 0;
bool running = false;
bool relaysActive = false;

// Button debounce timestamps
unsigned long lastBtnReset = 0;
unsigned long lastBtnInc = 0;
unsigned long lastBtnDec = 0;
unsigned long lastBtnStart = 0;

// Previous button states (HIGH = unpressed) to detect a fresh press edge
bool prevResetState = HIGH;
bool prevIncState = HIGH;
bool prevDecState = HIGH;
bool prevStartState = HIGH;

// Countdown 1-second tick tracker
unsigned long lastTick = 0;

// Returns true when an INPUT_PULLUP button is pressed (connected to GND)
inline bool isPressed(uint8_t pin) { return digitalRead(pin) == LOW; }

void shortBeep() {
  tone(BUZZER_PIN, 2000);
  delay(BUZZER_BEEP_MS);
  noTone(BUZZER_PIN);
}

void finalBeep() {
  tone(BUZZER_PIN, 1500);
  delay(BUZZER_FINAL_MS);
  noTone(BUZZER_PIN);
}

// Configure all GPIO pins safely at boot
void setupPins() {
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, HIGH); // Start with relays OFF (Active LOW!)
  digitalWrite(RELAY2_PIN, HIGH);

  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  pinMode(MUSIC_PIN, OUTPUT);
  digitalWrite(MUSIC_PIN, LOW);

  // Use internal pull-ups so buttons simply connect between pin and GND
  pinMode(SW_RESET_PIN, INPUT_PULLUP);
  pinMode(SW_INC_PIN, INPUT_PULLUP);
  pinMode(SW_DEC_PIN, INPUT_PULLUP);
  pinMode(SW_START_PIN, INPUT_PULLUP);
}

void setup() {
  Serial.begin(115200);
  setupPins();

  // Initialize I2C LCD and turn on backlight
  lcd.begin();
  lcd.backlight();

  remainingSeconds = 0;
  running = false;
  relaysActive = false;
  lastTick = millis();
  updateLCD();
  Serial.println(F("System Ready."));

  // Initialize 433MHz RF receiver
  if (!rf.init()) {
    Serial.println(F("RF init failed!"));
  } else {
    Serial.println(F("RF receiver ready."));
  }
}

// Refresh both rows of the 16x2 LCD
void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("Timer: ");
  unsigned long s = remainingSeconds;
  unsigned int mins = s / 60;
  unsigned int secs = s % 60;
  char buf[6];
  sprintf(buf, "%02u:%02u", mins, secs); // Format as MM:SS
  lcd.print(buf);
  lcd.print("    ");

  lcd.setCursor(0, 1);
  if (relaysActive) lcd.print("STATUS: FIRE     ");
  else if (running) lcd.print("STATUS: RUNNING  ");
  else if (remainingSeconds == 0) lcd.print("STATUS: ZERO-LOCK");
  else lcd.print("STATUS: STOPPED  ");
}

// Add time to countdown (+5s if < 1 min, +30s otherwise)
void increaseTimerPerPress() {
  unsigned long before = remainingSeconds;
  if (remainingSeconds < 60) remainingSeconds += 5;
  else remainingSeconds += 30;
  if (remainingSeconds > TIMER_MAX_SECONDS) remainingSeconds = TIMER_MAX_SECONDS;
  Serial.print(F("Increase: ")); Serial.print(before); Serial.print(F(" -> ")); Serial.println(remainingSeconds);
  updateLCD();
}

// Subtract time from countdown
void decreaseTimerPerPress() {
  unsigned long before = remainingSeconds;
  if (remainingSeconds == 0) return;

  if (remainingSeconds <= 60) {
    if (remainingSeconds <= 5) remainingSeconds = 0;
    else remainingSeconds -= 5;
  } else {
    if (remainingSeconds <= 30) remainingSeconds = 0;
    else remainingSeconds -= 30;
  }
  Serial.print(F("Decrease: ")); Serial.print(before); Serial.print(F(" -> ")); Serial.println(remainingSeconds);
  updateLCD();
}

// Energize both relays for RELAY_HOLD_MS (5 seconds), then release
void activateRelays() {
  if (relaysActive) return;
  Serial.println(F("Activating relays..."));
  relaysActive = true;

  digitalWrite(RELAY1_PIN, LOW); // LOW turns active-LOW relay ON
  digitalWrite(RELAY2_PIN, LOW);
  updateLCD();
  finalBeep();

  delay(RELAY_HOLD_MS);

  digitalWrite(RELAY1_PIN, HIGH); // HIGH turns active-LOW relay OFF
  digitalWrite(RELAY2_PIN, HIGH);
  relaysActive = false;
  Serial.println(F("Relays released."));
  updateLCD();
}

// Read and debounce all 4 local control pushbuttons
void handleButtons() {
  unsigned long now = millis();

  // RESET button
  bool resetPressed = isPressed(SW_RESET_PIN);
  if (resetPressed && !prevResetState && now - lastBtnReset > DEBOUNCE_MS) {
    lastBtnReset = now;
    running = false;
    remainingSeconds = 0;
    Serial.println(F("RESET -> Timer reset to 0"));
    updateLCD();
  }
  prevResetState = resetPressed;

  // INCREASE button
  bool incPressed = isPressed(SW_INC_PIN);
  if (incPressed && !prevIncState && now - lastBtnInc > DEBOUNCE_MS) {
    lastBtnInc = now;
    increaseTimerPerPress();
  }
  prevIncState = incPressed;

  // DECREASE button
  bool decPressed = isPressed(SW_DEC_PIN);
  if (decPressed && !prevDecState && now - lastBtnDec > DEBOUNCE_MS) {
    lastBtnDec = now;
    decreaseTimerPerPress();
  }
  prevDecState = decPressed;

  // START / PAUSE toggle button
  bool startPressed = isPressed(SW_START_PIN);
  if (startPressed && !prevStartState && now - lastBtnStart > DEBOUNCE_MS) {
    lastBtnStart = now;

    if (remainingSeconds == 0) {
      Serial.println(F("START blocked: timer = 0 (Zero-Lock)"));
      tone(BUZZER_PIN, 1000, 120);
    } else {
      running = !running;
      if (running) {
        lastTick = now;
        Serial.println(F("Countdown STARTED"));
        shortBeep();
      } else {
        Serial.println(F("Countdown PAUSED"));
        tone(BUZZER_PIN, 800, 120);
      }
      updateLCD();
    }
  }
  prevStartState = startPressed;
}

// Check for incoming wireless RF packets from the remote transmitter
void processRF() {
  uint8_t buf[32];
  uint8_t buflen = sizeof(buf) - 1; // Reserve 1 byte for null terminator '\0'

  if (rf.recv(buf, &buflen)) {
    buf[buflen] = '\0'; // Turn received bytes into a valid C string
    Serial.print(F("RF msg: "));
    Serial.println((char *)buf);

    // Visual and audio confirmation of RF signal
    tone(BUZZER_PIN, 1800, 120);
    lcd.setCursor(0, 1);
    lcd.print("RF: ");
    lcd.print((char *)buf);
    lcd.print("        ");
    delay(150);
    updateLCD();

    // Toggle countdown if the remote sent "START"
    if (strcmp((char *)buf, "START") == 0) {
      if (remainingSeconds == 0) {
        Serial.println(F("RF start blocked (0s)."));
        tone(BUZZER_PIN, 1200, 150);
        return;
      }
      running = !running;
      if (running) {
        lastTick = millis();
        Serial.println(F("RF -> Countdown STARTED"));
        shortBeep();
      } else {
        Serial.println(F("RF -> Countdown PAUSED"));
        tone(BUZZER_PIN, 800, 120);
      }
      updateLCD();
    }
  }
}

// Decrement timer once per second and fire relays at 00:00
void handleCountdownTick() {
  if (!running) return;
  unsigned long now = millis();

  if (now - lastTick >= 1000UL) {
    unsigned long elapsed = (now - lastTick) / 1000UL;
    lastTick += elapsed * 1000UL;

    if (remainingSeconds <= elapsed) remainingSeconds = 0;
    else remainingSeconds -= elapsed;

    updateLCD();

    // Final 5-second warning beeps
    if (remainingSeconds > 0 && remainingSeconds <= 5) shortBeep();

    // Trigger external music/sound module at T-3 seconds
    if (remainingSeconds == 3) {
      Serial.println(F("Triggering music module at T-3s!"));
      digitalWrite(MUSIC_PIN, HIGH);
      delay(200);
      digitalWrite(MUSIC_PIN, LOW);
    }

    // Countdown reached 00:00 -> FIRE!
    if (remainingSeconds == 0 && running) {
      running = false;
      Serial.println(F("Countdown done -> FIRE!"));
      updateLCD();
      activateRelays();
    }
  }
}

void loop() {
  handleButtons();       // Poll local buttons
  processRF();           // Poll 433MHz wireless RF receiver
  handleCountdownTick(); // Update 1-second countdown
  delay(10);             // Small loop stability delay
}
