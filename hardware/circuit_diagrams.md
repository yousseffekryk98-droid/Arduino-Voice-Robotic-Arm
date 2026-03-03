# Circuit Diagrams & Wiring Guide

## Project 01: 6-Servo Robotic Arm with Bluetooth

### Wiring Diagram

```
                    [Arduino Uno/Nano]
                    ╔═══════════════════╗
                    ║                   ║
        GND ────────╠─ GND              ║
        5V ─────────╠─ 5V               ║
                    ║                   ║
    [HC-05 Module]  ║   [6 Servos]      ║
    ╔════════════╗  ║                   ║
    ║ GND ───────╫──╫─ GND              ║
    ║ VCC ───────╫──╫─ 5V               ║
    ║ TX  ───────╫──╫─ Pin 3            ║
    ║ RX  ───────╫──╫─ Pin 4            ║
    ╚════════════╝  ║                   ║
                    ║ Pin 5  ──────────→ Servo 1
                    ║ Pin 6  ──────────→ Servo 2
                    ║ Pin 7  ──────────→ Servo 3
                    ║ Pin 8  ──────────→ Servo 4
                    ║ Pin 9  ──────────→ Servo 5
                    ║ Pin 10 ──────────→ Servo 6
                    ╚═══════════════════╝
                    
    Each Servo:
    Signal (Yellow) ──→ Arduino Pin
    Power (Red)     ──→ +5V (through capacitor)
    Ground (Black)  ──→ GND
```

### Power Considerations

```
        ┌─────────────────────────────────────┐
        │     Power Distribution              │
        │                                     │
        │  Main 5V Supply (2A+)              │
        │  ├─ Arduino 5V pin (through cap)  │
        │  ├─ Servo Power Bus (100µF cap)   │
        │  └─ Bluetooth VCC                  │
        │                                     │
        └────────────────────────────────────┘

Add 100µF Electrolytic Capacitor:
Positive → Servo Power (+5V)
Negative → GND
```

---

## Project 02: Simple 3-Servo Arm

### Simplified Wiring

```
[Arduino]          [Servos]
Pin 9   ──────────→ Servo 1 Signal
Pin 10  ──────────→ Servo 2 Signal
Pin 11  ──────────→ Servo 3 Signal
GND     ──────────→ All Servo GND
5V      ──────────→ All Servo VCC
```

---

## Project 04: Stepper + PWM Servo Control

### I2C PCA9685 Servo Driver Connection

```
                        [Arduino]
                    ╔═══════════════╗
                    ║               ║
    [PCA9685]       ║ A4 (SDA)  ←───╫─ GND (via pull-up)
    ╔════════════╗  ║ A5 (SCL)  ←───╫─ GND (via pull-up)
    ║ GND ───────╫──╫─ GND           ║
    ║ 5V  ───────╫──╫─ 5V            ║
    ║ SDA ───────╫──╫─ A4 (SCL)       ║
    ║ SCL ───────╫──╫─ A5 (SDA)       ║
    ║              ║                ║
    ║ OUT0-15   ──→ [Up to 16 Servos]
    ║              ║                ║
    ╚════════════╝  ║                ║
                    ╚═══════════════╝

    [Stepper Motor]
    Step ──> Pin 2
    Dir  ──> Pin 3
    (Motor driver connections separate)
```

### Pull-Up Resistors for I2C
```
    5V
    │
   ┌┴┐ 4.7kΩ
   │ │
   └┬┘
    ├─ SCL (A5)
    └─ SDA (A4)
    (Usually built-in on PCA9685 board)
```

---

## Project 05: WiFi Robot

### Motor & Sensor Configuration

```
                    [ESP32 DevBoard]
                    ╔═════════════════════╗
                    ║                     ║
    [L298N Motor]   ║ GPIO 25 ───────────→ IN1
    Driver          ║ GPIO 26 ───────────→ IN2
    ╔════════════╗  ║ GPIO 14 ───────────→ IN3
    ║ IN1 ←──────╫──╫                    ║
    ║ IN2 ←──────╫──╫ GPIO 13 ───────────→ IN4
    ║ IN3 ←──────╫──╫                    ║
    ║ IN4 ←──────╫──╫ GPIO 27 ───────────→ ENA (PWM)
    ║ ENA ←──────╫──╫                    ║
    ║ ENB ←──────╫──╫ GPIO 16 ───────────→ ENB (PWM)
    ║ GND ←──────╫──╫─ GND               ║
    ║ 12V ←──────────→ Motor Supply+     ║
    ╚════════════╝  ║                    ║
                    ║ GPIO 4  ───────────→ Pump Relay
                    ║                    ║
    [HC-SR04]       ║ GPIO 18 ───────────→ Trig
    ╔════════════╗  ║ GPIO 19 ─←──────── Echo
    ║ Trig ←─────╫──╫                    ║
    ║ Echo ─────→╫──╫                    ║
    ║ GND ←──────╫──╫─ GND              ║
    ║ 5V  ←──────╫──╫─ 5V (regulated)   ║
    ╚════════════╝  ║                    ║
                    ║ GPIO 32 ─←──────── Flame Sensor 1
    [Flame Sensors] ║ GPIO 33 ─←──────── Flame Sensor 2
    (Optional pins) ║                    ║
                    ║ GPIO 15 ───────────→ Servo (v2 only)
                    ╚═════════════════════╝

    [Relay Module]
    IN   ← GPIO 4
    GND  ← ESP32 GND
    COM  → Pump Power
    NO   → Pump (+12V)
```

### Battery Management for WiFi Robot

```
        [12V LiPo Battery]
        │
        ├─ Main 12V Bus (Motors, Pump)
        │
        └─ 5V Regulator (1-2A)
           ├─ ESP32 VIN
           ├─ HC-SR04 VCC
           └─ Sensors

Key: Keep separate grounds for analog measurements
```

---

## ESP32 Pin Mapping Reference

```
ESP32 Pin Layout:
                ┌─────────────────────┐
                │ ESP32 DevBoard      │
    GND  ───────┤ GND                 │───── GND
    3V3  ───────┤ 3V3                 │
    EN   ───────┤ EN                  │
    SVP  ───────┤ GPIO 36 (SVP)       │
    SVN  ───────┤ GPIO 39 (SVN)       │
    GPIO 34 ────┤ GPIO 34             │───── GPIO 33
    GPIO 35 ────┤ GPIO 35             │───── GPIO 32
    GPIO 32 ────┤ GPIO 32             │───── GPIO 31 (NC)
    GPIO 5  ────┤ GPIO 5              │───── GPIO 30 (NC)
    GPIO 18 ────┤ GPIO 18             │───── GPIO 29 (NC)
    GPIO 19 ────┤ GPIO 19             │───── GPIO 28 (NC)
    GPIO 21 ────┤ GPIO 21             │───── GPIO 27
    GPIO 22 ────┤ GPIO 22             │───── GPIO 26
    GPIO 23 ────┤ GPIO 23             │───── GPIO 25
    GND  ───────┤ GND                 │───── GPIO 13
    GPIO 0  ────┤ GPIO 0              │───── GPIO 12
    GPIO 2  ────┤ GPIO 2              │───── GPIO 14
    GPIO 15 ────┤ GPIO 15             │───── GPIO 4
    GPIO 4  ────┤ GPIO 4              │───── GPIO 16
    GPIO 5  ────┤ GPIO 5              │───── GPIO 17
    VSP  ───────┤ RXD (GPIO 3)        │───── TXD (GPIO 1)
                └─────────────────────┘
```

---

## LED Indicator (Optional for Debugging)

```
Add to any project for status indication:

    ┌───────────────────────────────┐
    │ Status LED                    │
    │ ── Anode (Long) ──┬── 330Ω ───── GPIO Pin
    │ ── Cathode ───────┴─────────── GND
    └───────────────────────────────┘

Use for:
- Bluetooth connection status
- WiFi connection status
- Servo movement indication
- Error alerts
```

---

## Troubleshooting Connections

### Servo not responding?
- Check power supply (at least 5V)
- Verify signal pin connection
- Test with simple sweep sketch
- Check servo isn't overloaded

### Bluetooth not connecting?
- Verify baud rate (usuallly 38400 for HC-05)
- Check power to module (LED should light up)
- Confirm TX/RX pins connected correctly

### I2C errors?
- Add pull-up resistors if not on board
- Verify I2C address (0x40 for PCA9685)
- Check SDA/SCL connections
- Use I2C scanner sketch to detect devices

### Motor jitter?
- Add 100µF capacitor across power
- Use separate power supply for servos
- Ensure good ground connections
- Check for EMI from motors
