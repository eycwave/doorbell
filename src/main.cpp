#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "secrets.h"

const char* ssid          = WIFI_SSID;
const char* password      = WIFI_PASSWORD;
const char* mqtt_server   = MQTT_SERVER;
const int   mqtt_port     = MQTT_PORT;
const char* mqtt_user     = MQTT_USER;
const char* mqtt_password = MQTT_PASSWORD;

const int relayPin = 5;

WiFiClientSecure espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected.");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  if (String(topic) == MQTT_TOPIC_CMD && message == "RING") {
    Serial.println("Ringing doorbell...");
    digitalWrite(relayPin, LOW);
    delay(1000);
    digitalWrite(relayPin, HIGH);
    client.publish(MQTT_TOPIC_STATUS, "SUCCESS");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    String clientId = "ESP32Doorbell-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
      Serial.println(" connected.");
      client.subscribe(MQTT_TOPIC_CMD);
    } else {
      Serial.print(" failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5s...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Relay is active-low; keep it HIGH (off) on boot
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);

  setup_wifi();

  // Skip root CA verification (connection is still TLS-encrypted)
  espClient.setInsecure();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}