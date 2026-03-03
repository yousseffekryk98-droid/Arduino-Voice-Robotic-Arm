#include <Servo.h>

/*
 * Simple 3-Servo Robotic Arm
 * Serial Control via USB
 * 
 * Command Format: Pin,Angle
 * Examples: 9,90  -> Move pin 9 to 90 degrees
 *           10,45 -> Move pin 10 to 45 degrees
 */

// Define the 3 servos
Servo s9, s10, s11;

void setup() {
  // Start Serial communication
  Serial.begin(9600);

  // Attach the pins
  s9.attach(9);
  s10.attach(10);
  s11.attach(11);

  // Force them to 0 degrees at the start
  s9.write(0);
  s10.write(0);
  s11.write(0);

  Serial.println("--- 3-Servo System Ready ---");
  Serial.println("Type: Pin,Angle (Example: 11,90)");
}

void loop() {
  if (Serial.available() > 0) {
    // 1. Read the Pin Number
    int pinNum = Serial.parseInt();
    
    // 2. Look for the comma
    if (Serial.read() == ',') {
      
      // 3. Read the Angle
      int angle = Serial.parseInt();

      // 4. Move only the chosen pin
      if (pinNum == 9) {
        s9.write(angle);
        Serial.print("Pin 9 set to "); Serial.println(angle);
      } 
      else if (pinNum == 10) {
        s10.write(angle);
        Serial.print("Pin 10 set to "); Serial.println(angle);
      } 
      else if (pinNum == 11) {
        s11.write(angle);
        Serial.print("Pin 11 set to "); Serial.println(angle);
      } 
      else {
        Serial.println("Invalid Pin! Use 9, 10, or 11.");
      }
    }
    
    // Clear the buffer
    while(Serial.available() > 0) Serial.read();
  }
}
