#include <Servo.h>

// Ultrasonic Sensor Pins
const int trigPin = 9;
const int echoPin = 10;
long distance;
int duration;

// Led Pins
const int redLed = 3;
const int yellowLed = 4;
const int greenLed = 5;

// Servo Pin
const int servoPin = 6;
Servo gate;

// Buzzer Pin
const int buzzer = 7;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  gate.attach(servoPin);
  gate.write(0);

  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.034) / 2;

  return distance;
}

void loop() {

  long distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  if(distance > 100) {
    digitalWrite(greenLed, HIGH);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);

    gate.write(90);

    noTone(buzzer);
  } else if(distance > 30 && distance <= 100) {
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, HIGH);
    digitalWrite(redLed, LOW);

    gate.write(45);

    tone(buzzer, 1000); // 1kHz beep
    delay(500);
    noTone(buzzer);
    delay(500);
  } else {
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, HIGH);

    gate.write(90);

    tone(buzzer, 1000);
    delay(100);
    noTone(buzzer);
    delay(100);
  }

}