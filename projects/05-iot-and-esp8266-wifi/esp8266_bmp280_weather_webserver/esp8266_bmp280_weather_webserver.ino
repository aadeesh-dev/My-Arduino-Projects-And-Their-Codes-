/*
  ==============================================================================
  PROJECT: ESP8266 BMP280 Live Weather Web Server (Temp, Pressure & Altitude)
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  Connects your ESP8266 NodeMCU to Wi-Fi and starts an HTTP web server on Port 80.
  Whenever you open the ESP8266's IP address in a phone or laptop browser, it
  reads Temperature (C), Barometric Pressure (hPa), and estimated Altitude (m)
  from a BMP280 sensor over I2C and serves a styled live HTML dashboard.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  BMP280 Sensor Pin        -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  VCC                      -> 3V3  (IMPORTANT: BMP280 is a 3.3V sensor!)
  GND                      -> GND
  SCL (Clock)              -> D1 (GPIO 5 - ESP8266 hardware I2C SCL)
  SDA (Data)               -> D2 (GPIO 4 - ESP8266 hardware I2C SDA)
  CSB                      -> Leave disconnected (or tie to 3V3 for I2C mode)
  SDO                      -> GND for I2C address 0x76 (or 3V3 for 0x77)
  ------------------------------------------------------------------------------
  Before uploading: Replace YOUR_WIFI_SSID and YOUR_WIFI_PASSWORD below!

  REQUIRED LIBRARIES (Install from Arduino Library Manager + ESP8266 Board Core):
  - ESP8266WebServer & Wire (included with ESP8266 board package)
  - Adafruit BMP280 Library
  - Adafruit Unified Sensor
  ==============================================================================
*/

#include <ESP8266WebServer.h> // Creates an HTTP web server on the ESP8266
#include <Wire.h>             // Enables I2C communication with the BMP280 sensor
#include <Adafruit_Sensor.h>  // Unified sensor base library required by Adafruit drivers
#include <Adafruit_BMP280.h>  // Driver library for the Bosch BMP280 pressure/temp sensor

// Standard sea-level atmospheric pressure in hPa (used to estimate altitude)
#define SEALEVELPRESSURE_HPA (1013.25)

// Create the BMP280 sensor object in I2C mode
Adafruit_BMP280 bmp;

// Variables to hold sensor measurements
float temperature, pressure, altitude;

// Wi-Fi credentials (replace with your own network name and password)
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Create an HTTP web server listening on standard port 80
ESP8266WebServer server(80);

void setup() {
  // Start Serial Monitor at 115200 baud (standard speed for ESP8266)
  Serial.begin(115200);
  delay(100);

  // Initialize BMP280 at I2C address 0x76 (change to 0x77 if SDO is wired to 3V3)
  if (!bmp.begin(0x76)) {
    Serial.println(F("Could not find a valid BMP280 sensor! Check wiring and 0x76/0x77 address."));
  }

  Serial.print(F("Connecting to Wi-Fi: "));
  Serial.println(ssid);

  // Connect ESP8266 to your Wi-Fi router
  WiFi.begin(ssid, password);

  // Wait until Wi-Fi connection succeeds
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println();
  Serial.println(F("Wi-Fi connected!"));
  Serial.print(F("Open this IP in your browser -> http://"));
  Serial.println(WiFi.localIP());

  // Map URL routes to handler functions
  server.on("/", handle_OnConnect);    // Main webpage
  server.onNotFound(handle_NotFound);  // 404 page for unknown URLs

  // Start serving web requests
  server.begin();
  Serial.println(F("HTTP server started."));
}

void loop() {
  // Continuously listen for and respond to incoming browser requests
  server.handleClient();
}

// Called whenever someone visits http://<ESP8266_IP>/
void handle_OnConnect() {
  temperature = bmp.readTemperature();              // Read temperature in Celsius
  pressure = bmp.readPressure() / 100.0F;           // Convert Pascals to hectopascals (hPa)
  altitude = bmp.readAltitude(SEALEVELPRESSURE_HPA); // Estimate altitude in meters

  // Send HTTP 200 OK with the generated HTML dashboard
  server.send(200, "text/html", SendHTML(temperature, pressure, altitude));
}

// Called for any unrecognized URL path
void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

// Builds the responsive HTML + CSS + SVG weather dashboard page
String SendHTML(float temperature, float pressure, float altitude) {
  String ptr = "<!DOCTYPE html>";
  ptr += "<html>";
  ptr += "<head>";
  ptr += "<title>ESP8266 Weather Station</title>";
  ptr += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  ptr += "<link href='https://fonts.googleapis.com/css?family=Open+Sans:300,400,600' rel='stylesheet'>";
  ptr += "<style>";
  ptr += "html { font-family: 'Open Sans', sans-serif; display: block; margin: 0px auto; text-align: center; color: #444444;}";
  ptr += "body { margin: 0px; }";
  ptr += "h1 { margin: 50px auto 30px; }";
  ptr += ".side-by-side { display: table-cell; vertical-align: middle; position: relative; }";
  ptr += ".text { font-weight: 600; font-size: 19px; width: 200px; }";
  ptr += ".reading { font-weight: 300; font-size: 50px; padding-right: 25px; }";
  ptr += ".temperature .reading { color: #F29C1F; }";
  ptr += ".humidity .reading { color: #3B97D3; }";
  ptr += ".pressure .reading { color: #26B99A; }";
  ptr += ".altitude .reading { color: #955BA5; }";
  ptr += ".superscript { font-size: 17px; font-weight: 600; position: absolute; top: 10px; }";
  ptr += ".data { padding: 10px; }";
  ptr += ".container { display: table; margin: 0 auto; }";
  ptr += ".icon { width: 65px; }";
  ptr += "</style>";
  ptr += "</head>";
  ptr += "<body>";
  ptr += "<h1>BMP280 ESP8266 Weather Station</h1>";
  ptr += "<div class='container'>";

  // Temperature card
  ptr += "<div class='data temperature'>";
  ptr += "<div class='side-by-side icon'>";
  ptr += "<svg enable-background='new 0 0 19.438 54.003' height='54.003px' viewBox='0 0 19.438 54.003' width='19.438px' xmlns='http://www.w3.org/2000/svg'><g><path d='M11.976,8.82v-2h4.084V6.063C16.06,2.715,13.345,0,9.996,0H9.313C5.965,0,3.252,2.715,3.252,6.063v30.982C1.261,38.825,0,41.403,0,44.286c0,5.367,4.351,9.718,9.719,9.718c5.368,0,9.719-4.351,9.719-9.718c0-2.943-1.312-5.574-3.378-7.355V18.436h-3.914v-2h3.914v-2.808h-4.084v-2h4.084V8.82H11.976z M15.302,44.833c0,3.083-2.5,5.583-5.583,5.583s-5.583-2.5-5.583-5.583c0-2.279,1.368-4.236,3.326-5.104V24.257C7.462,23.01,8.472,22,9.719,22s2.257,1.01,2.257,2.257V39.73C13.934,40.597,15.302,42.554,15.302,44.833z' fill='#F29C21'/></g></svg>";
  ptr += "</div>";
  ptr += "<div class='side-by-side text'>Temperature</div>";
  ptr += "<div class='side-by-side reading'>" + String((int)temperature) + "<span class='superscript'>&deg;C</span></div>";
  ptr += "</div>";

  // Pressure card
  ptr += "<div class='data pressure'>";
  ptr += "<div class='side-by-side icon'>";
  ptr += "<svg enable-background='new 0 0 29.235 40.64' height='40.64px' viewBox='0 0 29.235 40.64' width='29.235px' xmlns='http://www.w3.org/2000/svg'><path d='M14.618,0C14.618,0,0,17.95,0,26.022C0,34.096,6.544,40.64,14.618,40.64s14.617-6.544,14.617-14.617C29.235,17.95,14.618,0,14.618,0z M13.667,37.135c-5.604,0-10.162-4.56-10.162-10.162c0-0.787,0.638-1.426,1.426-1.426c0.787,0,1.425,0.639,1.425,1.426c0,4.031,3.28,7.312,7.311,7.312c0.787,0,1.425,0.638,1.425,1.425C15.093,36.497,14.455,37.135,13.667,37.135z' fill='#3C97D3'/></svg>";
  ptr += "</div>";
  ptr += "<div class='side-by-side text'>Pressure</div>";
  ptr += "<div class='side-by-side reading'>" + String((int)pressure) + "<span class='superscript'>hPa</span></div>";
  ptr += "</div>";

  // Altitude card
  ptr += "<div class='data altitude'>";
  ptr += "<div class='side-by-side icon'>";
  ptr += "<svg enable-background='new 0 0 58.422 40.639' height='40.639px' viewBox='0 0 58.422 40.639' width='58.422px' xmlns='http://www.w3.org/2000/svg'><g><path d='M58.203,37.754l0.007-0.004L42.09,9.935l-0.001,0.001c-0.356-0.543-0.969-0.902-1.667-0.902c-0.655,0-1.231,0.32-1.595,0.808l-0.011-0.007l-0.039,0.067c-0.021,0.03-0.035,0.063-0.054,0.094L22.78,37.692l0.008,0.004c-0.149,0.28-0.242,0.594-0.242,0.934c0,1.102,0.894,1.995,1.994,1.995v0.015h31.888c1.101,0,1.994-0.893,1.994-1.994C58.422,38.323,58.339,38.024,58.203,37.754z' fill='#955BA5'/><path d='M19.704,38.674l-0.013-0.004l13.544-23.522L25.13,1.156l-0.002,0.001C24.671,0.459,23.885,0,22.985,0c-0.84,0-1.582,0.41-2.051,1.038l-0.016-0.01L20.87,1.114c-0.025,0.039-0.046,0.082-0.068,0.124L0.299,36.851l0.013,0.004C0.117,37.215,0,37.62,0,38.059c0,1.412,1.147,2.565,2.565,2.565v0.015h16.989c-0.091-0.256-0.149-0.526-0.149-0.813C19.405,39.407,19.518,39.019,19.704,38.674z' fill='#955BA5'/></g></svg>";
  ptr += "</div>";
  ptr += "<div class='side-by-side text'>Altitude</div>";
  ptr += "<div class='side-by-side reading'>" + String((int)altitude) + "<span class='superscript'>m</span></div>";
  ptr += "</div>";

  ptr += "</div>";
  ptr += "</body>";
  ptr += "</html>";
  return ptr;
}
