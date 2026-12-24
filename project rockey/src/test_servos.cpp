#include <Arduino.h>

const int PAN_PIN  = 16;   // Bottom / Left-Right servo
const int TILT_PIN = 17;   // Top / Up-Down servo

// Native 50 Hz (20,000 us period), 14-bit LEDC PWM (max resolution on ESP32-S3)
const int SERVO_FREQ_HZ  = 50;
const int SERVO_RES_BITS = 14;
const int MIN_PULSE_US   = 500;   // 0 deg
const int MAX_PULSE_US   = 2500;  // 180 deg (90 deg = exact 1500 us center)

int panAngle  = 90;
int tiltAngle = 90;

uint32_t angleToDuty(int angle) {
  angle = constrain(angle, 0, 180);
  uint32_t pulseUs = MIN_PULSE_US + (uint32_t)angle * (MAX_PULSE_US - MIN_PULSE_US) / 180;
  return (pulseUs * ((1UL << SERVO_RES_BITS) - 1)) / 20000;
}

void writeServo(int pin, int angle) {
  ledcWrite(pin, angleToDuty(angle));
}

void moveSmooth(int pin, int &currentAngle, int targetAngle, int stepDelayMs = 20) {
  targetAngle = constrain(targetAngle, 0, 180);
  int step = (targetAngle >= currentAngle) ? 1 : -1;
  while (currentAngle != targetAngle) {
    currentAngle += step;
    writeServo(pin, currentAngle);
    delay(stepDelayMs);
  }
}

void runGentleSweep(int lowDeg, int highDeg) {
  Serial.printf("Sweeping Pan (%d -> %d -> 90)...\n", lowDeg, highDeg);
  moveSmooth(PAN_PIN, panAngle, lowDeg, 20);
  delay(400);
  moveSmooth(PAN_PIN, panAngle, highDeg, 20);
  delay(400);
  moveSmooth(PAN_PIN, panAngle, 90, 20);
  delay(400);

  Serial.printf("Sweeping Tilt (%d -> %d -> 90)...\n", lowDeg, highDeg);
  moveSmooth(TILT_PIN, tiltAngle, lowDeg, 20);
  delay(400);
  moveSmooth(TILT_PIN, tiltAngle, highDeg, 20);
  delay(400);
  moveSmooth(TILT_PIN, tiltAngle, 90, 20);
  delay(400);
}

void printHelp() {
  Serial.println("\n=== Project Rocky: 2x Pan-Tilt Servo Calibration ===");
  Serial.println("Commands (type and press Enter):");
  Serial.println("  p <0-180>  -> Move Pan servo smoothly  (e.g. p 60)");
  Serial.println("  t <0-180>  -> Move Tilt servo smoothly (e.g. t 110)");
  Serial.println("  c          -> Center both servos to 90 deg");
  Serial.println("  s          -> Run gentle safe sweep (60 to 120 deg)");
  Serial.printf("Current Angles -> Pan: %d deg | Tilt: %d deg\n\n", panAngle, tiltAngle);
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  ledcAttach(PAN_PIN, SERVO_FREQ_HZ, SERVO_RES_BITS);
  ledcAttach(TILT_PIN, SERVO_FREQ_HZ, SERVO_RES_BITS);

  // Move gently to 90 deg center first
  writeServo(PAN_PIN, panAngle);
  writeServo(TILT_PIN, tiltAngle);

  printHelp();
  Serial.println("Running initial gentle 70-110 deg check in 3 seconds...");
  delay(3000);
  runGentleSweep(70, 110);
  Serial.println("Ready! Use p <angle> and t <angle> in 5-deg steps to find safe limits.");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toLowerCase();
    if (cmd.length() == 0) return;

    if (cmd == "c") {
      moveSmooth(PAN_PIN, panAngle, 90, 20);
      moveSmooth(TILT_PIN, tiltAngle, 90, 20);
    } else if (cmd == "s") {
      runGentleSweep(60, 120);
    } else if (cmd.startsWith("p ")) {
      int target = cmd.substring(2).toInt();
      moveSmooth(PAN_PIN, panAngle, target, 20);
    } else if (cmd.startsWith("t ")) {
      int target = cmd.substring(2).toInt();
      moveSmooth(TILT_PIN, tiltAngle, target, 20);
    } else {
      Serial.println("Unknown command. Try: p 60, t 110, c, or s");
      return;
    }

    Serial.printf("Current Angles -> Pan: %d deg | Tilt: %d deg\n", panAngle, tiltAngle);
  }
}
