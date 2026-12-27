#include <Wire.h>
#include <math.h>

const int MPU_ADDR = 0x68;

int16_t AcX, AcY, AcZ;

float pitch, roll;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  byte error = Wire.endTransmission();

  if (error != 0) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }

  Serial.println("MPU6050 Ready");
  delay(1000);
}

void loop() {

  // Read accelerometer data
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  Wire.requestFrom(MPU_ADDR, 6, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();

  // Convert raw data into g
  float ax = AcX / 16384.0;
  float ay = AcY / 16384.0;
  float az = AcZ / 16384.0;

  // Calculate tilt angles
  pitch = atan2(ax, sqrt(ay * ay + az * az))
          * 180.0 / PI;

  roll = atan2(ay, sqrt(ax * ax + az * az))
         * 180.0 / PI;

  // Display results
  Serial.print("Pitch: ");
  Serial.print(pitch, 2);
  Serial.print(" deg");

  Serial.print(" | Roll: ");
  Serial.print(roll, 2);
  Serial.println(" deg");

  delay(200);
}