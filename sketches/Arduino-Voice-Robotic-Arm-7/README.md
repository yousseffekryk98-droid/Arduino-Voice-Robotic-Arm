# Arduino-Voice-Robotic-Arm-7: Simple Voice Control (6-Servo)

**Basic voice-controlled robotic arm with simple servo control**

---

## 📌 Overview

Simplified version of voice-controlled arm with:
- 6 servo motors (base1, base2, elbow, wrist, twist, gripper)
- VoiceRecognitionV3 module
- 7 trainable voice commands
- Simple command recognition

---

## ⚙️ Hardware

- **Microcontroller:** Arduino Uno/Nano
- **Voice Module:** VoiceRecognitionV3 (pins 2, 3)
- **Servos:** 6x MG90S/SG90

### Pin Configuration
```
Pin 5   → Base Servo 1
Pin 6   → Base Servo 2
Pin 9   → Elbow
Pin 10  → Wrist
A0      → Twist
A1      → Gripper
Pin 2   → Voice RX
Pin 3   → Voice TX
```

---

## 🎤 Voice Commands

| Index | Command | Action |
|-------|---------|--------|
| 0 | OPEN | Gripper → 180° |
| 1 | CLOSE | Gripper → 35° |
| 2 | LEFT | Both bases → 150° |
| 3 | RIGHT | Both bases → 30° |
| 4 | PICK | Full pick sequence |
| 5 | HOME | Return to neutral |
| 6 | RELAX | Relax position |

---

## 🚀 Setup

1. Install VoiceRecognitionV3 library
2. Connect servos to specified pins
3. Connect voice module
4. Upload sketch
5. Train voice commands via Serial Monitor

---

For full project documentation, see main README.md
