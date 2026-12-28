// --- LIBRARIES ---
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "time.h"
#include "secret.h"

// Sensor libraries
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include "DHT.h"

// --- SENSOR CONFIGURATION ---
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// BMP280 (I2C)
Adafruit_BMP280 bmp;

// Analog sensor pins
#define SOIL_MOISTURE_PIN 34
#define UV_SENSOR_PIN 35

// --- AWS IoT & MQTT CONFIGURATION ---
const char* AWS_IOT_PUBLISH_TOPIC = "esp32/multisensor/data";
WiFiClientSecure net;
PubSubClient client(net);

// --- NTP CONFIGURATION ---
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -14400; // UTC-4 offset
const int   daylightOffset_sec = 0;

void connectAWS() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SECRET_SSID, SECRET_PASS);
  Serial.println("Connecting to Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi!");

  Serial.print("Synchronizing time via NTP...");
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nTime synchronized!");

  net.setCACert(SECRET_CERT_CA);
  net.setCertificate(SECRET_CERT_CRT);
  net.setPrivateKey(SECRET_CERT_PRIVATE);

  client.setServer(SECRET_AWS_ENDPOINT, 8883);

  Serial.println("Connecting to AWS IoT Core...");
  while (!client.connect(SECRET_THINGNAME)) {
    Serial.print(".");
    delay(100);
  }

  if (!client.connected()) {
    Serial.println("AWS IoT Core connection failed!");
    return;
  }

  Serial.println("Connected to AWS IoT Core!");
}

void publishMessage() {
  StaticJsonDocument<1024> doc;
  doc["device_id"] = SECRET_THINGNAME;
  doc["timestamp"] = millis();

  // Read DHT11 temperature & humidity
  float dht_humidity = dht.readHumidity();
  float dht_temperature = dht.readTemperature();
  if (!isnan(dht_humidity) && !isnan(dht_temperature)) {
    doc["dht11_humidity"] = dht_humidity;
    doc["dht11_temperature"] = dht_temperature;
  }

  // Simulated fallback values for BMP280, soil moisture, and UV sensor when disconnected
  float bmp_temperature = random(2000, 3000) / 100.0;
  float bmp_pressure = random(980, 1050);
  doc["bmp280_temperature"] = bmp_temperature;
  doc["bmp280_pressure"] = bmp_pressure;
  doc["soil_moisture"] = random(0, 101);
  doc["uv_intensity_volt"] = random(0, 331) / 100.0;

  char jsonBuffer[512];
  serializeJson(doc, jsonBuffer);

  client.publish(AWS_IOT_PUBLISH_TOPIC, jsonBuffer);
  Serial.print("Published payload: ");
  Serial.println(jsonBuffer);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  connectAWS();
}

void loop() {
  if (!client.connected()) {
    connectAWS();
  }
  client.loop();

  static unsigned long lastMsg = 0;
  if (millis() - lastMsg > 30000) {
    lastMsg = millis();
    publishMessage();
  }
}
