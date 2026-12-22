// Minimal ESP32 gateway -> Marslink cloud example.
// The LoRa receive code is intentionally left for the hardware team.
// Fill in WiFi credentials and the Vercel URL/API key.

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";
const char* API_URL = "https://YOUR-PROJECT.vercel.app/api/telemetry";
const char* API_KEY = "YOUR_GATEWAY_API_KEY";

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nGateway online");

  // Start SX1278 LoRa here using your team's existing hardware code.
}

void sendTelemetry(int nodeId, float temperature, float humidity, float dust, int rssi, float snr, long packetId) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + API_KEY);

  StaticJsonDocument<256> doc;
  doc["node_id"] = nodeId;
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  doc["dust"] = dust;
  doc["rssi"] = rssi;
  doc["snr"] = snr;
  doc["packet_id"] = packetId;

  String body;
  serializeJson(doc, body);

  int status = http.POST(body);
  Serial.printf("Cloud status: %d\n", status);
  Serial.println(http.getString());
  http.end();
}

void loop() {
  // Replace this demo block with your LoRa packet parser.
  static long packetId = 100;
  sendTelemetry(1, 24.8, 15.0, 12.0, -68, 7.2, packetId++);
  delay(5000);
}
