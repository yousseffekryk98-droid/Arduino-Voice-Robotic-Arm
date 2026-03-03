# ESP32 Servo Test

## Overview
Simple servo motor test sketch for ESP32 boards. Useful for debugging and calibrating servo motors on ESP32 platforms.

## Hardware Requirements
- ESP32 Development Board
- 1x Servo Motor
- USB cable

## Pin Configuration
```
Servo Motor: GPIO 15
```

## Serial Communication
- Baud Rate: **115200**
- Output messages for debugging

## Functionality
The sketch performs a continuous sweep pattern:
1. Move servo to 45° (Right)
2. Move servo to 90° (Center)
3. Move servo to 135° (Left)
4. Return to 90° (Center)
5. Repeat

## Libraries Required
- `Arduino.h` (built-in)
- `ESP32Servo.h` (install: ESP32Servo by Kevin Harrington)

## Installation
```cpp
// In Arduino IDE:
// Sketch -> Include Library -> Manage Libraries
// Search for "ESP32Servo" and install
```

## Notes
- Servo frequency: 50 Hz (standard for hobby servos)
- Delay between positions: 1 second
- Good for calibration and testing servo responsiveness
