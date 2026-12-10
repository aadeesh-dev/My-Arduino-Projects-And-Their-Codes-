/*
  ==============================================================================
  PROJECT: Ultrasonic Height & Distance Meter (Median DSP + Tare Mode + LCD)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Calibration & Signal Filtering
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 5-Sample Median Filter + EMA Smoothing: Eliminates erratic HC-SR04 jumps
    on LCD digits.
  - Optional Tare / Overhead Height Reference via Serial (`t` = Tare at current
    floor distance, `c` = Clear Tare back to direct distance mode!). When
    mounted overhead on a doorframe, Tare lets it measure a person's standing
    height directly (`Height = FloorRef - MeasuredDistance`).
  - Stability Lock Indicator (`*`) when readings settle within +/- 0.5 cm.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  16x2 I2C LCD VCC         -> 5V
  16x2 I2C LCD GND         -> GND
  16x2 I2C LCD SDA         -> Analog Pin A4 (I2C Data)
  16x2 I2C LCD SCL         -> Analog Pin A5 (I2C Clock)
  Servo Signal (Optional)  -> Digital Pin 11 (Orange wire)
  Servo VCC / GND          -> 5V / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  - Servo (built into the Arduino IDE)
  ==============================================================================
*/

#include <LCD_I2C.h>
#include <Servo.h>

LCD_I2C lcd(0x27, 16, 2);
Servo myServo;

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;
const uint8_t SERVO_PIN = 11;

const float EMA_ALPHA = 0.30f;

float filteredCm = 0.0f;
float prevFilteredCm = 0.0f;
bool hasReading = false;

// Tare reference for overhead doorway mounting (0 = direct distance mode)
float referenceFloorCm = 0.0f;

float pingSingleCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1.0f;

  float cm = (duration * 0.0343f) / 2.0f;
  if (cm < 2.0f || cm > 400.0f) return -1.0f;
  return cm;
}

float pingMedianCm() {
  float samples[5];
  uint8_t n = 0;

  for (uint8_t i = 0; i < 5; i++) {
    float r = pingSingleCm();
    if (r > 0.0f) samples[n++] = r;
    delay(12);
  }
  if (n == 0) return -1.0f;

  for (uint8_t i = 1; i < n; i++) {
    float key = samples[i];
    int8_t j = i - 1;
    while (j >= 0 && samples[j] > key) {
      samples[j + 1] = samples[j];
      j--;
    }
    samples[j + 1] = key;
  }
  return samples[n / 2];
}

void setup() {
  Serial.begin(9600);
  lcd.begin();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print(F("Height Meter Pro"));
  lcd.setCursor(0, 1);
  lcd.print(F("DSP Filter Init "));
  delay(1500);
  lcd.clear();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90);

  Serial.println(F("Commands: 't' = Tare overhead floor ref | 'c' = Clear Tare"));
}

void loop() {
  // Handle optional Serial calibration commands
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if ((cmd == 't' || cmd == 'T') && hasReading) {
      referenceFloorCm = filteredCm;
      Serial.print(F("[CAL] Tare floor reference set to "));
      Serial.print(referenceFloorCm, 1);
      Serial.println(F(" cm"));
    } else if (cmd == 'c' || cmd == 'C') {
      referenceFloorCm = 0.0f;
      Serial.println(F("[CAL] Tare cleared -> Direct distance mode"));
    }
  }

  float medianCm = pingMedianCm();
  if (medianCm > 0.0f) {
    if (!hasReading) {
      filteredCm = medianCm;
      prevFilteredCm = medianCm;
      hasReading = true;
    } else {
      prevFilteredCm = filteredCm;
      filteredCm = (EMA_ALPHA * medianCm) + ((1.0f - EMA_ALPHA) * filteredCm);
    }
  } else {
    hasReading = false;
  }

  if (!hasReading) {
    lcd.setCursor(0, 0);
    lcd.print(F("Out of Range    "));
    lcd.setCursor(0, 1);
    lcd.print(F("Aim at target   "));
    delay(200);
    return;
  }

  // If Tare is active, compute Height = FloorRef - DistanceToHead
  float displayCm = (referenceFloorCm > 0.0f)
                      ? max(0.0f, referenceFloorCm - filteredCm)
                      : filteredCm;

  bool isStable = fabs(filteredCm - prevFilteredCm) < 0.5f;

  // Convert cm to whole feet and remaining inches
  int totalInches = round(displayCm / 2.54f);
  int feet = totalInches / 12;
  int inches = totalInches % 12;

  lcd.setCursor(0, 0);
  lcd.print(referenceFloorCm > 0.0f ? F("Hgt:") : F("Dst:"));
  lcd.print(displayCm, 1);
  lcd.print(F(" cm "));
  lcd.print(isStable ? F("*   ") : F("    ")); // '*' = stable reading lock

  lcd.setCursor(0, 1);
  lcd.print(F("Imp: "));
  lcd.print(feet);
  lcd.print(F("ft "));
  lcd.print(inches);
  lcd.print(F("in     "));

  Serial.print(referenceFloorCm > 0.0f ? F("Height=") : F("Dist="));
  Serial.print(displayCm, 1);
  Serial.print(F(" cm | "));
  Serial.print(feet);
  Serial.print(F(" ft "));
  Serial.print(inches);
  Serial.println(isStable ? F(" in [LOCKED]") : F(" in"));

  delay(200);
}
