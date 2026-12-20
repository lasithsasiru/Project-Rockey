#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1500); // Give Serial Monitor time to connect

  Serial.println("=== Project Rocky: ESP32-S3 Test Bench ===");
  Serial.printf("Flash Size : %d MB\n", ESP.getFlashChipSize() / (1024 * 1024));
  Serial.printf("PSRAM Size : %d MB\n", ESP.getPsramSize() / (1024 * 1024));
}

void loop() {
  Serial.println("Heartbeat: ESP32-S3 is running!");
  delay(2000);
}