# WiFi Robot - Version 2 (Enhanced)

## Overview
Enhanced WiFi-controlled robot with scanning servo for reconnaissance and three operational modes.

## Hardware Requirements
- ESP32 Development Board
- 2x DC Motors with H-Bridge driver
- 1x Water Pump with relay
- 2x Flame Sensors (IR)
- 1x HC-SR04 Ultrasonic Distance Sensor
- 1x Servo Motor for scanning
- WiFi Network

## Network Configuration
```
SSID: SwarmRobotics_ECU
Password: ECU@2025
Robot IP: 192.168.1.113
PC IP: 192.168.1.100
Local UDP Port: 5003
Remote UDP Port: 6003
```

## Pin Configuration
```
Motor A Forward: GPIO 25
Motor A Backward: GPIO 26
Motor B Forward: GPIO 14
Motor B Backward: GPIO 13
Motor A PWM: GPIO 27
Motor B PWM: GPIO 16
Pump Control: GPIO 4
Flame Sensor 1: GPIO 32 (INPUT_PULLUP)
Flame Sensor 2: GPIO 33 (INPUT_PULLUP)
Distance Trigger: GPIO 18
Distance Echo: GPIO 19
Servo (Scanner): GPIO 15
```

## Operating Modes

### MODE_HOLD (0)
- Motors disabled
- Servo returns to center (90°)
- Read-only mode

### MODE_MANUAL (1)
- Responds to movement commands
- Servo returns to center
- Direct control

### MODE_AUTO (1)
- Servo sweeps continuously
- Responds to movement commands
- Useful for autonomous navigation

## UDP Commands
Send via UDP to `192.168.1.113:5003`:

| Command | Action |
|---------|--------|
| `mode_hold` | Enter HOLD mode |
| `mode_manual` | Enter MANUAL mode |
| `mode_auto` | Enter AUTO mode |
| `forward` | Robot moves forward (if not HOLD) |
| `backward` | Robot moves backward (if not HOLD) |
| `left` | Robot turns left (if not HOLD) |
| `right` | Robot turns right (if not HOLD) |
| `stop` | Stop all motors (if not HOLD) |
| `pump_on` | Activate water pump |
| `pump_off` | Deactivate pump |
| `scan` | Perform 3-point distance scan |

## Scan Data Format
Response from `scan` command:
```
L:<distance>,C:<distance>,R:<distance>
```
- L: Left position (150°)
- C: Center position (90°)
- R: Right position (30°)

## Telemetry
Robot sends distance readings every 100ms to `192.168.1.100:6003`

## Servo Sweep Pattern (AUTO mode)
- Range: 30° to 150°
- Speed: 2° per 20ms
- Center: 90°

## Safety Features
- **Automatic Fire Suppression**: 2-second spray when flame detected
- **Mode-based control**: Can restrict motor commands in HOLD mode
- **Servo autonomy**: Auto-scan in AUTO mode

## Libraries Required
- `WiFi.h` (built-in)
- `WiFiUdp.h` (built-in)
- `ESP32Servo.h` (install: ESP32Servo by Kevin Harrington)

## Motor Speeds
- Speed level: 150 (0-255 PWM)
- Adjustable via `SPEED` constant

## Notes
- Serial baud: 115200
- UDP-based communication
- Flame sensor logic: LOW = fire detected
- Servo sweeps only in AUTO mode
