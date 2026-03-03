#include <SoftwareSerial.h>
#include <Servo.h>

/*
 * 6-Servo Robotic Arm with Bluetooth Control
 * Controlled via Bluetooth Module (HC-05 or HC-06)
 * 
 * Command Format:
 *   s1<angle> - Move Servo 1  (e.g., s1 90)
 *   s2<angle> - Move Servo 2
 *   s3<angle> - Move Servo 3
 *   s4<angle> - Move Servo 4
 *   s5<angle> - Move Servo 5
 *   s6<angle> - Move Servo 6
 *   SAVE      - Save current position to sequence
 *   RUN       - Play back saved sequence
 *   PAUSE     - Pause sequence playback
 *   RESET     - Reset sequence
 *   ss<speed> - Set playback speed (milliseconds)
 */

Servo servo01;
Servo servo02;
Servo servo03;
Servo servo04;
Servo servo05;
Servo servo06;

// Bluetooth TX -> Pin 3, Bluetooth RX -> Pin 4
SoftwareSerial Bluetooth(3, 4); 

int servo1Pos, servo2Pos, servo3Pos, servo4Pos, servo5Pos, servo6Pos; 
int servo1PPos, servo2PPos, servo3PPos, servo4PPos, servo5PPos, servo6PPos; 
int servo01SP[50], servo02SP[50], servo03SP[50], servo04SP[50], servo05SP[50], servo06SP[50]; 

int speedDelay = 20;
int stepIndex = 0; // Renamed to avoid system conflicts
String dataIn = "";

void setup() {
  servo01.attach(5);
  servo02.attach(6);
  servo03.attach(7);
  servo04.attach(8);
  servo05.attach(9);
  servo06.attach(10);
  
  Bluetooth.begin(38400); 
  Bluetooth.setTimeout(1);
  delay(20);

  // Initial position
  servo1PPos = 90;  servo01.write(servo1PPos);
  servo2PPos = 150; servo02.write(servo2PPos);
  servo3PPos = 35;  servo03.write(servo3PPos);
  servo4PPos = 140; servo04.write(servo4PPos);
  servo5PPos = 85;  servo05.write(servo5PPos);
  servo6PPos = 80;  servo06.write(servo6PPos);
}

void loop() {
  if (Bluetooth.available() > 0) {
    dataIn = Bluetooth.readString();
    
    // Move Servo 1
    if (dataIn.startsWith("s1")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo01, target, servo1PPos, 20);
      servo1PPos = target;
    }
    // Move Servo 2
    if (dataIn.startsWith("s2")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo02, target, servo2PPos, 50);
      servo2PPos = target;
    }
    // Move Servo 3
    if (dataIn.startsWith("s3")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo03, target, servo3PPos, 30);
      servo3PPos = target;
    }
    // Move Servo 4
    if (dataIn.startsWith("s4")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo04, target, servo4PPos, 30);
      servo4PPos = target;
    }
    // Move Servo 5
    if (dataIn.startsWith("s5")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo05, target, servo5PPos, 30);
      servo5PPos = target;
    }
    // Move Servo 6
    if (dataIn.startsWith("s6")) {
      int target = dataIn.substring(2).toInt();
      moveServo(servo06, target, servo6PPos, 30);
      servo6PPos = target;
    }

    if (dataIn.startsWith("SAVE")) {
      if(stepIndex < 50) {
        servo01SP[stepIndex] = servo1PPos;
        servo02SP[stepIndex] = servo2PPos;
        servo03SP[stepIndex] = servo3PPos;
        servo04SP[stepIndex] = servo4PPos;
        servo05SP[stepIndex] = servo5PPos;
        servo06SP[stepIndex] = servo6PPos;
        stepIndex++;
      }
    }

    if (dataIn.startsWith("RUN")) {
      runservo();
    }

    if (dataIn == "RESET") {
      stepIndex = 0;
    }
  }
}

// Function for smooth movement
void moveServo(Servo &s, int targetPos, int currentPos, int speed) {
  if (currentPos > targetPos) {
    for (int j = currentPos; j >= targetPos; j--) {
      s.write(j);
      delay(speed);
    }
  } else {
    for (int j = currentPos; j <= targetPos; j++) {
      s.write(j);
      delay(speed);
    }
  }
}

void runservo() {
  while (dataIn != "RESET") {
    for (int i = 0; i <= stepIndex - 2; i++) {
      if (Bluetooth.available() > 0) {
        dataIn = Bluetooth.readString();
        if (dataIn == "PAUSE") {
          while (dataIn != "RUN") {
            if (Bluetooth.available() > 0) {
              dataIn = Bluetooth.readString();
              if (dataIn == "RESET") return;
            }
          }
        }
        if (dataIn.startsWith("ss")) {
          speedDelay = dataIn.substring(2).toInt();
        }
      }

      moveServo(servo01, servo01SP[i+1], servo01SP[i], speedDelay);
      moveServo(servo02, servo02SP[i+1], servo02SP[i], speedDelay);
      moveServo(servo03, servo03SP[i+1], servo03SP[i], speedDelay);
      moveServo(servo04, servo04SP[i+1], servo04SP[i], speedDelay);
      moveServo(servo05, servo05SP[i+1], servo05SP[i], speedDelay);
      moveServo(servo06, servo06SP[i+1], servo06SP[i], speedDelay);
    }
  }
}
