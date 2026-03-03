# Arduino-VoiceArm-BasicArm (arm.ino): Simple 3-Servo Control

**Basic 3-servo system with individual Serial Monitor control**

---

## 📌 Overview

Minimal learning system with:
- 3 servos on pins 9, 10, 11
- Individual angle control via Serial
- Simple parsing and feedback
- Perfect for beginners

---

## ⚙️ Hardware

### Microcontroller
- Arduino Uno/Nano

### Servos
- Pin 9 → Servo 1
- Pin 10 → Servo 2
- Pin 11 → Servo 3

---

## 📋 Serial Control Format

```
Type: Pin,Angle
Example: 9,90

Valid Pins: 9, 10, 11
Angle Range: 0-180°
```

---

## 🎯 Usage

1. Open Serial Monitor (9600 baud)
2. Type command: `9,45` (moves pin 9 servo to 45°)
3. Press Enter
4. See feedback: "Pin 9 set to 45"

---

## 📊 Example Commands

```
9,0      → Servo 1 at 0°
9,90     → Servo 1 at 90°
9,180    → Servo 1 at 180°
10,45    → Servo 2 at 45°
11,120   → Servo 3 at 120°
```

---

## 🚀 Setup

1. Connect servos to pins 9, 10, 11
2. Upload sketches
3. Open Serial Monitor (9600 baud)
4. Start controlling!

---

Perfect for learning and debugging servo control!

For full project documentation, see main README.md
