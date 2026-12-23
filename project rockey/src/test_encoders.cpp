#include <Arduino.h>

const int ENC_LEFT_PIN  = 6;
const int ENC_RIGHT_PIN = 7;

volatile long leftTicks  = 0;
volatile long rightTicks = 0;

volatile unsigned long lastLeftUs  = 0;
volatile unsigned long lastRightUs = 0;
const unsigned long DEBOUNCE_US = 1000; // 1 ms noise filter

void IRAM_ATTR onLeftTick() {
  unsigned long now = micros();
  if (now - lastLeftUs > DEBOUNCE_US) {
    leftTicks++;
    lastLeftUs = now;
  }
}

void IRAM_ATTR onRightTick() {
  unsigned long now = micros();
  if (now - lastRightUs > DEBOUNCE_US) {
    rightTicks++;
    lastRightUs = now;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(ENC_LEFT_PIN, INPUT);
  pinMode(ENC_RIGHT_PIN, INPUT);

  attachInterrupt(digitalPinToInterrupt(ENC_LEFT_PIN),  onLeftTick,  RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_RIGHT_PIN), onRightTick, RISING);

  Serial.println("=== Project Rocky: Dual U-Slot IR Wheel Encoder Test ===");
  Serial.println("Pass a card or slotted disc through each U-slot...");
}

void loop() {
  static long prevL = -1;
  static long prevR = -1;

  noInterrupts();
  long l = leftTicks;
  long r = rightTicks;
  interrupts();

  if (l != prevL || r != prevR) {
    prevL = l;
    prevR = r;
    Serial.printf("Left Ticks: %4ld  |  Right Ticks: %4ld\n", l, r);
  }
  delay(50);
}
