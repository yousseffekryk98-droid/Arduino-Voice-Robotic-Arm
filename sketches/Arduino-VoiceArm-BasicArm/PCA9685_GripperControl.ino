#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

#define SERVOMIN 120
#define SERVOMAX 600

#define GRIPPER 5  // Gripper channel

int angleToPulse(int angle) {
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Smooth servo movement
void moveServoSmooth(uint8_t channel, int startAngle, int endAngle, int stepDelay = 15) {
  if (startAngle < endAngle) {
    for (int a = startAngle; a <= endAngle; a++) {
      pca.setPWM(channel, 0, angleToPulse(a));
      delay(stepDelay);
    }
  } else {
    for (int a = startAngle; a >= endAngle; a--) {
      pca.setPWM(channel, 0, angleToPulse(a));
      delay(stepDelay);
    }
  }
}

void setup() {
  Serial.begin(9600);
  pca.begin();
  pca.setPWMFreq(50); // 50Hz for MG996R
  delay(1000);
  Serial.println("Gripper Control Ready!");
  Serial.println("Type 'open' or 'close'");
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim(); // remove extra spaces

    if (cmd.equalsIgnoreCase("open")) {
      Serial.println("Opening gripper...");
      moveServoSmooth(GRIPPER, 0, 90, 20); // open
    } 
    else if (cmd.equalsIgnoreCase("close")) {
      Serial.println("Closing gripper...");
      moveServoSmooth(GRIPPER, 90, 0, 20); // close
    } 
    else {
      Serial.println("Invalid command! Type 'open' or 'close'");
    }
  }
}
