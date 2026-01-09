///////////////////////////////////////////////////////////////////////////////
// File Name: lab_01c.ino
//
// Description: This program connects an M5StickC Plus2 to WPA2 Enterprise 
// Wi-Fi, sends dummy sensor data to a ThingSpeak channel every 15 seconds, 
// and displays connection status on the device screen, demonstrating secure 
// IoT data logging.
//
// Note: MQTT credentials and sensitive connection details have been 
// removed for security and privacy. Users will need to provide their own 
// information to run the system.
//
// Record of Revisions (Date | Author | Change):  
// 09/04/20245 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <M5StickCPlus2.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>

// ESP-IDF headers for WPA2 Enterprise
#include "esp_wifi.h"
#include "esp_wpa2.h"  

#define EAP_IDENTITY "REMOVED" // Username
#define EAP_USERNAME "REMOVED" // Campus login
#define EAP_PASSWORD "REMOVED" // Campus password

#define THINGSPEAK_CHANNEL_ID REMOVED
#define THINGSPEAK_WRITE_KEY "REMOVED"

const char* ssid = "REMOVED";
const unsigned long RECONNECT_INTERVAL = 30000; // 30 sec

WiFiClient client;
unsigned long prevMillis = 0;

void wifiSetup() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);

  // WPA2 Enterprise setup
  esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)EAP_IDENTITY, strlen(EAP_IDENTITY));
  esp_wifi_sta_wpa2_ent_set_username((uint8_t *)EAP_USERNAME, strlen(EAP_USERNAME));
  esp_wifi_sta_wpa2_ent_set_password((uint8_t *)EAP_PASSWORD, strlen(EAP_PASSWORD));

  esp_wifi_sta_wpa2_ent_enable();

  WiFi.begin(ssid);

  Serial.println("Connecting to WPA2 Enterprise WiFi...");
}

void setup() {
  M5.begin();
  Serial.begin(115200);

  wifiSetup();
  ThingSpeak.begin(client);
  prevMillis = millis();

  // LCD status
  M5.Lcd.setRotation(3);
  M5.Lcd.setTextSize(2);
  M5.Lcd.println("Booting...");
}

void loop() {
  M5.update();

  // WiFi check
  if (WiFi.status() != WL_CONNECTED) {
    unsigned long currentMillis = millis();
    if (currentMillis - prevMillis >= RECONNECT_INTERVAL) {
      Serial.println("Retrying WPA2-Enterprise connection...");
      M5.Lcd.println("Reconnecting...");
      wifiSetup();
      prevMillis = currentMillis;
    }
    return; // Skip ThingSpeak while disconnected
  }

  // Send dummy data to ThingSpeak every 15s
  static unsigned long lastThingSpeak = 0;
  if (millis() - lastThingSpeak > 15000) {
    ThingSpeak.setField(1, random(0, 100));
    int response = ThingSpeak.writeFields(THINGSPEAK_CHANNEL_ID, THINGSPEAK_WRITE_KEY);

    Serial.print("ThingSpeak response: ");
    Serial.println(response);

    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setCursor(0, 0);
    M5.Lcd.printf("WiFi OK\nIP: %s\n", WiFi.localIP().toString().c_str());
    M5.Lcd.printf("Sent val\nResp: %d", response);

    lastThingSpeak = millis();
  }
}


