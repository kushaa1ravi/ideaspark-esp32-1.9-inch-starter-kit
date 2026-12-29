#include <Arduino.h>
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.printf("Chip: %s\n", ESP.getChipModel());
  Serial.printf("Revision: %u\n", ESP.getChipRevision());
  Serial.printf("CPU cores: %u\n", ESP.getChipCores());
  Serial.printf("CPU frequency: %u MHz\n", ESP.getCpuFreqMHz());
  Serial.printf("Flash: %lu bytes\n", (unsigned long)ESP.getFlashChipSize());
  Serial.printf("Flash: %.2f MiB\n", ESP.getFlashChipSize() / 1048576.0);
  Serial.printf("PSRAM: %lu bytes\n", (unsigned long)ESP.getPsramSize());
}
void loop() {}
