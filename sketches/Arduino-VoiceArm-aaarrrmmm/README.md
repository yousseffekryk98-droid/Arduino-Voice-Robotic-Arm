# Arduino-VoiceArm-aaarrrmmm: Bluetooth Controlled with Recording

**Bluetooth-controlled 6-servo robotic arm with motion recording capability**

---

## 📌 Overview

Advanced system with:
- 6 servo motors with Bluetooth control
- Motion sequence recording (up to 50 steps)
- Playback with adjustable speed
- Smooth interpolated movement
- PAUSE/RESUME functionality

---

## ⚙️ Hardware

### Microcontroller
- Arduino Uno/Nano

### Bluetooth Module
- HC-05 or HC-06
- Pin 3 → TX (Bluetooth)
- Pin 4 → RX (Bluetooth)
- Baud Rate: 38400

### Servos (6x)
- Pin 5, 6, 7, 8, 9, 10
- MG90S or SG90

---

## 📋 Bluetooth Commands

| Command | Function |
|---------|----------|
| `s1###` | Move servo 1 to angle ### |
| `s2###` | Move servo 2 to angle ### |
| `s3###` | Move servo 3 to angle ### |
| `s4###` | Move servo 4 to angle ### |
| `s5###` | Move servo 5 to angle ### |
| `s6###` | Move servo 6 to angle ### |
| `SAVE` | Save current position to sequence |
| `RUN` | Play recorded sequence |
| `PAUSE` | Pause playback |
| `ss##` | Set speed (speed delay in ms) |
| `RESET` | Clear all recorded positions |

---

## 🎯 Example Usage

```
1. Connect via Bluetooth app/terminal
2. Move each servo: s1090 (servo 1 to 90°)
3. Record position: SAVE
4. Adjust position: s2100
5. Record: SAVE
6. Continue for 50 positions max
7. Play sequence: RUN
8. Control speed during playback: ss50
9. Pause: PAUSE, Resume: RUN
10. Reset: RESET
```

---

## 🔧 Memory Constraints

- **Max Recording Steps:** 50 positions
- **Servo Positions:** 6 servos × 50 steps = 300 bytes
- **Speed Delay Range:** 1-255ms

---

## 📊 Default Positions

| Servo | Initial Angle |
|-------|---------------|
| 1 | 90° |
| 2 | 150° |
| 3 | 35° |
| 4 | 140° |
| 5 | 85° |
| 6 | 80° |

---

## 🚀 Setup

1. Install HC-05/HC-06 Bluetooth module
2. Connect to Arduino pins 3 & 4
3. Upload sketch
4. Pair with Bluetooth device (PIN usually 1234)
5. Use terminal app or custom app to send commands

---

For full project documentation, see main README.md
