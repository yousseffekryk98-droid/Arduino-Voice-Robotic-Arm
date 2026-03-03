#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"
#include <Servo.h>

VR myVR(2,3); // RX, TX
uint8_t buf[64];

Servo base1, base2, elbow, wrist, twist, gripper;

void setup() {
  myVR.begin(9600);
  Serial.begin(115200);

  // Attach servos to the pin layout
  base1.attach(5);
  base2.attach(6);
  elbow.attach(9);
  wrist.attach(10);
  twist.attach(A0);   // Using Analog pin as Digital
  gripper.attach(A1); // Using Analog pin as Digital

  if(myVR.clear() == 0) Serial.println("VR Cleared");
  
  // Load your 7 trained commands
  for(int i=0; i<7; i++) {
    if(myVR.load((uint8_t)i) >= 0) {
      Serial.print("Command "); Serial.print(i); Serial.println(" loaded");
    }
  }
}

void loop() {
  int ret = myVR.recognize(buf, 50);
  
  if(ret > 0) {
    // THIS LINE IS THE KEY: It tells you which command was heard
    Serial.print("Heard Command Index: ");
    Serial.println(buf[1]); 

    switch(buf[1]) {
      case 0: // "OPEN"
        gripper.write(180); break;
      case 1: // "CLOSE"
        gripper.write(35); break;
      case 2: // "LEFT"
        base1.write(150); base2.write(150); break;
      case 3: // "RIGHT"
        base1.write(30); base2.write(30); break;
      case 4: // "PICK" 
        gripper.write(180); delay(500);
        elbow.write(60); delay(500);
        gripper.write(35); delay(500);
        elbow.write(120); break;
      case 5: // "HOME"
        base1.write(90); base2.write(90); elbow.write(110);
        wrist.write(90); twist.write(90); break;
      case 6: // "RELAX"
        base1.write(90); gripper.write(180); break;
    }
  }
}
