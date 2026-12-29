#include <WiFi.h>
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(200);
}
void loop() {
  Serial.println("Scanning Wi-Fi...");
  int n = WiFi.scanNetworks();
  if (n < 0) {
    Serial.println("Scan failed");
  } else {
    Serial.printf("Found %d networks\n", n);
    for (int i = 0; i < n; i++) {
      Serial.printf("%d: %s (%d dBm)\n", i + 1,
                    WiFi.SSID(i).c_str(), WiFi.RSSI(i));
    }
  }
  WiFi.scanDelete();
  delay(5000);
}
