# WiFi Robot - Version 1

## Overview
WiFi-controlled mobile robot with DC motors, pump system, flame detection, and distance sensing (HC-SR04).

## Hardware Requirements
- ESP32 Development Board
- 2x DC Motors with H-Bridge driver
- 1x Water Pump with relay
- 2x Flame Sensors (IR)
- 1x HC-SR04 Ultrasonic Distance Sensor
- WiFi Network

## Network Configuration
```
SSID: SwarmRobotics_ECU
Password: ECU@2025
Robot IP: 192.168.1.131
PC IP: 192.168.1.101
Local UDP Port: 5002
Remote UDP Port: 6002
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
```

## UDP Commands
Send via UDP to `192.168.1.131:5002`:

| Command | Action |
|---------|--------|
| `forward` | Robot moves forward |
| `backward` | Robot moves backward |
| `left` | Robot turns left |
| `right` | Robot turns right |
| `stop` | Stop all motors |
| `pump_on` | Activate water pump |
| `pump_off` | Deactivate pump |

## Telemetry
Robot sends distance readings every 100ms to `192.168.1.101:6002`

## Safety Features
- **Automatic Fire Suppression**: If flame is detected, pump activates for 2 seconds
- **Local Flame Detection**: Continuous monitoring via dual flame sensors
- **Distance Measurement**: HC-SR04 for obstacle detection

## Libraries Required
- `WiFi.h` (built-in)
- `WiFiUdp.h` (built-in)

## Motor Speeds
- Speed level: 150 (0-255 PWM)
- Adjustable via `SPEED` constant

## Notes
- Serial baud: 115200
- UDP-based communication (connectionless)
- Flame sensor logic: LOW = fire detected
