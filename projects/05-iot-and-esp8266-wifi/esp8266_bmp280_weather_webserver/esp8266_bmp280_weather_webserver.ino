/*
  ==============================================================================
  PROJECT: ESP8266 BMP280 Live Weather Station (JSON REST API + Live Fetch UI)
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate-Advanced IoT Telemetry
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Live JSON REST Endpoint (`GET /api/telemetry`): Returns Temperature (C),
    Pressure (hPa), Altitude (m), Barometric Trend (Rising/Steady/Falling),
    Wi-Fi RSSI (dBm), Uptime (s), and Sensor Health.
  - Zero-Flicker Live Dashboard: Browser updates values every 2 seconds via
    `fetch('/api/telemetry')` without reloading the entire HTML page!
  - mDNS Discovery (`http://bmp280station.local`) + Wi-Fi Reconnect Watchdog.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  BMP280 Sensor Pin        -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  VCC                      -> 3V3  (IMPORTANT: BMP280 is a 3.3V sensor!)
  GND                      -> GND
  SCL (Clock)              -> D1 (GPIO 5)
  SDA (Data)               -> D2 (GPIO 4)
  SDO                      -> GND for address 0x76 (3V3 for 0x77)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager + ESP8266 Core):
  - ESP8266WebServer, ESP8266mDNS, Wire (included with ESP8266 board core)
  - Adafruit BMP280 Library + Adafruit Unified Sensor
  ==============================================================================
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>

#define SEALEVELPRESSURE_HPA (1013.25F)

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

Adafruit_BMP280 bmp;
ESP8266WebServer server(80);

bool sensorReady = false;
float emaTemp = 0.0f;
float emaPressure = 1013.25f;
float baselinePressure = 1013.25f;
unsigned long lastSampleAt = 0;
unsigned long lastWifiCheckAt = 0;

void sampleSensor() {
  if (!sensorReady) {
    sensorReady = bmp.begin(0x76) || bmp.begin(0x77);
    if (!sensorReady) return;
    emaTemp = bmp.readTemperature();
    emaPressure = bmp.readPressure() / 100.0F;
    baselinePressure = emaPressure;
    return;
  }

  float t = bmp.readTemperature();
  float p = bmp.readPressure() / 100.0F;
  if (!isnan(t) && !isnan(p) && p > 300.0f && p < 1200.0f) {
    emaTemp = (0.30f * t) + (0.70f * emaTemp);
    emaPressure = (0.25f * p) + (0.75f * emaPressure);
    // Slowly track long-term baseline for barometric weather trend
    baselinePressure = (0.01f * emaPressure) + (0.99f * baselinePressure);
  }
}

const char* getPressureTrend() {
  float delta = emaPressure - baselinePressure;
  if (delta > 0.4f) return "Rising (Fair Weather)";
  if (delta < -0.4f) return "Falling (Rain Likely)";
  return "Steady";
}

void handleTelemetryJson() {
  sampleSensor();
  float altitude = sensorReady ? bmp.readAltitude(SEALEVELPRESSURE_HPA) : 0.0f;
  String json = "{";
  json += "\"online\":" + String(sensorReady ? "true" : "false") + ",";
  json += "\"temperature_c\":" + String(emaTemp, 2) + ",";
  json += "\"pressure_hpa\":" + String(emaPressure, 2) + ",";
  json += "\"altitude_m\":" + String(altitude, 1) + ",";
  json += "\"trend\":\"" + String(getPressureTrend()) + "\",";
  json += "\"rssi_dbm\":" + String(WiFi.RSSI()) + ",";
  json += "\"uptime_s\":" + String(millis() / 1000UL);
  json += "}";
  server.send(200, "application/json", json);
}

void handleRoot() {
  static const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>ESP8266 BMP280 Telemetry</title>
  <style>
    body{font-family:system-ui,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:24px;text-align:center}
    h1{font-weight:600;margin-bottom:6px}
    .sub{color:#94a3b8;font-size:.9rem;margin-bottom:24px}
    .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:16px;max-width:760px;margin:0 auto}
    .card{background:#1e293b;border:1px solid #334155;border-radius:16px;padding:20px}
    .label{color:#94a3b8;font-size:.85rem;text-transform:uppercase;letter-spacing:.05em}
    .val{font-size:2.2rem;font-weight:700;margin:8px 0}
    .temp{color:#fb923c}.pres{color:#38bdf8}.alt{color:#c084fc}.trd{color:#34d399;font-size:1.1rem}
  </style>
</head>
<body>
  <h1>BMP280 Weather Telemetry</h1>
  <div class="sub" id="meta">Connecting...</div>
  <div class="grid">
    <div class="card"><div class="label">Temperature</div><div class="val temp" id="t">--</div></div>
    <div class="card"><div class="label">Pressure</div><div class="val pres" id="p">--</div></div>
    <div class="card"><div class="label">Altitude</div><div class="val alt" id="a">--</div></div>
    <div class="card"><div class="label">Barometer Trend</div><div class="val trd" id="tr">--</div></div>
  </div>
  <script>
    async function refresh(){
      try{
        const r = await fetch('/api/telemetry');
        const d = await r.json();
        document.getElementById('t').textContent = d.online ? d.temperature_c.toFixed(1)+' °C' : 'ERR';
        document.getElementById('p').textContent = d.online ? d.pressure_hpa.toFixed(1)+' hPa' : 'ERR';
        document.getElementById('a').textContent = d.online ? d.altitude_m.toFixed(1)+' m' : 'ERR';
        document.getElementById('tr').textContent = d.trend;
        document.getElementById('meta').textContent = `RSSI: ${d.rssi_dbm} dBm · Uptime: ${d.uptime_s}s`;
      }catch(e){ document.getElementById('meta').textContent = 'Reconnecting...'; }
    }
    refresh(); setInterval(refresh, 2000);
  </script>
</body>
</html>
)rawliteral";
  server.send_P(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  sampleSensor();

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  Serial.print(F("Connecting to Wi-Fi"));
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.printf("\n[WIFI] Connected! IP: %s\n", WiFi.localIP().toString().c_str());

  if (MDNS.begin("bmp280station")) {
    Serial.println(F("[mDNS] http://bmp280station.local"));
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/telemetry", HTTP_GET, handleTelemetryJson);
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleAt >= 2000UL) {
    lastSampleAt = now;
    sampleSensor();
  }
  if (now - lastWifiCheckAt >= 10000UL) {
    lastWifiCheckAt = now;
    if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  }
  MDNS.update();
  server.handleClient();
}
