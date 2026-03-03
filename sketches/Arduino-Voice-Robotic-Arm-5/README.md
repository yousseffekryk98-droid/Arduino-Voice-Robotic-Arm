# Stepper Motor + PWM Servo Control

## Overview
Advanced control sketch combining stepper motor control with PWM-based servo management using I2C servo driver.

## Hardware Requirements
- Arduino/ESP32 board
- 1x Stepper Motor with driver
- 1x PCA9685 PWM Servo Driver (I2C address: 0x40)
- Up to 6 servo motors

## Pin Configuration
```
Stepper Step Pin: Pin 2
Stepper Dir Pin: Pin 3
PWM Driver: I2C Address 0x40
```

## Servo Channels
```
Channel 0: Shoulder 1 (initial: 135°)
Channel 1: Shoulder 2 (initial: 135°)
Channel 2: Elbow 1 (initial: 90°)
Channel 3: Elbow 2 (initial: 90°)
Channel 4: Twist (initial: 90°)
Channel 5: Gripper (initial: 10°)
```

## Functionality
The sketch performs a sequence:
1. **Phase 1-4**: Move shoulders through positions (135° -> 180°)
2. **Phase 2**: Rotate stepper motor 180° clockwise
3. **Phase 3**: Return to home position

## Libraries Required
- `Wire.h` (built-in)
- `Adafruit_PWMServoDriver.h` (install: Adafruit PWM Servo Driver)

## Installation
```cpp
// In Arduino IDE:
// Sketch -> Include Library -> Manage Libraries
// Search for "Adafruit PWM Servo Driver" and install
```

## Important Parameters
```
SERVOMIN = 150  // Min PWM value (0°)
SERVOMAX = 600  // Max PWM value (180°)
PWM Frequency = 60 Hz
Serial Baud = 9600
```

## Serial Output
The sketch prints servo angles to Serial for debugging and calibration.

## Notes
- PWM driver I2C address: 0x40 (adjustable via solder bridges)
- Stepper direction: Pin 3 (HIGH = clockwise, LOW = counter-clockwise)
- Stepper pulse control: Pin 2
- All movements are sequenced automatically
