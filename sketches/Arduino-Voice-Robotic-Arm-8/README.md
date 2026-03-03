# Arduino-Voice-Robotic-Arm-8: Voice Control with Training

**Voice-controlled robotic arm with built-in training via Serial Monitor**

---

## 📌 Overview

Advanced version with:
- Real-time voice command training
- Serial Monitor integration
- 7 custom trainable voice commands
- Full 6-servo control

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

## 🎤 Voice Commands (Train These)

| Index | Recommended | Action |
|-------|-------------|--------|
| 0 | "OPEN" | Gripper → 180° |
| 1 | "CLOSE" | Gripper → 35° |
| 2 | "LEFT" | Both bases → 150° |
| 3 | "RIGHT" | Both bases → 30° |
| 4 | "PICK" | Full pick sequence |
| 5 | "HOME" | Return to neutral |
| 6 | "RELAX" | Relax position |

---

## 🚀 Training Steps

1. Open Serial Monitor (115200 baud)
2. Type `0` and press Enter → Say "OPEN"
3. Type `1` and press Enter → Say "CLOSE"
4. Type `2` and press Enter → Say "LEFT"
5. Type `3` and press Enter → Say "RIGHT"
6. Type `4` and press Enter → Say "PICK"
7. Type `5` and press Enter → Say "HOME"
8. Type `6` and press Enter → Say "RELAX"

---

## 🎯 Usage

After training, just speak your voice commands and the arm responds!

---

For full project documentation, see main README.md
