#ifndef WIFI_INFO_H_
#define WIFI_INFO_H_

// Include the correct Wi-Fi library depending on whether ESP8266 or ESP32 is selected
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#elif defined(ESP32)
#include <WiFi.h>
#endif

// Replace these placeholders with your own Wi-Fi network credentials before uploading
const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

// Connects the board in Station (client) mode and prints its local IP address
void wifi_connect() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");
  while (!WiFi.isConnected()) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();
  Serial.printf("WiFi connected! IP: %s\n", WiFi.localIP().toString().c_str());
}

#endif
