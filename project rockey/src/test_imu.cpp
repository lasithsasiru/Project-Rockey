#include <Arduino.h>
#include <Wire.h>

const int SDA_PIN = 8;
const int SCL_PIN = 9;

uint8_t imuAddr = 0x68;
float gzBias = 0.0f;
float yawDeg = 0.0f;
unsigned long lastMicros = 0;
unsigned long lastPrintMs = 0;

void writeReg(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

uint8_t readReg(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(addr, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

bool readIMU(int16_t &ax, int16_t &ay, int16_t &az, int16_t &gz) {
  Wire.beginTransmission(imuAddr);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom(imuAddr, (uint8_t)14) != 14) return false;
  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // Skip temperature
  Wire.read(); Wire.read(); // Skip gx
  Wire.read(); Wire.read(); // Skip gy
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("=== Project Rocky: MPU-9250 IMU Bench Test ===");

  Wire.begin(SDA_PIN, SCL_PIN, 100000); // 100 kHz standard I2C

  // 1. Auto-detect I2C address (0x68 or 0x69)
  Wire.beginTransmission(0x68);
  if (Wire.endTransmission() == 0) {
    imuAddr = 0x68;
  } else {
    Wire.beginTransmission(0x69);
    if (Wire.endTransmission() == 0) {
      imuAddr = 0x69;
    } else {
      Serial.println("ERROR: No IMU found at 0x68 or 0x69! Check SDA/SCL/3V3/GND.");
      while (true) delay(1000);
    }
  }
  Serial.printf("Found I2C device at: 0x%02X\n", imuAddr);

  // 2. Check WHO_AM_I register (0x75)
  uint8_t whoAmI = readReg(imuAddr, 0x75);
  Serial.printf("WHO_AM_I: 0x%02X -> ", whoAmI);
  if (whoAmI == 0x71)      Serial.println("Genuine MPU-9250");
  else if (whoAmI == 0x73) Serial.println("Genuine MPU-9255");
  else if (whoAmI == 0x70) Serial.println("MPU-6500 Clone (Totally fine for 6-axis indoor yaw!)");
  else                     Serial.println("Unknown chip ID");

  // 3. Wake up IMU & set +/-250 deg/s gyro and +/-2g accel
  writeReg(imuAddr, 0x6B, 0x00); // PWR_MGMT_1: Wake up
  delay(100);
  writeReg(imuAddr, 0x1B, 0x00); // GYRO_CONFIG: +/-250 deg/s (131 LSB/deg/s)
  writeReg(imuAddr, 0x1C, 0x00); // ACCEL_CONFIG: +/-2g (16384 LSB/g)

  // 4. Calibrate stationary gyro Z bias (keep sensor completely flat & still!)
  Serial.println("Calibrating gyro bias... Keep IMU flat and still for 1 second.");
  long gzSum = 0;
  int16_t ax, ay, az, gz;
  for (int i = 0; i < 500; i++) {
    readIMU(ax, ay, az, gz);
    gzSum += gz;
    delay(2);
  }
  gzBias = gzSum / 500.0f;
  Serial.printf("Calibration done! Gyro Z Bias: %.2f LSB\n", gzBias);
  Serial.println("Now rotate the board flat by 90 deg on your desk to test Yaw...\n");

  lastMicros = micros();
}

void loop() {
  int16_t ax, ay, az, gz;
  unsigned long nowMicros = micros();
  float dt = (nowMicros - lastMicros) / 1000000.0f;
  lastMicros = nowMicros;

  if (readIMU(ax, ay, az, gz)) {
    float gzDegPerSec = (gz - gzBias) / 131.0f;
    // Ignore tiny sensor noise below 0.3 deg/s when stationary
    if (fabs(gzDegPerSec) > 0.3f) {
      yawDeg += gzDegPerSec * dt;
    }

    if (millis() - lastPrintMs >= 150) {
      lastPrintMs = millis();
      Serial.printf("Yaw: %7.2f deg | Accel (g): X=%5.2f  Y=%5.2f  Z=%5.2f\n",
                    yawDeg, ax / 16384.0f, ay / 16384.0f, az / 16384.0f);
    }
  }
  delay(5);
}
