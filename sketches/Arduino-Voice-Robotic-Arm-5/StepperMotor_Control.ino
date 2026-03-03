#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

/*
 * Stepper Motor + Multi-Servo Control
 * Uses PWM servo driver for servo control and direct pins for stepper
 * Requires: Adafruit_PWMServoDriver library
 */

const int stepPin = 2;
const int dirPin = 3;
const int SERVOMIN = 150; 
const int SERVOMAX = 600;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Helper to set angle and PRINT to Serial
void setServo(uint8_t n, int angle) {
  int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);
  pwm.setPWM(n, 0, pulse);
  
  // Print for calibration
  Serial.print("S"); Serial.print(n);
  Serial.print(":"); Serial.print(angle);
  Serial.print(" | ");
}

void moveStepper(int steps, bool clockwise, int speedUs) {
  digitalWrite(dirPin, clockwise ? HIGH : LOW);
  for (int x = 0; x < steps; x++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(speedUs);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(speedUs);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pwm.begin();
  pwm.setPWMFreq(60);

  Serial.println("--- CALIBRATION START ---");
  // Set initial standing position
  setServo(0, 135); 
  setServo(1, 135);
  setServo(2, 90);
  setServo(3, 90);
  setServo(4, 90);
  setServo(5, 10); // Gripper open
  Serial.println("\nShoulders at 135. Ready.");
  delay(3000);
}

void loop() {
  // --- STEP 1: SEQUENCE UP (135 -> 155 -> 165 -> 180) ---
  int shoulderAngles[] = {135, 155, 165, 180};
  
  for (int j = 0; j < 4; j++) {
    int target = shoulderAngles[j];
    Serial.print("MOVING TO PHASE: "); Serial.println(target);
    
    // Move Shoulders (0,1) to the next step in your sequence
    setServo(0, target);
    setServo(1, target);
    
    // Elbows (2,3) stay in half cycle
    setServo(2, 90);
    setServo(3, 90);

    // Servo 4: Twist (Half Cycle move)
    int twist = map(target, 135, 180, 45, 135); 
    setServo(4, twist);

    // Gripper (5): Close slightly as we move
    int grip = map(target, 135, 180, 10, 90);
    setServo(5, grip);
    
    Serial.println(""); // New line for readability
    delay(1000); // Pause at each step so you can see the angle
  }

  // --- STEP 2: ROTATE BASE ---
  Serial.println("BASE ROTATE 180");
  moveStepper(100, true, 2000);
  delay(2000);

  // --- STEP 3: RESET ---
  Serial.println("RESET TO HOME");
  moveStepper(100, false, 2000);
  setup(); // Re-run setup to home everything
}
