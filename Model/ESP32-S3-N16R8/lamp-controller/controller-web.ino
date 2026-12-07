#include <WiFi.h>
#include <WebServer.h>

#define RGB_PIN 48

// Nama dan password Wi-Fi yang dipancarkan ESP32-S3
const char* ssid = "GW_CUMAN_NYOBA_JING";
const char* password = "12345678"; // Minimal 8 karakter

WebServer server(80);

// Tampilan halaman web (HTML + CSS + JavaScript)
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Kontrol RGB ESP32-S3</title>
  <style>
    body { font-family: sans-serif; text-align: center; background: #121212; color: white; margin-top: 50px; }
    input[type="color"] { width: 160px; height: 160px; border: none; border-radius: 50%; cursor: pointer; background: none; }
    button { padding: 12px 24px; font-size: 16px; margin-top: 25px; border: none; border-radius: 8px; background: #e74c3c; color: white; cursor: pointer; }
  </style>
</head>
<body>
  <h2>Kontrol LED RGB</h2>
  <p>Sentuh lingkaran untuk pilih warna:</p>
  <input type="color" id="colorPicker" value="#00ff00" oninput="kirimWarna(this.value)">
  <br>
  <button onclick="matikanLed()">Matikan LED</button>

  <script>
    function kirimWarna(hex) {
      let r = parseInt(hex.substring(1, 3), 16);
      let g = parseInt(hex.substring(3, 5), 16);
      let b = parseInt(hex.substring(5, 7), 16);
      fetch(`/set?r=${r}&g=${g}&b=${b}`);
    }
    function matikanLed() {
        document.getElementById('colorPicker').value = '#000000';
        fetch('/set?r=0&g=0&b=0');
    }
    </script>
    </body>
    </html>
    )rawliteral";

  void handleRoot() {
      server.send(200, "text/html", htmlPage);
  }

  void handleSetColor() {
      if (server.hasArg("r") && server.hasArg("g") && server.hasArg("b")) {
          int r = server.arg("r").toInt();
          int g = server.arg("g").toInt();
          int b = server.arg("b").toInt();
          neopixelWrite(RGB_PIN, r, g, b);
      }
      server.send(200, "text/plain", "OK");
  }

  void setup() {
      Serial.begin(115200);
      neopixelWrite(RGB_PIN, 0, 0, 0); // Pastikan LED mati di awal

      // Menyalakan Wi-Fi Access Point
      WiFi.softAP(ssid, password);
      Serial.print("Wi-Fi Aktif! Buka IP ini di browser: ");
      Serial.println(WiFi.softAPIP());

      // Mengatur rute URL
      server.on("/", handleRoot);
      server.on("/set", handleSetColor);
      server.begin();
  }

  void loop() {
      server.handleClient();
  }
