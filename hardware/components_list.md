# Hardware Documentation

## Components Overview

### Essential Components for Each Project

#### Project 01: 6-Servo Robotic Arm with Bluetooth

**Microcontroller:**
- Arduino Uno / Arduino Pro Mini / Nano

**Servos:**
- 6x MG90S (or SG90) Servo Motors
- 9g micro servos recommended
- Operating voltage: 4.8-6V
- Torque: ~4.8kg/cm for MG90S

**Wireless Module:**
- HC-05 Bluetooth Module
- Operating voltage: 3.3-5V
- Baud rate: 38400 (firmware dependent)

**Power Supply:**
- 5V regulated supply for servos
- Separate 5V supply for Bluetooth module (can share with Arduino)
- Total current: ~2-3A (all servos stalled)

**Miscellaneous:**
- Breadboard
- Jumper wires
- 100µF capacitor (for servo power smoothing)

#### Project 02: 3-Servo Arm

**Microcontroller:**
- Any Arduino board

**Servos:**
- 3x SG90 / MG90S

**Requirements:** Power supply, connected via USB

#### Project 03: Servo Test (ESP32)

**Microcontroller:**
- ESP32 Development Board

**Servos:**
- 1x SG90 / MG90S

**USB Cable:** Micro-USB for programming and power

#### Project 04: Stepper + Servo Control

**Microcontroller:**
- Arduino Uno/Nano

**Stepper Motor:**
- NEMA 17 stepper motor or similar
- Driver: DRV8825 or A4988

**Servo Driver:**
- PCA9685 PWM Servo Driver Board
- I2C Address: 0x40
- Can drive 16 servo channels simultaneously

**Servos:**
- Up to 6x Servo Motors (for this implementation)

**I2C Connection:**
- SDA: Analog Pin 4 (Arduino)
- SCL: Analog Pin 5 (Arduino)

#### Project 05: WiFi Robot

**Microcontroller:**
- ESP32 Development Board

**Motors:**
- 2x DC Motors (3-6V, 0.5-2A each)
- Motor Driver: L298N or similar 2-channel H-bridge

**Sensors:**
- HC-SR04 Ultrasonic Distance Sensor
- 2x IR Flame Sensors (analog type)

**Actuators:**
- 1x DC Water Pump with relay module (for v2: + 1x servo for scanning)

**Power:**
- 12V battery for motors
- 5V regulator for ESP32 and sensors

## Pinout Reference

### Project 01: 6-Servo Arm
```
Arduino Pin 5  -> Servo 1
Arduino Pin 6  -> Servo 2
Arduino Pin 7  -> Servo 3
Arduino Pin 8  -> Servo 4
Arduino Pin 9  -> Servo 5
Arduino Pin 10 -> Servo 6
Arduino Pin 3  -> Bluetooth TX
Arduino Pin 4  -> Bluetooth RX
GND            -> Common ground (servos, Bluetooth)
5V             -> Servo power (through 100µF capacitor)
```

### Project 02: 3-Servo Arm
```
Arduino Pin 9  -> Servo 1
Arduino Pin 10 -> Servo 2
Arduino Pin 11 -> Servo 3
```

### Project 03: ESP32 Servo Test
```
GPIO 15 -> Servo Motor Signal
GND     -> Common ground
3.3V    -> Servo power (with level shifter if needed)
```

### Project 04: Stepper + Servo
```
Arduino Pin 2   -> Stepper Step
Arduino Pin 3   -> Stepper Direction
Arduino A4      -> I2C SDA (PWM Driver)
Arduino A5      -> I2C SCL (PWM Driver)
GND             -> Common ground
5V              -> Logic power
12V/24V         -> Stepper motor power (external)
```

### Project 05: WiFi Robot
```
GPIO 25 -> Motor A In1 (Forward)
GPIO 26 -> Motor A In2 (Backward)
GPIO 14 -> Motor B In3 (Forward)
GPIO 13 -> Motor B In4 (Backward)
GPIO 27 -> Motor Enable A (PWM)
GPIO 16 -> Motor Enable B (PWM)
GPIO 4  -> Pump Relay
GPIO 32 -> Flame Sensor 1 (Analog)
GPIO 33 -> Flame Sensor 2 (Analog)
GPIO 18 -> HC-SR04 Trig Pin
GPIO 19 -> HC-SR04 Echo Pin
GPIO 15 -> Servo (v2 only)
GND     -> Common ground
```

## Power Supply Recommendations

### 6-Servo Arm
- Input: 9V DC (Arduino barrel jack)
- Internal regulation: 5V 1A (Arduino)
- Servo Bank: Separate 5V 3A (for smooth operation)
- Bluetooth: 3.3-5V from Arduino

### WiFi Robot
- Main Supply: 12V 3A LiPo battery
- ESP32: 5V 1A regulator
- Motors: Direct from main battery
- Pump: Relay-switched from main battery
- Sensors: 5V regulated output

## Servo Motor Specifications

### Common Servo Models

**SG90 (Budget)**
- Voltage: 4.8-6V
- Torque: 1.6-4.8 kg/cm
- Speed: 0.1 s @ 60°
- Weight: 9g
- Cost: ~$2-5

**MG90S (Standard)**
- Voltage: 4.8-6V
- Torque: 4.8 kg/cm @ 6V
- Speed: 0.08 s @ 60°
- Weight: 13.4g
- Cost: ~$5-10

**MG995 (High Torque)**
- Voltage: 4.8-6V
- Torque: 10 kg/cm @ 6V
- Speed: 0.2 s @ 60°
- Weight: 55g
- Cost: ~$10-15

### Servo Motor Connector
- Signal: Yellow/White (typically PWM 0-180°)
- Power: Red (3.3-6V)
- Ground: Black/Brown

## Power Distribution Tips

1. **Servo Power**: Use dedicated supply (not through Arduino 5V pin)
2. **Capacitor**: Add 100µF electrolytic capacitor near servo power input
3. **Ground**: Common ground for all components
4. **Separate Logic/Power**: Keep logic circuits away from high-current servo lines
5. **Wire Gauge**: Use adequate gauge wire for high-current paths (16-18 AWG minimum)

## Common Issues & Solutions

| Issue | Cause | Solution |
|-------|-------|----------|
| Servo jitter | Weak power supply | Add larger capacitor, separate supply |
| Servo won't move | PWM signal issue | Verify pin assignment and frequency |
| Bluetooth connection fails | Wrong baud rate | Check module documentation, try 9600/38400 |
| Motor stalls | Insufficient power | Upgrade power supply capacity |
| WiFi disconnects | WiFi strength | Move closer to router, use stronger router |
| Servo position inaccurate | Calibration needed | Mechanically trim servo arm alignment |

## Recommended Suppliers

- **Adafruit** - Quality components, libraries, documentation
- **SparkFun** - Excellent customer support, tutorials
- **AliExpress/Banggood** - Budget components
- **Amazon** - Quick delivery
- **Local electronics stores** - Support local business
