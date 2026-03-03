/*
 * VOICE CONTROLLED ROBOTIC ARM WITH STEPPER GRIPPER
 * Optimized for Arduino Uno memory constraints
 * 
 * Connections:
 * - VR Module: RX->Pin2, TX->Pin3
 * - PCA9685: SDA->A4, SCL->A5  
 * - Stepper: IN1->8, IN2->9, IN3->10, IN4->11
 */

#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Stepper.h>

// ========== CONFIGURATION ==========
// Voice Recognition
VR myVR(2, 3);  // RX->2, TX->3

// PCA9685 Servo Driver
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

// Servo parameters
#define SERVOMIN 120
#define SERVOMAX 600

// Servo pins on PCA9685
#define SHOULDER_0 6
#define SHOULDER_1 7
#define ELBOW      2

// Stepper motor
#define STEPS_PER_REV 200
Stepper gripperStepper(STEPS_PER_REV, 8, 9, 10, 11);

// Voice command IDs (train these)
#define CMD_START  0  // Say "start" for full sequence
#define CMD_OPEN   1  // Say "open" to open gripper
#define CMD_CLOSE  2  // Say "close" to close gripper

// Gripper parameters
#define OPEN_STEPS  100   // Adjust for your mechanism
#define CLOSE_STEPS 100
bool gripperOpen = false;

// ========== SERVO FUNCTIONS ==========
int angleToPulse(int angle) {
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Smooth servo movement
void moveArm(int s0Start, int s0End, int s1Start, int s1End, int elbowStart, int elbowEnd, int delayMs=10) {
  int steps = max(abs(s0End-s0Start), max(abs(s1End-s1Start), abs(elbowEnd-elbowStart)));
  
  for(int i=0; i<=steps; i++) {
    int a0 = s0Start + ((s0End - s0Start) * i) / steps;
    int a1 = s1Start + ((s1End - s1Start) * i) / steps;
    int aE = elbowStart + ((elbowEnd - elbowStart) * i) / steps;

    pca.setPWM(SHOULDER_0, 0, angleToPulse(a0));
    pca.setPWM(SHOULDER_1, 0, angleToPulse(a1));
    pca.setPWM(ELBOW, 0, angleToPulse(aE));
    delay(delayMs);
  }
}

// ========== GRIPPER FUNCTIONS ==========
void openGripper() {
  if (!gripperOpen) {
    Serial.println("Gripper: OPEN");
    gripperStepper.step(OPEN_STEPS);
    gripperOpen = true;
  }
}

void closeGripper() {
  if (gripperOpen) {
    Serial.println("Gripper: CLOSE");
    gripperStepper.step(-CLOSE_STEPS);
    gripperOpen = false;
  }
}

// ========== ARM MOVEMENT FUNCTIONS ==========
void moveToPickPosition() {
  Serial.println("Moving to PICK position");
  moveArm(135, 45, 135, 180, 135, 90, 10);
}

void moveToHomePosition() {
  Serial.println("Moving to HOME position");
  moveArm(45, 135, 180, 135, 90, 135, 10);
}

void moveToLiftPosition() {
  Serial.println("Moving to LIFT position");
  moveArm(45, 90, 180, 150, 90, 110, 10);
}

// ========== MAIN SEQUENCES ==========
void pickAndPlaceSequence() {
  Serial.println("=== STARTING PICK & PLACE ===");
  
  // 1. Start with open gripper
  openGripper();
  delay(500);
  
  // 2. Move to pick position
  moveToPickPosition();
  delay(1000);
  
  // 3. Close gripper (grab object)
  closeGripper();
  delay(500);
  
  // 4. Lift object
  moveToLiftPosition();
  delay(1000);
  
  // 5. Move to home (drop position)
  moveToHomePosition();
  delay(1000);
  
  // 6. Open gripper (release object)
  openGripper();
  delay(500);
  
  Serial.println("=== SEQUENCE COMPLETE ===");
}

// ========== VOICE COMMAND HANDLER ==========
void processVoiceCommand(uint8_t cmd) {
  switch(cmd) {
    case CMD_START:
      Serial.println("Voice: START");
      pickAndPlaceSequence();
      break;
      
    case CMD_OPEN:
      Serial.println("Voice: OPEN");
      openGripper();
      break;
      
    case CMD_CLOSE:
      Serial.println("Voice: CLOSE");
      closeGripper();
      break;
      
    default:
      Serial.print("Unknown command: ");
      Serial.println(cmd);
      break;
  }
}

// ========== SETUP ==========
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("=== ROBOTIC ARM INIT ===");
  
  // Initialize PCA9685
  pca.begin();
  pca.setPWMFreq(50);
  delay(500);
  
  // Initialize stepper
  gripperStepper.setSpeed(60);  // RPM
  
  // Initialize voice module
  myVR.begin(9600);
  delay(500);
  myVR.clear();
  
  // Start with open gripper
  openGripper();
  
  Serial.println("Ready! Commands to train:");
  Serial.println("  0: 'start' - Full sequence");
  Serial.println("  1: 'open'  - Open gripper");
  Serial.println("  2: 'close' - Close gripper");
  Serial.println("\nType 'train 0 1 2' in Serial Monitor");
  Serial.println("=============================\n");
}

// ========== MAIN LOOP ==========
void loop() {
  // Buffer for voice recognition (reduced size)
  uint8_t voiceBuffer[32];
  
  // Check for voice commands
  int ret = myVR.recognize(voiceBuffer, 32);
  if (ret > 0) {
    processVoiceCommand(voiceBuffer[1]);
  }
  
  // Simple serial commands for training
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    if (cmd == "train 0 1 2") {
      Serial.println("Training voice commands...");
      uint8_t records[3] = {0, 1, 2};
      
      if (myVR.train(records, 3, voiceBuffer) >= 0) {
        Serial.println("Training successful!");
        Serial.println("Speak: 1. 'start'  2. 'open'  3. 'close'");
      }
    }
    else if (cmd == "load 0 1 2") {
      Serial.println("Loading commands...");
      uint8_t records[3] = {0, 1, 2};
      
      if (myVR.load(records, 3) >= 0) {
        Serial.println("Commands loaded! Say 'start' to begin.");
      }
    }
    else if (cmd == "clear") {
      myVR.clear();
      Serial.println("Commands cleared.");
    }
    else if (cmd == "test") {
      Serial.println("Testing...");
      openGripper();
      delay(1000);
      moveToPickPosition();
      delay(1000);
      moveToHomePosition();
    }
    else if (cmd == "help") {
      Serial.println("\nCommands:");
      Serial.println("  train 0 1 2  - Train voice commands");
      Serial.println("  load 0 1 2   - Load commands");
      Serial.println("  clear        - Clear commands");
      Serial.println("  test         - Test movement");
      Serial.println("  help         - Show this help");
    }
  }
  
  delay(10);
}
