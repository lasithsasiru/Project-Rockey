#include <Arduino.h>

const int TRIG_PIN = 4;
const int ECHO_PIN = 5;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  Serial.println("=== Project Rocky: HC-SR04 Ultrasonic Bench Test ===");
}

void loop() {
  // Send a clean 10-microsecond HIGH pulse to TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure ECHO pulse duration (30,000 us timeout = ~5 meters max)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    Serial.println("Distance: Out of range (no echo received)");
  } else {
    float distanceCm = (duration * 0.0343f) / 2.0f;
    Serial.printf("Distance: %.1f cm\n", distanceCm);
  }

  delay(200); // 5 readings per second
}