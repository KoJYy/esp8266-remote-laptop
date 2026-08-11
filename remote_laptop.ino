/*
 * ESP8266 — Remote Laptop Controller
 *
 * Colok ESP via FTDI ke laptop.
 * Buka IP dari serial monitor → remote dari HP.
 *
 * Tombol: Shutdown / Restart / Sleep / Lock / Status
 */

#include <ESP8266WiFi.h>

// GANTI dengan WiFi lo
const char* ssid = "SSID-WIFI-LO";
const char* password = "PASSWORD-WIFI-LO";

WiFiServer server(80);

const char* html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body{background:#1a1a2e;color:#eee;font-family:Arial;display:flex;flex-direction:column;align-items:center;padding:20px;margin:0}
    h1{color:#e94560;font-size:1.8em;margin-bottom:10px}
    p{color:#aaa;margin-bottom:20px}
    .btn{width:280px;padding:18px;margin:8px;border:none;border-radius:12px;font-size:1.1em;font-weight:bold;cursor:pointer;transition:0.2s}
    .btn:active{transform:scale(0.95)}
    .shutdown{background:#e94560;color:#fff}
    .restart{background:#f5a623;color:#fff}
    .sleep{background:#533483;color:#fff}
    .lock{background:#0f3460;color:#fff}
    .status-btn{background:#16213e;color:#e94560;border:2px solid #e94560;margin-top:20px}
    #status{background:#0d0d1a;border-radius:8px;padding:15px;width:280px;margin-top:15px;font-family:monospace;font-size:14px;white-space:pre-wrap;display:none}
  </style>
</head>
<body>
  <h1>🔌 Laptop Remote</h1>
  <p>Koj's ESP8266 Controller</p>
  <button class="btn shutdown" onclick="send('SHUTDOWN')">⏻ SHUTDOWN</button>
  <button class="btn restart" onclick="send('RESTART')">🔄 RESTART</button>
  <button class="btn sleep" onclick="send('SLEEP')">💤 SLEEP</button>
  <button class="btn lock" onclick="send('LOCK')">🔒 LOCK</button>
  <button class="btn status-btn" onclick="send('STATUS')">📊 GET STATUS</button>
  <div id="status"></div>
  <script>
    function send(cmd){
      var x = new XMLHttpRequest();
      x.open('GET','/cmd?q='+cmd,true);
      x.onload=function(){
        if(cmd=='STATUS'){document.getElementById('status').style.display='block';document.getElementById('status').textContent=x.responseText}
        else if(x.responseText=='OK'){/* fine */}
      };
      x.send();
    }
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(100);

  WiFi.begin(ssid, password);
  int c = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (c++ > 20) { /* timeout — lanjut aja */ break; }
  }

  server.begin();
  Serial.println("\nREADY");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String req = client.readStringUntil('\r');
  client.flush();

  if (req.indexOf("/cmd?q=") >= 0) {
    String cmd = req.substring(req.indexOf("q=")+2, req.indexOf(" HTTP"));
    cmd.trim();

    if (cmd == "STATUS") {
      // Minta status dari laptop via serial — tunggu 1 detik
      Serial.println("STATUS");
      delay(300);
      String response = "";
      while (Serial.available()) {
        response += (char)Serial.read();
      }
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/plain");
      client.println();
      client.print(response.length() ? response : "{\"cpu\":\"N/A\",\"temp\":\"N/A\"}");
    } else {
      // Kirim command ke laptop
      Serial.println(cmd);
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/plain");
      client.println();
      client.println("OK");
    }
  } else {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println();
    client.println(html);
  }

  client.stop();
}
