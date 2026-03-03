# Pinout Reference Guide

## Quick Reference Table

| Project | Component | Pin | Type | Notes |
|---------|-----------|-----|------|-------|
| **01: 6-Servo Arm** | Servo1-6 | 5-10 | PWM Output | SoftwareSerial |
| | Bluetooth TX | 3 | Serial TX | HC-05/HC-06 |
| | Bluetooth RX | 4 | Serial RX | Baud: 38400 |
| **02: 3-Servo** | Servo1-3 | 9-11 | PWM Output | Hardware Serial |
| **03: Servo Test** | Servo1 | GPIO 15 | PWM Output | ESP32 Only |
| **04: Stepper/Servo** | PWM Driver SDA | A4 | I2C | Arduino A4 |
| | PWM Driver SCL | A5 | I2C | Arduino A5 |
| | Stepper Step | 2 | Digital Out | HIGH/LOW |
| | Stepper Dir | 3 | Digital Out | Direction control |
| **05: WiFi Robot v1** | Motor A Forward | GPIO 25 | Digital Out | L298N IN1 |
| | Motor A Backward | GPIO 26 | Digital Out | L298N IN2 |
| | Motor B Forward | GPIO 14 | Digital Out | L298N IN3 |
| | Motor B Backward | GPIO 13 | Digital Out | L298N IN4 |
| | Motor A PWM | GPIO 27 | PWM Output | Speed control A |
| | Motor B PWM | GPIO 16 | PWM Output | Speed control B |
| | Pump Relay | GPIO 4 | Digital Out | Active HIGH |
| | Flame Sensor 1 | GPIO 32 | Digital In | INPUT_PULLUP |
| | Flame Sensor 2 | GPIO 33 | Digital In | INPUT_PULLUP |
| | Distance Trig | GPIO 18 | Digital Out | HC-SR04 |
| | Distance Echo | GPIO 19 | Digital In | Pulse input |
| **05: WiFi Robot v2** | *(all of v1)* | - | - | Plus servo below |
| | Servo Scanner | GPIO 15 | PWM Output | Scanning servo |

## Arduino Uno/Nano Pinout

```
                      ARDUINO UNO
                    ┌─────────────┐
                D13 ─┤ ○ SCK       ║ AREF ──┐
                3V3 ─┤ ○ MISO      ║ GND  ──┴─ GND
                GND ─┤ ○ MOSI      ║ 0 (RX)──┐
                GND ─┤ ○ SS        ║ 1 (TX)──┤ Serial/SoftSerial
                RST ─┤ ○           ║ 2     ──┤ Stepper Dir
    Stepper Step D2 ─┤ ○           ║ 3 (PWM)─┤ Stepper/SoftSerial
    Serial TX    D4 ─┤ ○ PWM       ║ 4 (PWM)─┤ Serial RX
    Serial RX    D5 ─┤ ○ PWM       ║ 5 (PWM)─┤ Servo 1
                 D6 ─┤ ○ PWM       ║ 6 (PWM)─┤ Servo 2
                 D7 ─┤ ○           ║ 7     ──┤ Servo 3
                 D8 ─┤ ○           ║ 8     ──┤ Servo 4
                 D9 ─┤ ○ PWM       ║ 9 (PWM)─┤ Servo 5
                D10 ─┤ ○ PWM       ║10 (PWM)─┤ Servo 6
                D11 ─┤ ○ PWM       ║11 (PWM)─┤
                D12 ─┤ ○           ║12     ──┤
                D13 ─┤ ○ LED       ║13     ──┤
                GND ─┤ ○           ║GND    ──┤
                5V  ─┤ ○           ║5V     ──┤
                     ├─────────────┤
                     │   ANALOG    │
                A0 ──┤ ○           ║A6     ──┤ (Input only)
                A1 ──┤ ○           ║A7     ──┤ (Input only)
                A2 ──┤ ○           ║
                A3 ──┤ ○           ║
                A4 ──┤ ○ SDA       ║ I2C SCL
                A5 ──┤ ○ SCL       ║ I2C SDA
                     └─────────────┘

PWM Pins: 3, 5, 6, 9, 10, 11
SPI: 13(SCK), 12(MISO), 11(MOSI), 10(SS)
I2C: A4(SDA), A5(SCL)
Serial: 0(RX), 1(TX)
```

## ESP32 DevBoard Pinout

```
                      ESP32 DEVKIT V1
        ┌───────────────────────────────────┐
        │                                   │
    GND │ ○ GND                     ○ GND   │
    3V3 │ ○ 3V3                     ○ GPIO 23 ─┤ Servo/Motor
    SVD │ ○ EN                      ○ GPIO 22 ─┤ PWM/I2C SCL
    SVP │ ○ GPIO 36 (SVP)           ○ GPIO 1  ─┤ RXD
    GND │ ○ GPIO 39 (SVN)           ○ GPIO 3  ─┤ TXD
        │ ○ GPIO 34                 ○ GPIO 21 ─┤ I2C SDA
        │ ○ GPIO 35                 ○ GPIO 19 ─┤ Echo (WiFi Robot)
GPIO 32 │ ○ GPIO 32 ─ Flame Sen 1   ○ GPIO 18 ─┤ Trig (WiFiRobot)
GPIO 33 │ ○ GPIO 33 ─ Flame Sen 2   ○ GPIO 5  ─┤
        │ ○ GPIO 25 ─ Motor A In1   ○ GPIO 17 ─┤ (Input only)
        │ ○ GPIO 26 ─ Motor A In2   ○ GPIO 16 ─┤ PWM Motor B
        │ ○ GPIO 27 ─ Motor A PWM   ○ GPIO 4  ─┤ Pump Relay
GPIO 14 │ ○ GPIO 14 ─ Motor B In3   ○ GPIO 0  ─┤
        │ ○ GPIO 12                 ○ GPIO 2  ─┤
        │ ○ GPIO 13 ─ Motor B In4   ○ GPIO 15 ─┤ Servo (Robot v2)
        │                                   │
        └───────────────────────────────────┘

ADC Pins: 32, 33, 34, 35, 36, 39
PWM Capable: Most GPIO pins
I2C: 21(SDA), 22(SCL) or any GPIO
Serial: 1(RX), 3(TX) default
SPI: 18(CLK), 19(MISO), 23(MOSI), 5(CS) or custom
```

## Power Pin Summary

| Board | GND | 5V/3.3V | Notes |
|-------|-----|---------|-------|
| Arduino | Pin 5,14 | Pin 20(5V), 21(3V3) | Two GND pins available |
| Nano | Pin 8,14 | Pin 27(5V) | One GND per side |
| ESP32 | Multiple | 3V3 | All GND pins are connected |

## PWM Pin Availability

### Arduino Uno/Nano (6 available)
- Pin 3, 5, 6, 9, 10, 11
- Frequency: ~500-1000Hz by default
- Use `analogWrite(pin, 0-255)`

### ESP32 (Multiple channels)
- GPIO 2, 4, 5, 12-19, 21-23, 25-27
- Configurable frequency (20-40000Hz)
- Use `ledcWrite()` or `analogWrite()`

## I2C Pin Summary

| Board | SDA | SCL | Address |
|-------|-----|-----|---------|
| Arduino | A4 | A5 | Device specific |
| Nano | A4 | A5 | Device specific |
| ESP32 | GPIO 21 | GPIO 22 | Default 0x40 for PCA9685 |

## Serial Communication Pins

| Board | RX | TX | Default Baud | Notes |
|-------|----|----|--------------|-------|
| Arduino | 0 | 1 | 9600 | Hardware Serial |
| Nano | 0 | 1 | 9600 | Hardware Serial |
| ESP32 | 3 | 1 | 115200 | Higher baud default |
| SoftSerial | Pin 4 | Pin 3 | Configurable | Software implementation |

## Voltage Levels

| Component | Voltage | Notes |
|-----------|---------|-------|
| Servo Motors | 4.8-6V | Provide own power supply |
| Arduino | 5V | USB or barrel jack |
| ESP32 | 3.3V (internal) | USB or VIN (5V) input |
| Bluetooth HC-05 | 3.3-5V | Often built-in 5V regulator |
| HC-SR04 | 5V | Trig/Echo are 5V logic |
| L298N Motor Driver | 5-35V | Logic: 5V, Motors: configurable |
| Stepper Motor | 12-24V | Typical range |

## Common Mistakes to Avoid

❌ Connecting servo power directly to Arduino 5V pin (not enough current)
➜ Use separate power supply for servo bank

❌ Missing GND connections (different boards)
➜ Always connect all GND pins together

❌ Forgetting capacitor on servo power
➜ Add 100µF electrolytic capacitor near servo input

❌ Wrong I2C pins on custom boards
➜ Verify SDA/SCL pins in board documentation

❌ Mixing 3.3V and 5V logic without level shifter
➜ Use level shifter for mixed voltage systems

❌ Using analog pins for digital PWM
➜ Ensure you're using PWM-capable pins
