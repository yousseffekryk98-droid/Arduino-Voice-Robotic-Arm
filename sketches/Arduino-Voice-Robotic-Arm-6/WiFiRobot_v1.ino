#include <WiFi.h>
#include <WiFiUdp.h>

/*
 * WiFi-Controlled Robot - Version 1
 * ESP32 with DC Motors, Pump, Flame Sensors, and Distance Sensor
 * Communication via UDP
 */

// ================= NETWORK CONFIG =================
const char* ssid     = "SwarmRobotics_ECU";
const char* password = "ECU@2025";

// Static IP for Car 1
IPAddress local_IP(192, 168, 1, 131);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

const int localUdpPort = 5002;
const char* pcIp       = "192.168.1.101"; 
const int remoteUdpPort = 6002;

WiFiUDP udp;
char packetBuffer[255];

// ================= HARDWARE PINS (From car1.txt) =================
const int motorAIn1 = 25;   
const int motorAIn2 = 26;   
const int motorBIn3 = 14;   
const int motorBIn4 = 13;   
const int motorAEnable = 27;  
const int motorBEnable = 16;  

const int pumpPin = 4;
const int flameSensor1 = 32;
const int flameSensor2 = 33;
const int trigPin = 18;       
const int echoPin = 19; 

const int SPEED = 150;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // Pins
  pinMode(motorAIn1, OUTPUT); pinMode(motorAIn2, OUTPUT);
  pinMode(motorBIn3, OUTPUT); pinMode(motorBIn4, OUTPUT);
  pinMode(motorAEnable, OUTPUT); pinMode(motorBEnable, OUTPUT);
  
  pinMode(pumpPin, OUTPUT); digitalWrite(pumpPin, LOW);
  pinMode(flameSensor1, INPUT_PULLUP);
  pinMode(flameSensor2, INPUT_PULLUP);
  pinMode(trigPin, OUTPUT); pinMode(echoPin, INPUT);

  // WiFi
  if (!WiFi.config(local_IP, gateway, subnet)) Serial.println("Config Failed");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); }
  
  udp.begin(localUdpPort);
}

// ================= FUNCTIONS =================
void moveForward() {
  digitalWrite(motorAIn1, HIGH); digitalWrite(motorAIn2, LOW);
  digitalWrite(motorBIn3, HIGH); digitalWrite(motorBIn4, LOW);
  analogWrite(motorAEnable, SPEED); analogWrite(motorBEnable, SPEED);
}

void moveBackward() {
  digitalWrite(motorAIn1, LOW); digitalWrite(motorAIn2, HIGH);
  digitalWrite(motorBIn3, LOW); digitalWrite(motorBIn4, HIGH);
  analogWrite(motorAEnable, SPEED); analogWrite(motorBEnable, SPEED);
}

void turnLeft() {
  digitalWrite(motorAIn1, LOW); digitalWrite(motorAIn2, HIGH); 
  digitalWrite(motorBIn3, HIGH); digitalWrite(motorBIn4, LOW); 
  analogWrite(motorAEnable, SPEED); analogWrite(motorBEnable, SPEED);
}

void turnRight() {
  digitalWrite(motorAIn1, HIGH); digitalWrite(motorAIn2, LOW); 
  digitalWrite(motorBIn3, LOW); digitalWrite(motorBIn4, HIGH); 
  analogWrite(motorAEnable, SPEED); analogWrite(motorBEnable, SPEED);
}

void stopMotors() {
  analogWrite(motorAEnable, 0); analogWrite(motorBEnable, 0);
}

void startPump() { digitalWrite(pumpPin, HIGH); }
void stopPump() { digitalWrite(pumpPin, LOW); }

float getDistance() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long d = pulseIn(echoPin, HIGH, 30000);
  return (d == 0) ? 999.0 : d * 0.034 / 2;
}

// ================= LOOP =================
void loop() {
  // SAFETY: Local Flame Check
  if (digitalRead(flameSensor1) == LOW || digitalRead(flameSensor2) == LOW) {
    stopMotors();
    startPump();
    delay(2000); // Spray for 2s
    stopPump();
  }

  // UDP Commands
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(packetBuffer, 255);
    if (len > 0) packetBuffer[len] = 0;
    String cmd = String(packetBuffer);
    cmd.trim();

    if (cmd == "forward") moveForward();
    else if (cmd == "backward") moveBackward();
    else if (cmd == "left") turnLeft();
    else if (cmd == "right") turnRight();
    else if (cmd == "stop") stopMotors();
    else if (cmd == "pump_on") startPump();
    else if (cmd == "pump_off") stopPump();
  }

  // Telemetry
  static unsigned long lastTime = 0;
  if (millis() - lastTime > 100) {
    udp.beginPacket(pcIp, remoteUdpPort);
    udp.print(getDistance());
    udp.endPacket();
    lastTime = millis();
  }
}
