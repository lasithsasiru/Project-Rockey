#include <Arduino.h>

// Left Motor (Channel A)
const int ENA_PIN = 10;
const int IN1_PIN = 11;
const int IN2_PIN = 12;

// Right Motor (Channel B)
const int IN3_PIN = 13;
const int IN4_PIN = 14;
const int ENB_PIN = 15;

void setLeftMotor(int pwm, bool forward) {
  digitalWrite(IN1_PIN, forward ? HIGH : LOW);
  digitalWrite(IN2_PIN, forward ? LOW  : HIGH);
  analogWrite(ENA_PIN, constrain(pwm, 0, 255));
}

void setRightMotor(int pwm, bool forward) {
  digitalWrite(IN3_PIN, forward ? HIGH : LOW);
  digitalWrite(IN4_PIN, forward ? LOW  : HIGH);
  analogWrite(ENB_PIN, constrain(pwm, 0, 255));
}

void activeBrakeBoth() {
  // Shorting both motor inputs with EN HIGH locks both wheels immediately
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, HIGH);
  digitalWrite(IN3_PIN, HIGH);
  digitalWrite(IN4_PIN, HIGH);
  analogWrite(ENA_PIN, 255);
  analogWrite(ENB_PIN, 255);
}

void coastStopBoth() {
  analogWrite(ENA_PIN, 0);
  analogWrite(ENB_PIN, 0);
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);
  pinMode(ENB_PIN, OUTPUT);

  coastStopBoth();

  Serial.println("=== Project Rocky: L298N + 2x DC Motors Bench Test ===");
  Serial.println("Starting in 3 seconds — make sure wheels are lifted off the desk!");
  delay(3000);
}

void loop() {
  // 1. FORWARD PWM DEADZONE RAMP (watch exact PWM where each wheel starts spinning)
  Serial.println("\n[1/5] FORWARD PWM RAMP (50 -> 255) — Watch for Deadzone PWM!");
  for (int pwm = 50; pwm <= 255; pwm += 15) {
    Serial.printf("  Forward PWM = %d / 255\n", pwm);
    setLeftMotor(pwm, true);
    setRightMotor(pwm, true);
    delay(1500);
  }

  // 2. ACTIVE BRAKE TEST (instant wheel lock from full speed)
  Serial.println("[2/5] ACTIVE BRAKE! (Wheels should stop instantly)");
  activeBrakeBoth();
  delay(2000);
  coastStopBoth();
  delay(1000);

  // 3. REVERSE TEST
  Serial.println("[3/5] BOTH MOTORS REVERSE (PWM = 180)");
  setLeftMotor(180, false);
  setRightMotor(180, false);
  delay(3000);
  activeBrakeBoth();
  delay(1500);

  // 4. INDIVIDUAL LEFT & RIGHT POLARITY CHECK
  Serial.println("[4/5] LEFT MOTOR ONLY — FORWARD (PWM = 180)");
  coastStopBoth();
  setLeftMotor(180, true);
  delay(2500);

  Serial.println("[5/5] RIGHT MOTOR ONLY — FORWARD (PWM = 180)");
  coastStopBoth();
  setRightMotor(180, true);
  delay(2500);

  // SAFE IDLE PAUSE
  Serial.println("--- IDLE STOP (4 seconds) — Check heatsink stays cool ---");
  coastStopBoth();
  delay(4000);
}
