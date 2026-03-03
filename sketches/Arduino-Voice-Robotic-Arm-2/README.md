# 6-Servo Robotic Arm with Bluetooth Control

## Overview
This is the main robotic arm implementation with 6 servo motors controlled via Bluetooth (HC-05/HC-06 module).

## Features
- **6 Independent Servos** for multi-DOF manipulation
- **Bluetooth Wireless Control** via HC-05/HC-06
- **Sequence Recording & Playback** - record and repeat arm movements
- **Smooth Motor Control** with configurable speeds
- **Command-based Interface** for easy control

## Hardware Requirements
- Arduino board (tested on ATmega328P)
- 6x Servo Motors
- 1x Bluetooth Module (HC-05 or HC-06)
- Power supply suitable for servos

## Pin Configuration
```
Servo 1: Pin 5
Servo 2: Pin 6
Servo 3: Pin 7
Servo 4: Pin 8
Servo 5: Pin 9
Servo 6: Pin 10
Bluetooth RX: Pin 3
Bluetooth TX: Pin 4
```

## Usage

### Bluetooth Connection
Connect to the Bluetooth module at **38400 baud**

### Command Format
All commands are sent via Bluetooth:

| Command | Description | Example |
|---------|-------------|---------|
| `s1<angle>` | Move Servo 1 | `s190` |
| `s2<angle>` | Move Servo 2 | `s2150` |
| `s3<angle>` | Move Servo 3 | `s335` |
| `s4<angle>` | Move Servo 4 | `s4140` |
| `s5<angle>` | Move Servo 5 | `s585` |
| `s6<angle>` | Move Servo 6 | `s680` |
| `SAVE` | Save current position to sequence | `SAVE` |
| `RUN` | Play back saved sequence | `RUN` |
| `PAUSE` | Pause playback | `PAUSE` |
| `RESET` | Reset sequence memory | `RESET` |
| `ss<speed>` | Set playback speed (ms) | `ss50` |

## Initial Positions (Home)
```
Servo 1: 90°
Servo 2: 150°
Servo 3: 35°
Servo 4: 140°
Servo 5: 85°
Servo 6: 80°
```

## Libraries Required
- `Servo.h` (built-in)
- `SoftwareSerial.h` (built-in)

## Notes
- Sequence memory: Up to 50 positions
- Max angle: 180°
- Min angle: 0°
- Bluetooth baud rate: 38400
