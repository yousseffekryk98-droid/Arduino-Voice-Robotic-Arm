#include <Arduino.h>
#include <ESP32Servo.h>

/*
 * ESP32 Servo Motor Test
 * Simple sweep test for debugging servo movements
 * Requires: ESP32Servo library
 */

// --- PIN DEFINITION ---
const int servoPin = 15; // GPIO pin connected to the Servo Motor Control wire

// --- INSTANCE ---
Servo myServo;

void setup() {
  Serial.begin(115200);
  // Servo Setup
  myServo.setPeriodHertz(50); // Standard 50Hz for hobby servos
  myServo.attach(servoPin);
  
  // Initial State: Center the servo
  myServo.write(90);
  Serial.println("Servo Motor Test Ready. Centered at 90 degrees.");
}

void loop() {
  // Sweep Right
  myServo.write(45);
  Serial.println("Moving to 45 degrees (Right)");
  delay(1000);

  // Sweep Center
  myServo.write(90);
  Serial.println("Moving to 90 degrees (Center)");
  delay(1000);

  // Sweep Left
  myServo.write(135);
  Serial.println("Moving to 135 degrees (Left)");
  delay(1000);

  // Return to Center
  myServo.write(90);
  delay(1000);
}
