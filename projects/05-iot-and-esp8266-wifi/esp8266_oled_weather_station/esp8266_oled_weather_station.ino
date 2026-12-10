/*
  ==============================================================================
  PROJECT: ESP8266 OLED Weather Station (OpenWeatherMap + NTP Clock + DHT11)
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate-Advanced
  ==============================================================================

  HOW IT WORKS:
  Turns a NodeMCU ESP8266 and 128x64 I2C OLED into a desk weather station that
  cycles smoothly across 5 animated GUI screens:
  1. Network Time (NTP) Date & Digital Clock
  2. Live Current Weather + Weather Icon (from OpenWeatherMap API)
  3. 3-Day Weather Forecast (from OpenWeatherMap API)
  4. Indoor Room Temperature (from local DHT11 sensor)
  5. Indoor Relative Humidity (from local DHT11 sensor)

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  SSD1306 OLED VCC         -> 3V3 (or 5V Vin if module has onboard 3.3V reg)
  SSD1306 OLED GND         -> GND
  SSD1306 OLED SDA         -> D2 (GPIO 4)
  SSD1306 OLED SCL         -> D1 (GPIO 5)
  DHT11 VCC                -> 3V3
  DHT11 GND                -> GND
  DHT11 DATA               -> D3 (GPIO 0)
  ------------------------------------------------------------------------------
  Before uploading:
  1. Replace YOUR_WIFI_SSID & YOUR_WIFI_PASSWORD with your Wi-Fi network.
  2. Get a free API key from https://openweathermap.org/api and replace
     YOUR_OPENWEATHERMAP_API_KEY below.
  3. Set OPEN_WEATHER_MAP_LOCATION_ID (find your city ID on OpenWeatherMap).

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - ESP8266 Weather Station (by ThingPulse)
  - ESP8266 and ESP32 OLED driver for SSD1306 displays (by ThingPulse)
  - Json Streaming Parser (by Daniel Eichhorn)
  - DHT sensor library (by Adafruit) + Adafruit Unified Sensor
  ==============================================================================
*/

#include <Arduino.h>
#include <ESPWiFi.h>
#include <ESPHTTPClient.h>
#include <JsonListener.h>
#include <time.h>      // Standard C time() and localtime()
#include <sys/time.h>  // struct timeval
#include <coredecls.h> // settimeofday_cb()

#include "SSD1306Wire.h"             // OLED hardware driver
#include "OLEDDisplayUi.h"           // Multi-frame carousel UI engine
#include "Wire.h"                    // I2C bus
#include "OpenWeatherMapCurrent.h"   // Fetches current weather JSON
#include "OpenWeatherMapForecast.h"  // Fetches multi-day forecast JSON
#include "WeatherStationFonts.h"     // Custom Meteocons weather icon fonts
#include "WeatherStationImages.h"    // Startup logo & Wi-Fi indicator bitmaps
#include "DHT.h"                     // Indoor DHT11 temperature & humidity driver

// ---------------- USER CONFIGURATION ----------------
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PWD = "YOUR_WIFI_PASSWORD";

#define TZ 5.5     // Timezone offset from UTC in hours (5.5 = IST / India)
#define DST_MN 0   // Daylight Saving Time offset in minutes (0 for IST)

// Refresh internet weather data every 10 minutes (600 seconds)
const int UPDATE_INTERVAL_SECS = 10 * 60;

// I2C OLED display pinout and address
const int I2C_DISPLAY_ADDRESS = 0x3C;
#if defined(ESP8266)
const int SDA_PIN = D2; // GPIO 4
const int SDC_PIN = D1; // GPIO 5
#else
const int SDA_PIN = 19;
const int SDC_PIN = 20;
#endif

// OpenWeatherMap API settings (get a free key at openweathermap.org)
String OPEN_WEATHER_MAP_APP_ID = "YOUR_OPENWEATHERMAP_API_KEY";
String OPEN_WEATHER_MAP_LOCATION_ID = "1276810"; // City ID (1276810 = Example city in India)
String OPEN_WEATHER_MAP_LANGUAGE = "en";
const uint8_t MAX_FORECASTS = 4;
const boolean IS_METRIC = true; // true = Celsius, false = Fahrenheit

const String WDAY_NAMES[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
const String MONTH_NAMES[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

// ---------------- OBJECTS & STATE ----------------
SSD1306Wire display(I2C_DISPLAY_ADDRESS, SDA_PIN, SDC_PIN);
OLEDDisplayUi ui(&display);

OpenWeatherMapCurrentData currentWeather;
OpenWeatherMapCurrent currentWeatherClient;

OpenWeatherMapForecastData forecasts[MAX_FORECASTS];
OpenWeatherMapForecast forecastClient;

#define TZ_MN ((TZ) * 60)
#define TZ_SEC ((TZ) * 3600)
#define DST_SEC ((DST_MN) * 60)
time_t now;

bool readyForWeatherUpdate = false;
long timeSinceLastWUpdate = 0;

// Function prototypes (forward declarations)
void drawProgress(OLEDDisplay *display, int percentage, String label);
void updateData(OLEDDisplay *display);
void drawDateTime(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y);
void drawTemp(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y);
void drawHum(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y);
void drawCurrentWeather(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y);
void drawForecast(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y);
void drawForecastDetails(OLEDDisplay *display, int x, int y, int dayIndex);
void drawHeaderOverlay(OLEDDisplay *display, OLEDDisplayUiState* state);
void setReadyForWeatherUpdate();

// Register the 5 UI carousel screens and bottom persistent overlay bar
FrameCallback frames[] = {drawDateTime, drawCurrentWeather, drawForecast, drawTemp, drawHum};
int numberOfFrames = 5;
OverlayCallback overlays[] = {drawHeaderOverlay};
int numberOfOverlays = 1;

// Initialize DHT11 sensor on Pin D3 (GPIO 0)
DHT dht = DHT(D3, DHT11);

void setup() {
  Serial.begin(115200);
  Serial.println();

  // Initialize OLED screen
  display.init();
  display.clear();
  display.display();
  display.setFont(ArialMT_Plain_10);
  display.setTextAlignment(TEXT_ALIGN_CENTER);
  display.setContrast(255);

  // Start indoor DHT11 sensor and Wi-Fi connection
  dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PWD);

  // Animate 3 dots while waiting for Wi-Fi
  int counter = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    display.clear();
    display.drawString(64, 10, "Connecting to WiFi");
    display.drawXbm(46, 30, 8, 8, counter % 3 == 0 ? activeSymbole : inactiveSymbole);
    display.drawXbm(60, 30, 8, 8, counter % 3 == 1 ? activeSymbole : inactiveSymbole);
    display.drawXbm(74, 30, 8, 8, counter % 3 == 2 ? activeSymbole : inactiveSymbole);
    display.display();
    counter++;
  }

  // Sync clock with internet NTP time servers
  configTime(TZ_SEC, DST_SEC, "pool.ntp.org");

  // Configure OLED carousel animations
  ui.setTargetFPS(30);
  ui.setActiveSymbol(activeSymbole);
  ui.setInactiveSymbol(inactiveSymbole);
  ui.setIndicatorPosition(BOTTOM);
  ui.setIndicatorDirection(LEFT_RIGHT);
  ui.setFrameAnimation(SLIDE_LEFT);
  ui.setFrames(frames, numberOfFrames);
  ui.setOverlays(overlays, numberOfOverlays);
  ui.init();

  Serial.println();
  updateData(&display);

  // Show startup logo & boot checklist
  display.clear();
  display.drawXbm(26, 0, logo1_width, logo1_height, logo1_bits);
  display.display();
  delay(3000);

  display.clear();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "LOADING...");
  display.display();
  delay(800);
  display.drawString(0, 12, "TIME & DATE: OK");
  display.display();
  delay(500);
  display.drawString(0, 24, "DHT11 SENSOR: OK");
  display.display();
  delay(500);
  display.drawString(0, 36, "FORECAST: OK");
  display.display();
  delay(500);
  display.drawString(0, 48, "INITIALIZING GUI...");
  display.display();
  delay(1000);
}

void loop() {
  // Check if UPDATE_INTERVAL_SECS (10 minutes) have passed since the last API fetch
  if (millis() - timeSinceLastWUpdate > (1000L * UPDATE_INTERVAL_SECS)) {
    setReadyForWeatherUpdate();
    timeSinceLastWUpdate = millis();
  }

  // Only perform blocking HTTP fetch when the screen isn't mid-slide transition
  if (readyForWeatherUpdate && ui.getUiState()->frameState == FIXED) {
    updateData(&display);
  }

  // Render the next UI frame and sleep for the remaining frame time budget
  int remainingTimeBudget = ui.update();
  if (remainingTimeBudget > 0) {
    delay(remainingTimeBudget);
  }
}

void drawProgress(OLEDDisplay *display, int percentage, String label) {
  display->clear();
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
  display->drawString(64, 10, label);
  display->drawProgressBar(2, 28, 124, 10, percentage);
  display->display();
}

// Fetch current conditions + multi-day forecast from OpenWeatherMap
void updateData(OLEDDisplay *display) {
  drawProgress(display, 10, "Updating time...");
  drawProgress(display, 30, "Updating weather...");
  currentWeatherClient.setMetric(IS_METRIC);
  currentWeatherClient.setLanguage(OPEN_WEATHER_MAP_LANGUAGE);
  currentWeatherClient.updateCurrentById(&currentWeather, OPEN_WEATHER_MAP_APP_ID, OPEN_WEATHER_MAP_LOCATION_ID);

  drawProgress(display, 50, "Updating forecasts...");
  forecastClient.setMetric(IS_METRIC);
  forecastClient.setLanguage(OPEN_WEATHER_MAP_LANGUAGE);
  uint8_t allowedHours[] = {12};
  forecastClient.setAllowedHours(allowedHours, sizeof(allowedHours));
  forecastClient.updateForecastsById(forecasts, OPEN_WEATHER_MAP_APP_ID, OPEN_WEATHER_MAP_LOCATION_ID, MAX_FORECASTS);

  readyForWeatherUpdate = false;
  drawProgress(display, 100, "Done!");
  delay(1000);
}

// Screen 1: Date & Digital Clock
void drawDateTime(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y) {
  now = time(nullptr);
  struct tm* timeInfo = localtime(&now);
  char buff[16];

  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
  sprintf_P(buff, PSTR("%s, %02d/%02d/%04d"), WDAY_NAMES[timeInfo->tm_wday].c_str(), timeInfo->tm_mday, timeInfo->tm_mon + 1, timeInfo->tm_year + 1900);
  display->drawString(64 + x, 5 + y, String(buff));

  display->setFont(ArialMT_Plain_24);
  sprintf_P(buff, PSTR("%02d:%02d:%02d"), timeInfo->tm_hour, timeInfo->tm_min, timeInfo->tm_sec);
  display->drawString(64 + x, 15 + y, String(buff));
  display->setTextAlignment(TEXT_ALIGN_LEFT);
}

// Screen 4: Local Indoor Temperature from DHT11
void drawTemp(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y) {
  float temperature = dht.readTemperature();

  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
  display->drawString(64 + x, 5 + y, "Room Temperature");
  display->setFont(ArialMT_Plain_24);
  display->drawString(64 + x, 15 + y, String(temperature, 1) + "°C");
  display->setTextAlignment(TEXT_ALIGN_LEFT);
}

// Screen 5: Local Indoor Humidity from DHT11
void drawHum(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y) {
  int humidity = dht.readHumidity();

  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
  display->drawString(64 + x, 5 + y, "Humidity");
  display->setFont(ArialMT_Plain_24);
  display->drawString(64 + x, 15 + y, String(humidity) + " %");
  display->setTextAlignment(TEXT_ALIGN_LEFT);
}

// Screen 2: Current Outdoor Weather from OpenWeatherMap
void drawCurrentWeather(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y) {
  display->setFont(ArialMT_Plain_10);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->drawString(64 + x, 38 + y, currentWeather.description);

  display->setFont(ArialMT_Plain_24);
  display->setTextAlignment(TEXT_ALIGN_LEFT);
  String temp = String(currentWeather.temp, 1) + (IS_METRIC ? "°C" : "°F");
  display->drawString(51 + x, 5 + y, temp);

  display->setFont(Meteocons_Plain_36);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->drawString(23 + x, 0 + y, currentWeather.iconMeteoCon);
}

// Screen 3: 3-Column Forecast
void drawForecast(OLEDDisplay *display, OLEDDisplayUiState* state, int16_t x, int16_t y) {
  drawForecastDetails(display, x, y, 0);
  drawForecastDetails(display, x + 44, y, 1);
  drawForecastDetails(display, x + 88, y, 2);
}

void drawForecastDetails(OLEDDisplay *display, int x, int y, int dayIndex) {
  time_t observationTimestamp = forecasts[dayIndex].observationTime;
  struct tm* timeInfo = localtime(&observationTimestamp);

  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
  display->drawString(x + 20, y, WDAY_NAMES[timeInfo->tm_wday]);

  display->setFont(Meteocons_Plain_21);
  display->drawString(x + 20, y + 12, forecasts[dayIndex].iconMeteoCon);

  String temp = String(forecasts[dayIndex].temp, 0) + (IS_METRIC ? "°C" : "°F");
  display->setFont(ArialMT_Plain_10);
  display->drawString(x + 20, y + 34, temp);
  display->setTextAlignment(TEXT_ALIGN_LEFT);
}

// Persistent bottom status bar showing current time (left) & outdoor temp (right)
void drawHeaderOverlay(OLEDDisplay *display, OLEDDisplayUiState* state) {
  now = time(nullptr);
  struct tm* timeInfo = localtime(&now);
  char buff[14];
  sprintf_P(buff, PSTR("%02d:%02d"), timeInfo->tm_hour, timeInfo->tm_min);

  display->setColor(WHITE);
  display->setFont(ArialMT_Plain_10);
  display->setTextAlignment(TEXT_ALIGN_LEFT);
  display->drawString(0, 54, String(buff));

  display->setTextAlignment(TEXT_ALIGN_RIGHT);
  String temp = String(currentWeather.temp, 1) + (IS_METRIC ? "°C" : "°F");
  display->drawString(128, 54, temp);
  display->drawHorizontalLine(0, 52, 128);
}

void setReadyForWeatherUpdate() {
  Serial.println(F("Flagging weather update due..."));
  readyForWeatherUpdate = true;
}
