/*
 * ESP8266 USB WiFi Dongle — ESP #2 (Gateway)
 * Terima data dari ESP #1 via ESP-NOW → teruskan ke internet via WiFi
 * Juga dengerin balasan dari internet → kirim balik ke ESP #1
 */

#include <ESP8266WiFi.h>
#include <espnow.h>

// GANTI dengan WiFi lo
const char* ssid = "SSID-WIFI-LO";
const char* password = "PASSWORD-WIFI-LO";

// MAC address ESP #1 (GANTI — liat di serial monitor pas ESP #1 jalan)
uint8_t dongleMac[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

WiFiServer server(80);
WiFiClient remoteClient;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  server.begin();

  WiFi.mode(WIFI_AP_STA);
  esp_now_init();
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onDataReceived);

  Serial.println("ESP#2 READY");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Handle balasan dari internet → kirim ke ESP #1
  WiFiClient client = server.available();
  if (client) {
    while (client.connected()) {
      if (client.available()) {
        String response = client.readString();
        // Kirim balik ke ESP #1
        esp_now_send(dongleMac, (uint8_t*)response.c_str(), response.length());
      }
    }
    client.stop();
  }
}

void onDataReceived(uint8_t *mac, uint8_t *data, uint8_t len) {
  // Data dari ESP #1 → teruskan ke internet
  if (remoteClient.connect("8.8.8.8", 80)) {
    remoteClient.write(data, len);
    remoteClient.stop();
  }
}
