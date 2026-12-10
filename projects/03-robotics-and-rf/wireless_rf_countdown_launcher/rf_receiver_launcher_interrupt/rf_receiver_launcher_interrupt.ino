/*
  ==============================================================================
  PROJECT: Wireless Countdown Launcher — Receiver Unit (Simple Interrupt RF)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  An alternative receiver sketch for simple 433MHz keyfob/trigger modules that
  output a digital pulse directly onto Interrupt Pin 3 (instead of RadioHead
  data packets). Uses `attachInterrupt()` on FALLING edge to catch remote
  start triggers immediately, even between button checks.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  RF Receiver Digital Out  -> Digital Pin 3 (Hardware External Interrupt INT1)
  RF Receiver VCC / GND    -> 5V / GND
  Relay Module IN1         -> Digital Pin 10 (Active LOW)
  Relay Module IN2         -> Digital Pin 11 (Active LOW)
  Buzzer (+) / (-)         -> Digital Pin 9 / GND
  START/PAUSE Button       -> Digital Pin 4 <-> GND (INPUT_PULLUP)
  DEC (-) Button           -> Digital Pin 5 <-> GND (INPUT_PULLUP)
  INC (+) Button           -> Digital Pin 6 <-> GND (INPUT_PULLUP)
  RESET Button             -> Digital Pin 7 <-> GND (INPUT_PULLUP)
  16x2 I2C LCD SDA / SCL   -> Analog Pin A4 / A5
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Wire (built into Arduino IDE)
  - LCD_I2C (by Blackhack — from Arduino Library Manager)
  ==============================================================================
*/

#include <Wire.h>              // I2C communication for LCD
#include <LCD_I2C.h>           // 16x2 I2C LCD library (consistent across repo)

// ===== Pin Assignments =====
const uint8_t RELAY1_PIN = 10;
const uint8_t RELAY2_PIN = 11;
const uint8_t BUZZER_PIN = 9;
const uint8_t RF_PIN = 3; // Interrupt-capable pin (D2 or D3 on Arduino Uno)

const uint8_t SW_RESET_PIN = 7;
const uint8_t SW_INC_PIN = 6;
const uint8_t SW_DEC_PIN = 5;
const uint8_t SW_START_PIN = 4;

// ===== Constants =====
const unsigned long RELAY_HOLD_MS = 5000UL;
const unsigned long TIMER_MAX_SECONDS = 3600UL;
const unsigned long DEBOUNCE_MS = 150;

const unsigned int BUZZER_BEEP_MS = 120;
const unsigned int BUZZER_FINAL_MS = 1000;

// ===== LCD =====
LCD_I2C lcd(0x27, 16, 2);

// ===== State =====
// `volatile` is required for variables modified inside an interrupt (ISR)
volatile bool rfStartRequest = false;
unsigned long remainingSeconds = 0;
bool running = false;
bool relaysActive = false;

unsigned long lastBtnReset = 0;
unsigned long lastBtnInc = 0;
unsigned long lastBtnDec = 0;
unsigned long lastBtnStart = 0;

bool prevResetState = false;
bool prevIncState = false;
bool prevDecState = false;
bool prevStartState = false;

unsigned long lastTick = 0;

// Returns true when an INPUT_PULLUP button is pressed
inline bool isPressed(uint8_t pin) { return digitalRead(pin) == LOW; }

// Interrupt Service Routine (ISR): runs instantly when RF_PIN drops HIGH -> LOW
void rfPulse() { rfStartRequest = true; }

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

void setupPins() {
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, HIGH); // Relays OFF (Active LOW)
  digitalWrite(RELAY2_PIN, HIGH);

  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  pinMode(SW_RESET_PIN, INPUT_PULLUP);
  pinMode(SW_INC_PIN, INPUT_PULLUP);
  pinMode(SW_DEC_PIN, INPUT_PULLUP);
  pinMode(SW_START_PIN, INPUT_PULLUP);

  // Attach hardware interrupt to RF_PIN on FALLING edge (HIGH -> LOW)
  pinMode(RF_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(RF_PIN), rfPulse, FALLING);
}

void setup() {
  Serial.begin(115200);
  setupPins();

  lcd.begin();
  lcd.backlight();

  remainingSeconds = 0;
  running = false;
  relaysActive = false;
  lastTick = millis();
  updateLCD();
  Serial.println(F("System Ready (Interrupt RF mode)."));
}

void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("Timer: ");
  unsigned long s = remainingSeconds;
  unsigned int mins = s / 60;
  unsigned int secs = s % 60;
  char buf[6];
  sprintf(buf, "%02u:%02u", mins, secs);
  lcd.print(buf);
  lcd.print("    ");

  lcd.setCursor(0, 1);
  if (relaysActive) lcd.print("STATUS: FIRE     ");
  else if (running) lcd.print("STATUS: RUNNING  ");
  else if (remainingSeconds == 0) lcd.print("STATUS: ZERO-LOCK");
  else lcd.print("STATUS: STOPPED  ");
}

void increaseTimerPerPress() {
  unsigned long before = remainingSeconds;
  if (remainingSeconds < 60) remainingSeconds += 5;
  else remainingSeconds += 30;
  if (remainingSeconds > TIMER_MAX_SECONDS) remainingSeconds = TIMER_MAX_SECONDS;
  Serial.print(F("Increase: ")); Serial.print(before); Serial.print(F(" -> ")); Serial.println(remainingSeconds);
  updateLCD();
}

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

void activateRelays() {
  if (relaysActive) return;
  Serial.println(F("Activating relays..."));
  relaysActive = true;

  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);
  updateLCD();
  finalBeep();

  delay(RELAY_HOLD_MS);

  digitalWrite(RELAY1_PIN, HIGH);
  digitalWrite(RELAY2_PIN, HIGH);
  relaysActive = false;
  Serial.println(F("Relays released."));
  updateLCD();
}

void handleButtons() {
  unsigned long now = millis();

  bool resetPressed = isPressed(SW_RESET_PIN);
  if (resetPressed && !prevResetState && now - lastBtnReset > DEBOUNCE_MS) {
    lastBtnReset = now;
    running = false;
    remainingSeconds = 0;
    Serial.println(F("RESET -> Timer reset to 0"));
    updateLCD();
  }
  prevResetState = resetPressed;

  bool incPressed = isPressed(SW_INC_PIN);
  if (incPressed && !prevIncState && now - lastBtnInc > DEBOUNCE_MS) {
    lastBtnInc = now;
    increaseTimerPerPress();
  }
  prevIncState = incPressed;

  bool decPressed = isPressed(SW_DEC_PIN);
  if (decPressed && !prevDecState && now - lastBtnDec > DEBOUNCE_MS) {
    lastBtnDec = now;
    decreaseTimerPerPress();
  }
  prevDecState = decPressed;

  bool startPressed = isPressed(SW_START_PIN);
  if (startPressed && !prevStartState && now - lastBtnStart > DEBOUNCE_MS) {
    lastBtnStart = now;

    if (remainingSeconds == 0) {
      Serial.println(F("START blocked: timer = 0"));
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

// Handle RF trigger flag set by the ISR
void processRF() {
  if (!rfStartRequest) return;
  rfStartRequest = false;
  Serial.println(F("RF start received."));

  if (remainingSeconds == 0) {
    Serial.println(F("RF start blocked (0s)."));
    tone(BUZZER_PIN, 1200, 120);
    return;
  }
  running = !running;
  lastTick = millis();
  updateLCD();
}

void handleCountdownTick() {
  if (!running) return;
  unsigned long now = millis();
  if (now - lastTick >= 1000UL) {
    unsigned long elapsed = (now - lastTick) / 1000UL;
    lastTick += elapsed * 1000UL;

    if (remainingSeconds <= elapsed) remainingSeconds = 0;
    else remainingSeconds -= elapsed;

    updateLCD();

    if (remainingSeconds > 0 && remainingSeconds <= 5) shortBeep();

    if (remainingSeconds == 0 && running) {
      running = false;
      Serial.println(F("Countdown done -> FIRE!"));
      updateLCD();
      activateRelays();
    }
  }
}

void loop() {
  handleButtons();
  processRF();
  handleCountdownTick();
  delay(10);
}
