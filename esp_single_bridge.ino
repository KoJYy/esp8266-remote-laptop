/*
 * ESP8266 USB WiFi Dongle — SINGLE ESP MODE
 * Laptop → USB/Serial → ESP → WiFi → Internet
 *
 * Ganti SSID & PASSWORD sesuai WiFi lo
 */

#include <ESP8266WiFi.h>

const char* ssid = "SSID-WIFI-LO";
const char* password = "PASSWORD-WIFI-LO";

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(100);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting...");
    delay(500);
  }

  server.begin();
  Serial.println("READY");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "AT") {
      Serial.println("OK");
    }
  }

  WiFiClient client = server.available();
  if (client) {
    while (client.connected()) {
      if (client.available()) {
        int c = client.read();
        Serial.write(c);
      }
    }
    client.stop();
  }
}
