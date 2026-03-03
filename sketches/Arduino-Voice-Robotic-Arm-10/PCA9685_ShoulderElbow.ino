#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

#define SERVOMIN 120
#define SERVOMAX 600

#define SHOULDER_0 6
#define SHOULDER_1 7
#define ELBOW      2

int angleToPulse(int angle){
  return map(angle,0,180,SERVOMIN,SERVOMAX);
}

// Synchronized movement for Shoulders and Elbow
void moveShoulderElbow(int s0Start, int s0End, int s1Start, int s1End, int elbowStart, int elbowEnd, int stepDelay=5){
  int maxSteps = max(abs(s0End-s0Start), max(abs(s1End-s1Start), abs(elbowEnd-elbowStart)));
  for(int i=0;i<=maxSteps;i++){
    int angle0 = s0Start + ((s0End - s0Start)*i)/maxSteps;
    int angle1 = s1Start + ((s1End - s1Start)*i)/maxSteps;
    int angleElbow = elbowStart + ((elbowEnd - elbowStart)*i)/maxSteps;

    pca.setPWM(SHOULDER_0,0,angleToPulse(angle0));
    pca.setPWM(SHOULDER_1,0,angleToPulse(angle1));
    pca.setPWM(ELBOW,0,angleToPulse(angleElbow));
    delay(stepDelay);
  }
}

void setup(){
  Serial.begin(9600);
  pca.begin();
  pca.setPWMFreq(50);
  delay(1000);

  Serial.println("Testing Shoulder + Elbow together!");
}

void loop(){
  // Move to new position
  moveShoulderElbow(135,45,135,180,135,90,5);
  delay(2000);
  
  // Return to default position
  moveShoulderElbow(45,135,180,135,90,135,5);
  delay(2000);
}
