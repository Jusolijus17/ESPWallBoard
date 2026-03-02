#pragma once

#include <ESP323248S035.hpp>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <ArduinoOTA.h>
#include <time.h>
#include "telnet_logger.hpp"

// Include SquareLine Studio UI
#include "../ui/ui.h"

// Web logs
TelnetLogger Logger;
#define Serial Logger

// Configuration WiFi et NTP
const char* WIFI_SSID = "Wi-Fi du 17240";          
const char* WIFI_PASSWORD = "Jusolijus17";
const char* OTA_HOSTNAME = "ESP32-WallBoard";
const char* OTA_PASSWORD = "wallboard2026";  // Mot de passe pour mises à jour OTA  
const char* NTP_SERVER = "pool.ntp.org";
const long  GMT_OFFSET_SEC = -18000;      // EST (UTC-5)
const int   DAYLIGHT_OFFSET_SEC = 3600;   // Heure d'été (1h)

// Configuration Capteur HTTP
const char* SENSOR_HOST = "192.168.2.186";
const int SENSOR_PORT = 5000;
const unsigned long SENSOR_UPDATE_INTERVAL = 30000; // 30 secondes

// Configuration MQTT
const char* MQTT_HOST = "192.168.2.186";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC_OUTDOOR_TEMP = "home/exterieur/temperature";

// Configuration Serveur de Scènes
const char* SCENE_SERVER_HOST = "192.168.2.186";  // Changer selon votre serveur
const int SCENE_SERVER_PORT = 51828;

// Configuration Météo (Open-Meteo API - pour les icônes uniquement)
const float LATITUDE = 45.671018;
const float LONGITUDE = -73.944160;
const unsigned long WEATHER_UPDATE_INTERVAL = 600000; // 10 minutes

// Variables globales pour MQTT
WiFiClient espClient;
PubSubClient mqttClient(espClient);
float mqtt_outdoor_temperature = 0.0;
bool mqtt_outdoor_temp_received = false;

// Callback MQTT - appelé quand un message est reçu
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("MQTT message received on topic: ");
  Serial.println(topic);
  
  if (strcmp(topic, MQTT_TOPIC_OUTDOOR_TEMP) == 0) {
    // Convertir le payload en string
    char temp_str[16];
    if (length < sizeof(temp_str)) {
      memcpy(temp_str, payload, length);
      temp_str[length] = '\0';
      
      mqtt_outdoor_temperature = atof(temp_str);
      mqtt_outdoor_temp_received = true;
      
      Serial.print("Outdoor temperature from MQTT: ");
      Serial.print(mqtt_outdoor_temperature);
      Serial.println("°C");
    }
  }
}

// Fonction pour récupérer les données du capteur HTTP
bool fetchSensorData(float &temperature, float &humidity) {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }
  
  HTTPClient http;
  String url = "http://" + String(SENSOR_HOST) + ":" + String(SENSOR_PORT) + "/sensor";
  
  Serial.print("Fetching sensor data from: ");
  Serial.println(url);
  
  http.begin(url);
  http.setTimeout(5000);
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("Sensor data received");
    
    // Parse JSON: {"humidity":32.2,"pressure":1003.6,"temperature":23.5}
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error) {
      temperature = doc["temperature"];
      humidity = doc["humidity"];
      
      Serial.print("Indoor Temperature: ");
      Serial.print(temperature);
      Serial.println("°C");
      Serial.print("Indoor Humidity: ");
      Serial.print(humidity);
      Serial.println("%");
      
      http.end();
      return true;
    } else {
      Serial.print("Sensor JSON parse error: ");
      Serial.println(error.c_str());
    }
  } else {
    Serial.print("Sensor HTTP error: ");
    Serial.println(httpCode);
  }
  
  http.end();
  return false;
}

// Function to get weather icon based on WMO weather code
const lv_image_dsc_t* getWeatherIcon(int weatherCode, bool isDay) {
  if (weatherCode == 0) {
    return isDay ? &ui_img_sunny_png : &ui_img_starnight_png;
  }
  else if (weatherCode >= 1 && weatherCode <= 3) {
    if (weatherCode == 1) {
      return isDay ? &ui_img_partlysunny_png : &ui_img_starnight_png;
    }
    return &ui_img_cloudy_png;
  }
  else if (weatherCode == 45 || weatherCode == 48) {
    return &ui_img_cloudy_png;
  }
  else if ((weatherCode >= 51 && weatherCode <= 55) ||
           (weatherCode >= 61 && weatherCode <= 65) ||
           (weatherCode >= 80 && weatherCode <= 82)) {
    return &ui_img_rainy_png;
  }
  else if ((weatherCode >= 71 && weatherCode <= 77) ||
           (weatherCode == 85 || weatherCode == 86)) {
    return &ui_img_snow_png;
  }
  else if (weatherCode >= 95 && weatherCode <= 99) {
    return &ui_img_thunderstorm_png;
  }
  return isDay ? &ui_img_partlysunny_png : &ui_img_cloudy_png;
}

// Fonction pour récupérer uniquement le code météo (pour les icônes)
bool fetchWeatherCode(int &weatherCode, bool &isDay) {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }
  
  HTTPClient http;
  String url = "http://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUDE, 4) + 
               "&longitude=" + String(LONGITUDE, 4) + 
               "&current_weather=true";
  
  Serial.print("Fetching weather code from: ");
  Serial.println(url);
  
  http.begin(url);
  http.setTimeout(10000);
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String payload = http.getString();
    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error) {
      weatherCode = doc["current_weather"]["weathercode"];
      isDay = doc["current_weather"]["is_day"];
      
      Serial.print("Weather code: ");
      Serial.println(weatherCode);
      Serial.print("Is day: ");
      Serial.println(isDay ? "Yes" : "No");
      
      http.end();
      return true;
    }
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

extern bsp::ESP323248S035C<class Main> target;
class Main: public bsp::View {
private:
  float indoor_temperature = 0.0;
  float indoor_humidity = 0.0;
  int weather_code = 0;
  bool is_day = true;
  unsigned long last_weather_update = 0;
  unsigned long last_sensor_update = 0;
  
  // Fonction pour envoyer une requête GET pour basculer une scène
  static void sendSceneToggle(const char* scene_name) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi not connected, cannot send scene toggle");
      return;
    }
    
    HTTPClient http;
    String url = "http://" + String(SCENE_SERVER_HOST) + ":" + 
                 String(SCENE_SERVER_PORT) + "/?accessoryId=" + String(scene_name) + "&state=true";
    
    Serial.print("Sending GET to: ");
    Serial.println(url);
    
    http.begin(url);
    http.setTimeout(5000);
    
    int httpCode = http.GET();
    
    Serial.print("HTTP Response code: ");
    Serial.println(httpCode);
    
    if (httpCode > 0) {
      if (httpCode == 200 || httpCode == 201) {
        String response = http.getString();
        Serial.print("Response: ");
        Serial.println(response);
      } else {
        Serial.print("Error response: ");
        Serial.println(http.getString());
      }
    } else {
      Serial.print("HTTP GET failed, error: ");
      Serial.println(http.errorToString(httpCode));
    }
    
    http.end();
  }
  
  // Gestionnaires d'événements pour les boutons
  static void onMaisonOffButtonClick(lv_event_t* e) {
    Serial.println("Maison Off button clicked");
    sendSceneToggle("maison-off");
  }
  
  static void onDefaultButtonClick(lv_event_t* e) {
    Serial.println("Default button clicked");
    sendSceneToggle("default");
  }
  
  static void onAmbianceButtonClick(lv_event_t* e) {
    Serial.println("Ambiance Patio button clicked");
    sendSceneToggle("ambiance-patio");
  }
  
  // Reconnexion MQTT
  void reconnectMQTT() {
    if (!mqttClient.connected()) {
      Serial.print("Connecting to MQTT broker...");
      String clientId = "ESP32-WallBoard-";
      clientId += String(random(0xffff), HEX);
      
      if (mqttClient.connect(clientId.c_str())) {
        Serial.println(" connected!");
        mqttClient.subscribe(MQTT_TOPIC_OUTDOOR_TEMP);
        Serial.print("Subscribed to: ");
        Serial.println(MQTT_TOPIC_OUTDOOR_TEMP);
      } else {
        Serial.print(" failed, rc=");
        Serial.println(mqttClient.state());
      }
    }
  }
  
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

    // Web logs
    Logger.begin(23);
    
    // Show "Connecting..." on display
    lv_label_set_text(ui_TimeLabel, "--:--");
    lv_label_set_text(ui_OutsideTempValueLabel, "--°");
    lv_label_set_text(ui_InteriorTempValueLabel, "--°");
    lv_label_set_text(ui_HumidityValueLabel, "--%");
    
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
      
      // Configure MQTT
      Serial.println("Configuring MQTT...");
      mqttClient.setServer(MQTT_HOST, MQTT_PORT);
      mqttClient.setCallback(mqttCallback);
      reconnectMQTT();
      
      // Configure OTA (Over-The-Air updates)
      Serial.println("Configuring OTA...");
      ArduinoOTA.setHostname(OTA_HOSTNAME);
      ArduinoOTA.setPassword(OTA_PASSWORD);
      
      ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        Serial.println("OTA: Start updating " + type);
        // Éteindre l'écran pendant la mise à jour
        bsp::tpc_type::set_backlight(0);
      });
      
      ArduinoOTA.onEnd([]() {
        Serial.println("\nOTA: Update complete!");
      });
      
      ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        static unsigned int last_percent = 0;
        unsigned int percent = (progress / (total / 100));
        if (percent != last_percent && percent % 10 == 0) {
          Serial.printf("OTA Progress: %u%%\n", percent);
          last_percent = percent;
        }
      });
      
      ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("OTA Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
        else if (error == OTA_END_ERROR) Serial.println("End Failed");
        // Rallumer l'écran en cas d'erreur
        bsp::tpc_type::set_backlight(255);
      });
      
      ArduinoOTA.begin();
      Serial.println("OTA ready!");
      Serial.print("OTA Hostname: ");
      Serial.println(OTA_HOSTNAME);
      
      // Fetch initial indoor sensor data
      Serial.println("Fetching initial sensor data...");
      if (fetchSensorData(indoor_temperature, indoor_humidity)) {
        char temp_str[16];
        char hum_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.0f°", round(indoor_temperature));
        snprintf(hum_str, sizeof(hum_str), "%.0f%%", round(indoor_humidity));
        lv_label_set_text(ui_InteriorTempValueLabel, temp_str);
        lv_label_set_text(ui_HumidityValueLabel, hum_str);
        last_sensor_update = millis();
      }
      
      // Fetch initial weather code for icon
      Serial.println("Fetching weather code...");
      if (fetchWeatherCode(weather_code, is_day)) {
        const lv_image_dsc_t* icon = getWeatherIcon(weather_code, is_day);
        lv_obj_set_style_bg_image_src(ui_WeatherIcon, icon, LV_PART_MAIN | LV_STATE_DEFAULT);
        last_weather_update = millis();
      }
      
      // Wait a bit for MQTT message
      Serial.println("Waiting for MQTT outdoor temperature...");
      for (int i = 0; i < 20 && !mqtt_outdoor_temp_received; i++) {
        mqttClient.loop();
        delay(100);
      }
      
      if (mqtt_outdoor_temp_received) {
        char temp_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.0f°", round(mqtt_outdoor_temperature));
        lv_label_set_text(ui_OutsideTempValueLabel, temp_str);
      }
      
    } else {
      Serial.println("\nWiFi connection failed!");
      lv_label_set_text(ui_TimeLabel, "WiFi Error");
    }
    
    // Attacher les gestionnaires d'événements aux boutons
    Serial.println("Attaching button event handlers...");
    lv_obj_add_event_cb(ui_maisonOffButton, onMaisonOffButtonClick, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_defaultButton, onDefaultButtonClick, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_ambianceButton, onAmbianceButtonClick, LV_EVENT_CLICKED, NULL);
    Serial.println("Button event handlers attached!");
    
    Serial.println("=== INITIALIZATION COMPLETE ===");
    return true;
  }

  void update(msecu32_t const now) override {
    // Handle OTA updates
    ArduinoOTA.handle();

    // Web logs
    Logger.loop();

    // Backlight control based on ambient light
    int light = target.hw<bsp::cds_type>().get();

    uint16_t backlight;
    if (light <= 1000) {
        backlight = 255;   // 100%
    } else if (light <= 2200) {
        backlight = 128;   // 50%
    } else {
        backlight = 76;    // 30%
    }
    bsp::tpc_type::set_backlight(backlight);
    
    // Maintain MQTT connection
    if (!mqttClient.connected()) {
      reconnectMQTT();
    }
    mqttClient.loop();
    
    // Update time display every second
    static uint32_t last_time_update = 0;
    if (now.count() - last_time_update >= 1000) {
      last_time_update = now.count();
      
      // Get current time
      struct tm timeinfo;
      if (getLocalTime(&timeinfo)) {
        char time_str[16];
        strftime(time_str, sizeof(time_str), "%H:%M", &timeinfo);
        lv_label_set_text(ui_TimeLabel, time_str);
      }
    }
    
    // Update indoor sensor data every 30 seconds
    if (millis() - last_sensor_update >= SENSOR_UPDATE_INTERVAL) {
      Serial.println("Updating indoor sensor...");
      if (fetchSensorData(indoor_temperature, indoor_humidity)) {
        char temp_str[16];
        char hum_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.0f°", round(indoor_temperature));
        snprintf(hum_str, sizeof(hum_str), "%.0f%%", round(indoor_humidity));
        lv_label_set_text(ui_InteriorTempValueLabel, temp_str);
        lv_label_set_text(ui_HumidityValueLabel, hum_str);
      }
      last_sensor_update = millis();
    }
    
    // Update outdoor temperature from MQTT (if received)
    if (mqtt_outdoor_temp_received) {
      char temp_str[16];
      snprintf(temp_str, sizeof(temp_str), "%.0f°", round(mqtt_outdoor_temperature));
      lv_label_set_text(ui_OutsideTempValueLabel, temp_str);
      mqtt_outdoor_temp_received = false; // Reset flag
    }
    
    // Update weather icon every 10 minutes
    if (millis() - last_weather_update >= WEATHER_UPDATE_INTERVAL) {
      Serial.println("Updating weather icon...");
      if (fetchWeatherCode(weather_code, is_day)) {
        const lv_image_dsc_t* icon = getWeatherIcon(weather_code, is_day);
        lv_obj_set_style_bg_image_src(ui_WeatherIcon, icon, LV_PART_MAIN | LV_STATE_DEFAULT);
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
