# Simple 3-Servo Arm

## Overview
Basic 3-servo robotic arm controlled via Serial/USB interface.

## Hardware Requirements
- Arduino board
- 3x Servo Motors
- USB cable for serial connection

## Pin Configuration
```
Servo 1: Pin 9
Servo 2: Pin 10
Servo 3: Pin 11
```

## Serial Communication
- Baud Rate: **9600**
- Format: `Pin,Angle`
- Example: `9,90` (move pin 9 to 90 degrees)

## Usage
1. Open Serial Monitor at 9600 baud
2. Type command in format: `pin,angle`
3. Valid pins: 9, 10, 11
4. Valid angles: 0-180

## Example Commands
```
9,0     -> Move servo on pin 9 to 0°
9,90    -> Move servo on pin 9 to 90°
10,45   -> Move servo on pin 10 to 45°
11,180  -> Move servo on pin 11 to 180°
```

## Libraries Required
- `Servo.h` (built-in)
