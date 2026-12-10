/*
  ==============================================================================
  PROJECT: Ultrasonic Height & Distance Meter on 16x2 I2C LCD
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An HC-SR04 ultrasonic sensor measures distance in centimeters, converts it
  into total inches, and splits it into feet + remaining inches (e.g., 5ft 7in)
  to display on a 16x2 I2C LCD screen. An optional servo on Pin 11 initializes
  centered at 90 degrees for mounting or pointing the sensor.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  16x2 I2C LCD VCC         -> 5V
  16x2 I2C LCD GND         -> GND
  16x2 I2C LCD SDA         -> Analog Pin A4 (I2C Data)
  16x2 I2C LCD SCL         -> Analog Pin A5 (I2C Clock)
  Servo Signal (Orange)    -> Digital Pin 11 (Optional)
  Servo VCC (Red)          -> 5V (Optional)
  Servo GND (Brown)        -> GND (Optional)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  - Servo (built into the Arduino IDE)
  ==============================================================================
*/

#include <LCD_I2C.h> // Controls the 16x2 I2C LCD
#include <Servo.h>   // Controls the optional pan/mount servo

// Create an LCD object at I2C address 0x27 with 16 columns and 2 rows
LCD_I2C lcd(0x27, 16, 2);

// Create a Servo object
Servo myServo;

// Pin assignments
const int trigPin = 9;   // Ultrasonic Trigger pin
const int echoPin = 10;  // Ultrasonic Echo pin
const int servoPin = 11; // Optional Servo signal pin

// Variables for storing measurements
long duration;
float distance_cm;
int total_inches;
int feet;
int inches;

void setup() {
  // Start Serial Monitor at 9600 baud for debugging on a computer
  Serial.begin(9600);

  // Initialize the LCD and turn on its backlight
  lcd.begin();
  lcd.backlight();

  // Display a welcome screen for 2 seconds
  lcd.setCursor(0, 0);
  lcd.print(F("Height Meter"));
  lcd.setCursor(0, 1);
  lcd.print(F("Initializing..."));
  delay(2000);
  lcd.clear();

  // Configure ultrasonic pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Attach and center the optional servo at 90 degrees
  myServo.attach(servoPin);
  myServo.write(90);
}

void loop() {
  // 1. Make sure TRIG is LOW before sending a pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // 2. Send a 10-microsecond HIGH pulse to emit ultrasonic sound waves
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 3. Measure how many microseconds it takes for the echo to return
  duration = pulseIn(echoPin, HIGH);

  // 4. Calculate distance in centimeters (speed of sound = 0.034 cm/us; divide by 2 for one-way)
  distance_cm = duration * 0.034 / 2.0;

  // 5. Convert centimeters to the nearest whole inch (1 inch = 2.54 cm)
  total_inches = round(distance_cm / 2.54);

  // 6. Split total inches into feet (division) and leftover inches (modulo %)
  feet = total_inches / 12;
  inches = total_inches % 12;

  // 7. Display centimeters on the top LCD row (2 decimal places)
  lcd.setCursor(0, 0);
  lcd.print(F("Dist: "));
  lcd.print(distance_cm, 2);
  lcd.print(F(" cm   ")); // Extra spaces clear old digits

  // 8. Display feet and inches on the bottom LCD row
  lcd.setCursor(0, 1);
  lcd.print(F("Hgt:  "));
  lcd.print(feet);
  lcd.print(F("ft "));
  lcd.print(inches);
  lcd.print(F("in      "));

  // 9. Print the same values to the Serial Monitor
  Serial.print(F("Distance: "));
  Serial.print(distance_cm, 2);
  Serial.print(F(" cm | Height: "));
  Serial.print(feet);
  Serial.print(F(" ft "));
  Serial.print(inches);
  Serial.println(F(" in"));

  // Wait 500ms so the display stays steady and readable
  delay(500);
}
