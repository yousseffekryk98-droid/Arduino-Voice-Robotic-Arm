# Arduino-Voice-Robotic-Arm-9: Voice Control with Stepper Gripper

**Professional voice-controlled arm with stepper motor gripper and PCA9685 PWM driver**

---

## 📌 Overview

Advanced system with:
- PCA9685 PWM servo driver (16 channels)
- Stepper motor gripper control
- Voice recognition with training
- Smooth coordinated movements
- Pick-and-place sequences

---

## ⚙️ Hardware

### Microcontroller
- Arduino Uno/Nano

### Servo Driver
- PCA9685 (I2C: SDA->A4, SCL->A5)
- Supports up to 16 servos

### Servos (on PCA9685)
- Channel 6 → Shoulder 0
- Channel 7 → Shoulder 1
- Channel 2 → Elbow

### Gripper
- Stepper Motor (200 steps/rev)
- Pins: 8 (IN1), 9 (IN2), 10 (IN3), 11 (IN4)
- Speed: 60 RPM

### Voice Module
- VoiceRecognitionV3
- Pins: 2 (RX), 3 (TX)

---

## 🎤 Voice Commands

| Index | Command | Action |
|-------|---------|--------|
| 0 | "START" | Full pick-and-place sequence |
| 1 | "OPEN" | Open gripper |
| 2 | "CLOSE" | Close gripper |

---

## 📋 Features

✅ **Smooth Interpolated Movement** - Coordinated shoulder and elbow motion  
✅ **Stepper Gripper** - Precise mechanical control  
✅ **Pick & Place Automation** - Complete sequence on command  
✅ **Serial Commands** - Train and test via Serial Monitor  
✅ **Memory Optimized** - 32-byte voice buffer  

---

## 🚀 Setup

1. Install libraries:
   - Adafruit_PWMServoDriver
   - VoiceRecognitionV3

2. Connect PCA9685 via I2C

3. Connect stepper motor

4. Upload sketch

5. Train voice commands via Serial Monitor

---

## 📝 Serial Monitor Commands

```
train 0 1 2  → Train all 3 voice commands
load 0 1 2   → Load previously trained commands
clear        → Clear all commands
test         → Test arm movement
help         → Show this help menu
```

---

## 📊 Movement Parameters

- **Smooth Step Delay:** 10ms (adjustable)
- **SERVOMIN:** 120 (0°)
- **SERVOMAX:** 600 (180°)
- **Stepper Steps:** 100 open, 100 close (adjustable)

---

For full project documentation, see main README.md
