/*
 * ESP8266 USB WiFi Dongle — ESP #1
 * Colok ke laptop via USB (FTDI). Terima data serial → kirim ke ESP #2 via ESP-NOW
 */

#include <ESP8266WiFi.h>
#include <espnow.h>

// MAC address ESP #2 (GANTI dengan MAC ESP kedua lo)
uint8_t gatewayMac[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(gatewayMac, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);

  Serial.println("ESP#1 READY");
}

void loop() {
  if (Serial.available() > 0) {
    uint8_t buf[256];
    int len = Serial.readBytes(buf, min(Serial.available(), 256));

    // Kirim ke ESP #2 via ESP-NOW
    esp_now_send(gatewayMac, buf, len);
  }
}
