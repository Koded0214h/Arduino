#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

// LED Pins
int redLed = 6;
int greenLed = 7;

// Buzzer Pin
int buzzer = 10;

void setup() {
  Serial.begin(9600);

  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 Connection Failed!");
    while (1);
  } else {
    Serial.println("MPU6050 connected!");
  }
}

void loop() {
  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Convert raw accel to float (normalize a bit)
  float axf = ax / 16384.0;  // 1g = 16384 at default sensitivity
  float ayf = ay / 16384.0;
  float azf = az / 16384.0;

  // Calculate angles
  float roll = atan2(ayf, azf) * 180 / PI;
  float pitch = atan2(-axf, sqrt(ayf * ayf + azf * azf)) * 180 / PI;

  Serial.print("Roll: ");
  Serial.print(roll);
  Serial.print("  Pitch: ");
  Serial.println(pitch);

  // Threshold check
  if (abs(roll) < 5 && abs(pitch) < 5) {
    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed, LOW);
    noTone(buzzer);
    Serial.println("FLAT!!");
  } else {
    digitalWrite(greenLed, LOW);
    digitalWrite(redLed, HIGH);
    tone(buzzer, 1000);
    delay(100);
    noTone(buzzer);
    delay(100);
    Serial.println("TILTED!!");
  }

  delay(200); // small delay for serial readability
}
