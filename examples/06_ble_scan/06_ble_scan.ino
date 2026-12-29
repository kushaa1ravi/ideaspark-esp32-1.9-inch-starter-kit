#include <Arduino.h>
#include <BLE.h>
void setup() {
  Serial.begin(115200);
  delay(1000);
  if (!BLE.begin("ESP32 Scanner")) {
    Serial.println("BLE initialization failed");
    while (true) delay(1000);
  }
  Serial.println("BLE ready");
}
void loop() {
  BLEScan scan = BLE.getScan();
  if (!scan) {
    Serial.println("BLE scan unavailable");
    delay(5000);
    return;
  }
  scan.setActiveScan(false);
  scan.setFilterDuplicates(true);
  Serial.println("Scanning BLE for 5 seconds...");
  auto results = scan.startBlocking(5000);
  Serial.printf("Found %u BLE device(s)\n", (unsigned)results.size());
  unsigned i = 0;
  for (const BLEAdvertisedDevice &device : results) {
    Serial.printf("Device %u: %d dBm\n", ++i, device.getRSSI());
  }
  delay(5000);
}
