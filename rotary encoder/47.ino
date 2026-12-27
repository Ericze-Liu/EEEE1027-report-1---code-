#include <Arduino.h>

// Rotary Encoder
const int encoderPin = 2;

// Wheel parameters
const float wheelDiameter = 6.5; 
const float wheelCircumference = PI * wheelDiameter;

// Example: pulses per wheel revolution
const int PPR = 20;

// Pulse counter
volatile unsigned long pulseCount = 0;

void countPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(9600);

  pinMode(encoderPin, INPUT_PULLUP);

  // Detect encoder pulses
  attachInterrupt(
    digitalPinToInterrupt(encoderPin),
    countPulse,
    RISING
  );

  Serial.println("Rotary Encoder Ready");
}

void loop() {

  unsigned long pulses;

  // Safely read pulse count
  noInterrupts();
  pulses = pulseCount;
  interrupts();

  // Calculate distance
  float distance =
    (float)pulses / PPR * wheelCircumference;

  Serial.print("Pulses: ");
  Serial.print(pulses);

  Serial.print(" | Distance: ");
  Serial.print(distance, 2);
  Serial.println(" cm");

  delay(200);
}