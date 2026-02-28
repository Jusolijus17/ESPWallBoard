#pragma once

#include <ESP323248S035.hpp>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

// Include SquareLine Studio UI
#include "../ui/ui.h"

// Configuration WiFi et NTP
const char* WIFI_SSID = "Wi-Fi du 17240";          
const char* WIFI_PASSWORD = "Jusolijus17";  
const char* NTP_SERVER = "pool.ntp.org";
const long  GMT_OFFSET_SEC = -18000;      // EST (UTC-5)
const int   DAYLIGHT_OFFSET_SEC = 3600;   // Heure d'été (1h)

// Configuration Météo (Open-Meteo API - gratuit, sans clé)
const float LATITUDE = 45.671018;   // Montréal - À MODIFIER selon votre localisation
const float LONGITUDE = -73.944160; // Montréal - À MODIFIER selon votre localisation
const unsigned long WEATHER_UPDATE_INTERVAL = 600000; // 10 minutes en millisecondes

// Function to fetch weather data
bool fetchWeather(float &temperature) {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }
  
  HTTPClient http;
  String url = "http://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUDE, 4) + 
               "&longitude=" + String(LONGITUDE, 4) + 
               "&current_weather=true&temperature_unit=celsius";
  
  Serial.print("Fetching weather from: ");
  Serial.println(url);
  
  http.begin(url);
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("Weather data received");
    
    // Parse JSON
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error) {
      temperature = doc["current_weather"]["temperature"];
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println("°C");
      http.end();
      return true;
    } else {
      Serial.print("JSON parse error: ");
      Serial.println(error.c_str());
    }
  } else {
    Serial.print("HTTP error: ");
    Serial.println(httpCode);
  }
  
  http.end();
  return false;
}

// The ESP32-3248S035 library defines View as a pure virtual class, which acts
// as an interface between the library and application GUI code.
//
// We must define a concrete implementation of View to act as the root window
// of the target device's GUI. The content of View is application-defined.
//
// NOTE: Do NOT make any lvgl API calls from the View constructor. These must be
//       performed in the View::init() method.
class Main: public bsp::View {
private:
  float outdoor_temperature = 0.0;
  unsigned long last_weather_update = 0;
  
public:
  Main() = default;
  ~Main() = default;

  bool init(lv_obj_t *root) override {
    // Initialize Serial for debugging
    Serial.begin(115200);
    Serial.println("\n\n=== ESP32-3248S035 Starting ===");
    
    // Initialize SquareLine Studio UI
    ui_init();
    
    // Connect to WiFi
    Serial.print("Connecting to WiFi: ");
    Serial.println(WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    // Show "Connecting..." on display
    lv_label_set_text(ui_TimeLabel, "--:--");
    
    int wifi_retry = 0;
    while (WiFi.status() != WL_CONNECTED && wifi_retry < 40) {
      delay(500);
      Serial.print(".");
      wifi_retry++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\nWiFi connected!");
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
      
      // Configure NTP time
      Serial.println("Configuring NTP...");
      configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
      
      // Wait for time to be set
      struct tm timeinfo;
      int ntp_retry = 0;
      while (!getLocalTime(&timeinfo) && ntp_retry < 10) {
        Serial.print(".");
        delay(1000);
        ntp_retry++;
      }
      
      if (ntp_retry < 10) {
        Serial.println("\nTime synchronized!");
        Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
      } else {
        Serial.println("\nFailed to get time from NTP");
      }
      
      // Fetch initial weather data
      Serial.println("Fetching initial weather...");
      if (fetchWeather(outdoor_temperature)) {
        char temp_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.0f°", outdoor_temperature);
        lv_label_set_text(ui_OutsideTempValueLabel, temp_str);
        last_weather_update = millis();
      } else {
        lv_label_set_text(ui_OutsideTempValueLabel, "--°");
      }
    } else {
      Serial.println("\nWiFi connection failed!");
      lv_label_set_text(ui_TimeLabel, "WiFi Error");
    }
    
    return true;
  }

  void update(msecu32_t const now) override {
    // Update time display every second
    static uint32_t last_update = 0;
    if (now.count() - last_update >= 1000) {
      last_update = now.count();
      
      // Get current time
      struct tm timeinfo;
      if (getLocalTime(&timeinfo)) {
        char time_str[16];
        // Format: HH:MM (24h format)
        strftime(time_str, sizeof(time_str), "%H:%M", &timeinfo);
        lv_label_set_text(ui_TimeLabel, time_str);
      }
    }
    
    // Update weather every 10 minutes
    if (millis() - last_weather_update >= WEATHER_UPDATE_INTERVAL) {
      Serial.println("Updating weather...");
      if (fetchWeather(outdoor_temperature)) {
        char temp_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.0f°", outdoor_temperature);
        lv_label_set_text(ui_OutsideTempValueLabel, temp_str);
      }
      last_weather_update = millis();
    }
  }

  std::string title() override {
    return "SquareLine UI";
  }
};

Main root;
//bsp::ESP323248S035C target(root); // C++17 can deduce template parameter.
bsp::ESP323248S035C<Main> target(root); // Pre-C++17 requires explicit type.
