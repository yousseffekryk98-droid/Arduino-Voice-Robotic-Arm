#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"
#include <Servo.h>

// TX to Pin 2, RX to Pin 3
VR myVR(2,3); 
uint8_t buf[64];

Servo base1, base2, elbow, wrist, twist, gripper;

void setup() {
  myVR.begin(9600);
  Serial.begin(115200);

  // Attach servos
  base1.attach(5);
  base2.attach(6);
  elbow.attach(9);
  wrist.attach(10);
  twist.attach(A0);   
  gripper.attach(A1); 

  // Wake up signal
  delay(2000);
  if(myVR.clear() == 0) {
    Serial.println("VOICE MODULE FOUND!");
  } else {
    Serial.println("MODULE NOT RESPONDING - CHECK WIRES");
  }
  
  // Load 7 commands
  for(int i=0; i<7; i++) {
    myVR.load((uint8_t)i);
  }
}

void loop() {
  // --- TRAINING (Type 0, 1, 2, 3, 4, 5, 6) ---
  if (Serial.available()) {
    char c = Serial.read();
    int index = c - '0';
    if (index >= 0 && index <= 6) {
      Serial.print("Speak NOW for Index: "); Serial.println(index);
      // The module should blink now!
      if (myVR.train(index) >= 0) {
        Serial.println("SUCCESS: Saved!");
        myVR.load(index); 
      } else {
        Serial.println("ERROR: Training failed. Check Mic and Wires.");
      }
    }
  }

  // --- RECOGNITION ---
  int ret = myVR.recognize(buf, 50);
  if(ret > 0) {
    switch(buf[1]) {
      case 0: gripper.write(180); break; // OPEN
      case 1: gripper.write(35); break;  // CLOSE
      case 2: base1.write(150); base2.write(150); break; // LEFT
      case 3: base1.write(30); base2.write(30); break;   // RIGHT
      case 4: // PICK
        gripper.write(180); delay(500);
        elbow.write(60);    delay(500);
        gripper.write(35);   delay(500);
        elbow.write(120);   break;
      case 5: // HOME
        base1.write(90); base2.write(90); elbow.write(110);
        wrist.write(90); twist.write(90); break;
      case 6: // RELAX
        base1.write(90); gripper.write(180); break;
    }
  }
}
