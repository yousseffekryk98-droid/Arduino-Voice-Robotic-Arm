#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"
#include <Servo.h>

/*
 * 6-DOF Robotic Arm with Voice Control (V3)
 * Main stable version - Voice-activated servo control
 * 
 * Features:
 *   - Voice training (7 commands)
 *   - Voice recognition
 *   - 6 Independent servo motors
 *   - Coordinated arm movements
 */

// ================= VOICE MODULE CONFIG =================
// TX to Pin 2, RX to Pin 3
VR myVR(2, 3); 
uint8_t buf[64];

// ================= SERVO CONFIGURATION =================
Servo base1, base2, elbow, wrist, twist, gripper;

// ================= VOICE COMMANDS =================
// Index 0: OPEN (gripper full open)
// Index 1: CLOSE (gripper closed)
// Index 2: LEFT (base rotates left)
// Index 3: RIGHT (base rotates right)
// Index 4: PICK (complete pick-and-place sequence)
// Index 5: HOME (return to home position)
// Index 6: RELAX (relaxed position)

void setup() {
  myVR.begin(9600);
  Serial.begin(115200);

  // ================= SERVO ATTACHMENT =================
  base1.attach(5);      // Base servo 1 (left/right rotation)
  base2.attach(6);      // Base servo 2 (synchronized with base1)
  elbow.attach(9);      // Elbow joint
  wrist.attach(10);     // Wrist rotation
  twist.attach(A0);     // Twist/roll motion
  gripper.attach(A1);   // Gripper control

  delay(2000);
  
  // ================= VOICE MODULE INITIALIZATION =================
  if(myVR.clear() == 0) {
    Serial.println("========================================");
    Serial.println("VOICE MODULE FOUND - READY FOR TRAINING!");
    Serial.println("Type 0-6 to train commands:");
    Serial.println("0=OPEN, 1=CLOSE, 2=LEFT, 3=RIGHT");
    Serial.println("4=PICK, 5=HOME, 6=RELAX");
    Serial.println("========================================");
  } else {
    Serial.println("ERROR: MODULE NOT RESPONDING - CHECK WIRES");
    while(1);  // Halt if module not found
  }
  
  // Load all 7 trained commands
  for(int i = 0; i < 7; i++) {
    myVR.load((uint8_t)i);
  }
  
  Serial.println("SYSTEM READY - Listening for voice commands...");
}

void loop() {
  // ================= VOICE TRAINING SECTION =================
  // Type 0, 1, 2, 3, 4, 5, or 6 via Serial Monitor to train
  if (Serial.available()) {
    char c = Serial.read();
    int index = c - '0';
    
    if (index >= 0 && index <= 6) {
      Serial.print(">>> Speak NOW for Index: "); 
      Serial.println(index);
      
      // Module will blink LED when ready to listen
      if (myVR.train(index) >= 0) {
        Serial.print("SUCCESS: Command ");
        Serial.print(index);
        Serial.println(" saved!");
        myVR.load(index);  // Reload the trained command
      } else {
        Serial.println("ERROR: Training failed. Check microphone and connections.");
      }
    }
  }

  // ================= VOICE RECOGNITION SECTION =================
  int ret = myVR.recognize(buf, 50);
  
  if(ret > 0) {
    Serial.print(">>> RECOGNIZED: Command ");
    Serial.println(buf[1]);
    
    // Execute action based on recognized command
    switch(buf[1]) {
      
      case 0:  // OPEN: Full gripper open
        gripper.write(180);
        Serial.println("ACTION: Gripper OPEN");
        break;
        
      case 1:  // CLOSE: Full gripper close (35° safety limit)
        gripper.write(35);
        Serial.println("ACTION: Gripper CLOSED");
        break;
        
      case 2:  // LEFT: Rotate base left
        base1.write(150);
        base2.write(150);
        Serial.println("ACTION: Base LEFT");
        break;
        
      case 3:  // RIGHT: Rotate base right
        base1.write(30);
        base2.write(30);
        Serial.println("ACTION: Base RIGHT");
        break;
        
      case 4:  // PICK: Coordinated pick sequence
        Serial.println("ACTION: PICK sequence started");
        gripper.write(180);  // Open gripper
        delay(500);
        elbow.write(60);     // Bend down
        delay(500);
        gripper.write(35);   // Close on object (35° safe limit)
        delay(500);
        elbow.write(120);    // Lift up
        Serial.println("ACTION: PICK sequence complete");
        break;
        
      case 5:  // HOME: Return to home position
        base1.write(90);
        base2.write(90);
        elbow.write(110);
        wrist.write(90);
        twist.write(90);
        Serial.println("ACTION: Returned to HOME position");
        break;
        
      case 6:  // RELAX: Relaxed safe position
        base1.write(90);
        gripper.write(180);  // Open gripper for safety
        Serial.println("ACTION: RELAX position");
        break;
        
      default:
        Serial.println("ERROR: Unknown command");
        break;
    }
  }
}
