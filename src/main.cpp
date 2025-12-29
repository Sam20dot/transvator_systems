#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>

const char* ssid = "sam";
const char* password = "12345678";

WebServer server(80);

// Serve HTML from SPIFFS
void handleRoot() {
  File file = SPIFFS.open("/index.html", "r");
  if (!file) {
    server.send(404, "text/plain", "File not found");
    return;
  }
  server.streamFile(file, "text/html");
  file.close();
}

// Live BLE data endpoint
String getBLEJson() {
  return "[{\"mac\":\"12:34:56:78:9A:BC\",\"rssi\":-72,\"name\":\"\"}]";
}

void handleBLE() {
  server.send(200, "application/json", getBLEJson());
}

void setup() {
  Serial.begin(115200);

  // Mount SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected! IP: " + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/ble", handleBLE);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
