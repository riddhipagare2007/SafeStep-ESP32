
#include <Wire.h>
#include "BluetoothSerial.h"
#include <math.h>

// Bluetooth
BluetoothSerial SerialBT;

// ESP32 I2C pins
#define SDA_PIN 21
#define SCL_PIN 22

// MPU6050 addresses
#define MPU_ADDR_1 0x68
#define MPU_ADDR_2 0x69

// MPU6050 registers
#define PWR_MGMT_1 0x6B
#define ACCEL_CONFIG 0x1C
#define ACCEL_XOUT_H 0x3B
#define WHO_AM_I 0x75

// Accelerometer scale (+/-4g)
const float ACCEL_SCALE = 8192.0;

// Fall detection threshold
const float IMPACT_THRESHOLD = 2.0;

// Alert cooldown
const unsigned long COOLDOWN = 3000;

byte mpuAddress = 0;

unsigned long lastFallTime = 0;

// --------------------------------
// Find MPU6050
// --------------------------------
bool findMPU() {

  byte addresses[] = {MPU_ADDR_1, MPU_ADDR_2};

  for (byte i = 0; i < 2; i++) {

    Wire.beginTransmission(addresses[i]);

    if (Wire.endTransmission() == 0) {

      mpuAddress = addresses[i];

      Serial.print("MPU6050 found at: 0x");
      Serial.println(mpuAddress, HEX);

      Serial.print("WHO_AM_I: 0x");
      Serial.println(readMPU(WHO_AM_I), HEX);

      return true;
    }
  }

  return false;
}

// --------------------------------
// Read MPU register
// --------------------------------
byte readMPU(byte reg) {

  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);
  Wire.endTransmission(false);

  Wire.requestFrom(mpuAddress, (byte)1);

  if (Wire.available()) {
    return Wire.read();
  }

  return 0;
}

// --------------------------------
// Write MPU register
// --------------------------------
void writeMPU(byte reg, byte value) {

  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

// --------------------------------
// Read X Y Z acceleration
// --------------------------------
bool readAcceleration(float &x, float &y, float &z) {

  Wire.beginTransmission(mpuAddress);
  Wire.write(ACCEL_XOUT_H);
  Wire.endTransmission(false);

  if (Wire.requestFrom(mpuAddress, (byte)6) != 6) {
    return false;
  }

  int16_t ax = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t ay = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t az = (int16_t)((Wire.read() << 8) | Wire.read());

  x = ax / ACCEL_SCALE;
  y = ay / ACCEL_SCALE;
  z = az / ACCEL_SCALE;

  return true;
}

// --------------------------------
// Send fall alert
// --------------------------------
void sendFallAlert() {

  Serial.println();
  Serial.println("************************");
  Serial.println("     FALL DETECTED!");
  Serial.println("************************");

  if (SerialBT.hasClient()) {

    SerialBT.println("************************");
    SerialBT.println("     FALL DETECTED!");
    SerialBT.println("************************");

    Serial.println("Alert sent to Android phone");

  } else {

    Serial.println("Phone not connected!");
  }
}

// --------------------------------
// Setup
// --------------------------------
void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  SerialBT.begin("FallGuard-ESP32");

  Serial.println();
  Serial.println("================================");
  Serial.println("       FALLGUARD SYSTEM");
  Serial.println("================================");

  if (!findMPU()) {

    Serial.println("MPU6050 NOT FOUND!");

    while (1) {
      delay(1000);
    }
  }

  // Wake up MPU6050
  writeMPU(PWR_MGMT_1, 0x00);
  delay(100);

  // Set accelerometer range to +/-4g
  writeMPU(ACCEL_CONFIG, 0x08);
  delay(100);

  Serial.println("MPU6050 initialized!");
  Serial.println("Bluetooth: FallGuard-ESP32");
  Serial.println("System ready!");
  Serial.println("--------------------------------");
}

// --------------------------------
// Main loop
// --------------------------------
void loop() {

  float x, y, z;

  // Read sensor
  if (!readAcceleration(x, y, z)) {

    Serial.println("MPU6050 reading error!");
    delay(100);
    return;
  }

  // Calculate total acceleration
  float total = sqrt(x*x + y*y + z*z);

  // Display X Y Z axes
  Serial.print("X Axis: ");
  Serial.print(x, 2);
  Serial.print(" g");

  Serial.print(" | Y Axis: ");
  Serial.print(y, 2);
  Serial.print(" g");

  Serial.print(" | Z Axis: ");
  Serial.print(z, 2);
  Serial.print(" g");

  Serial.print(" | Total: ");
  Serial.print(total, 2);
  Serial.println(" g");

  // Bluetooth connection status
  static bool previousConnection = false;

  bool connected = SerialBT.hasClient();

  if (connected && !previousConnection) {

    Serial.println("Android phone connected!");
    SerialBT.println("FallGuard Connected!");

  }

  previousConnection = connected;

  // Detect acceleration above 2g
  unsigned long now = millis();

  if (total > IMPACT_THRESHOLD &&
      now - lastFallTime >= COOLDOWN) {

    sendFallAlert();

    lastFallTime = now;
  }

  delay(100);
}

