# Arduino Voice-Controlled Robotic Arm 🤖

**Professional Multi-Unit Robotic Arm Project with Voice Control**

---

## 📌 Project Overview

Complete collection of Arduino sketches for building and controlling professional 6-DOF robotic arms with voice recognition, Bluetooth control, and advanced servo management.

### Main Project: Arduino-Voice-Robotic-Arm-1
The stable, production-ready version with voice control and coordinated servo movements.

### Additional Versions (Arduino-Voice-Robotic-Arm-2 through 6)
Reference implementations for Bluetooth, learning, ESP32, stepper integration, and WiFi control.

---

## 🌿 Git Branches

This project is organized with professional branch structure:

```
📌 main (CURRENT - PRODUCTION)
   └── Arduino-Voice-Robotic-Arm-1: Voice control, stable, tested
       
🔄 feat/voice-integration
   └── Advanced voice features, multi-command sequences
   
🧪 test/servo-calibration  
   └── Gripper limit testing (35°-180°), PCA9685 optimization
   
🔧 dev/stepper-base
   └── Base rotation logic, stepper motor integration
```

### How to Switch Branches
```bash
# View all branches
git branch -a

# Switch to a branch
git checkout feat/voice-integration
git checkout test/servo-calibration
git checkout dev/stepper-base
git checkout main
```

---

## 📂 Project Structure

```
all_robotic_arm/
├── sketches/
│   ├── Arduino-Voice-Robotic-Arm-1/     ⭐ MAIN PROJECT (Voice Control)
│   ├── Arduino-Voice-Robotic-Arm-2/     Bluetooth Control
│   ├── Arduino-Voice-Robotic-Arm-3/     Simple Learning
│   ├── Arduino-Voice-Robotic-Arm-4/     ESP32 Testing
│   ├── Arduino-Voice-Robotic-Arm-5/     Stepper Motor
│   └── Arduino-Voice-Robotic-Arm-6/     WiFi/Archived
├── hardware/                            Hardware documentation
├── docs/                                Setup, usage, branching guides
├── README.md                            Project documentation
├── QUICKSTART.md                        Quick reference
├── CHANGELOG.md                         Change history
└── LICENSE                              MIT License
```

---

## 🎯 Arduino-Voice-Robotic-Arm-1 (Main)

### Features
✅ **6-DOF Servo Control** - Full range of movement  
✅ **Voice Recognition** - VoiceRecognitionV3 module integration  
✅ **7 Voice Commands** - Trainable custom commands  
✅ **Safe Operation** - Gripper limits (35°-180°)  
✅ **Coordinated Sequences** - Pick-and-place automation  
✅ **Real-time Feedback** - Serial monitor status updates  

### Hardware
- **Microcontroller:** Arduino Uno/Nano
- **Servos:** 6x MG90S (5V/2-3A total)
- **Voice Module:** VoiceRecognitionV3 (DFRobot)
- **Power Supply:** 5V/3A regulated

### Pin Configuration
```
Servo Pins:
Pin 5   → Base Servo 1 (Left/Right rotation)
Pin 6   → Base Servo 2 (Synchronized)
Pin 9   → Elbow joint
Pin 10  → Wrist
A0      → Twist/Roll
A1      → Gripper (safety limit: 35°-180°)

Voice Module:
Pin 2   → TX
Pin 3   → RX
```

### Getting Started
1. **Go to:** `sketches/Arduino-Voice-Robotic-Arm-1/`
2. **Read:** `README.md` (comprehensive guide)
3. **Install:** VoiceRecognitionV3 library (Arduino IDE)
4. **Connect:** 6 servos + voice module per pin config
5. **Upload:** `RoboticArm_VoiceControl_Main.ino`
6. **Train:** 7 voice commands via Serial Monitor
7. **Use:** Speak commands to control arm

---

## 🔄 Other Versions

### Arduino-Voice-Robotic-Arm-2 (Bluetooth)
- **Best for:** Wireless control via Bluetooth module
- **Features:** HC-05 Bluetooth, sequence recording
- **Control:** Mobile app or terminal
- **See:** `sketches/Arduino-Voice-Robotic-Arm-2/README.md`

### Arduino-Voice-Robotic-Arm-3 (Learning)
- **Best for:** Learning servo control basics
- **Features:** Simple 3-servo system
- **Control:** Serial/USB commands
- **Perfect for:** Beginners

### Arduino-Voice-Robotic-Arm-4 (ESP32)
- **Best for:** Testing on ESP32 platform
- **Features:** ESP32 servo sweep testing
- **Good for:** Debugging and calibration

### Arduino-Voice-Robotic-Arm-5 (Stepper)
- **Best for:** Base rotation with stepper motor
- **Features:** Stepper + servo integration
- **Uses:** PCA9685 PWM driver

### Arduino-Voice-Robotic-Arm-6 (WiFi/Archived)
- **Reference implementation** for mobile robots
- **Contains:** WiFi control, distance sensors
- **Status:** Archived (separate project)

---

## 🚀 Quick Start (5 Minutes)

### Prerequisites
- Arduino IDE installed
- VoiceRecognitionV3 library installed
- 6 servo motors connected
- Voice module connected

### Steps
```bash
# 1. Navigate to main project
cd sketches/Arduino-Voice-Robotic-Arm-1/

# 2. Open in Arduino IDE
# Sketch > Open > RoboticArm_VoiceControl_Main.ino

# 3. Upload
# Sketch > Upload (Ctrl+U)

# 4. Open Serial Monitor
# Tools > Serial Monitor (115200 baud)

# 5. Train voice commands
# Type 0, press Enter: Speak "OPEN"
# Type 1, press Enter: Speak "CLOSE"
# Type 2, press Enter: Speak "LEFT"
# Type 3, press Enter: Speak "RIGHT"
# Type 4, press Enter: Speak "PICK"
# Type 5, press Enter: Speak "HOME"
# Type 6, press Enter: Speak "RELAX"

# 6. Use
# Speak trained commands!
```

---

## 📚 Documentation

| Document | Purpose |
|----------|---------|
| [README.md](README.md) | Project overview & features |
| [QUICKSTART.md](QUICKSTART.md) | Quick reference guide |
| [CHANGELOG.md](CHANGELOG.md) | Project history & changes |
| [docs/SETUP.md](docs/SETUP.md) | Installation guide |
| [docs/USAGE.md](docs/USAGE.md) | Operating instructions |
| [docs/BRANCHES.md](docs/BRANCHES.md) | Git workflow & branching |
| [hardware/pinout_reference.md](hardware/pinout_reference.md) | Pin assignments |
| [hardware/circuit_diagrams.md](hardware/circuit_diagrams.md) | Wiring schematics |
| [hardware/components_list.md](hardware/components_list.md) | Parts & suppliers |

---

## 🔧 Development Workflows

### Adding a New Voice Feature
```bash
# 1. Switch to feature branch
git checkout feat/voice-integration

# 2. Make changes to sketches
# Edit Arduino-Voice-Robotic-Arm-1/RoboticArm_VoiceControl_Main.ino

# 3. Test on hardware
# Upload and verify

# 4. Commit changes
git add .
git commit -m "feat: Add new voice command for [feature]"

# 5. Switch back to main when ready
git checkout main
```

### Testing Servo Calibration
```bash
# 1. Switch to test branch
git checkout test/servo-calibration

# 2. Create test sketches
# Test gripper limits, servo response, PWM values

# 3. Document findings
# Create calibration_results.md

# 4. Commit results
git add .
git commit -m "test: Calibration results for gripper limits"
```

### Developing Stepper Integration
```bash
# 1. Switch to dev branch
git checkout dev/stepper-base

# 2. Work on stepper motor code
# Integrate with Arduino-Voice-Robotic-Arm-5

# 3. Test synchronization
# Servo + stepper movement coordination

# 4. Commit progress
git add .
git commit -m "dev: Add stepper base rotation support"
```

---

## ✅ Requirements

### Software
- **Arduino IDE** 1.8.x or 2.0+
- **VoiceRecognitionV3 library** (DFRobot)
- **Servo library** (built-in)
- **SoftwareSerial library** (built-in)

### Hardware
- **Arduino Uno/Nano/Pro Mini**
- **6x MG90S servo motors** (or SG90)
- **VoiceRecognitionV3 module**
- **5V/3A power supply**
- **100µF capacitor** (servo power smoothing)
- **Breadboard & jumper wires**

---

## 🎓 Learning Path

**Beginner → Intermediate → Advanced**

1. **Start:** Arduino-Voice-Robotic-Arm-3 (Simple 3-servo)
2. **Learn:** Arduino-Voice-Robotic-Arm-4 (Servo testing)
3. **Advance:** Arduino-Voice-Robotic-Arm-1 (Voice control) ⭐
4. **Explore:** Arduino-Voice-Robotic-Arm-2 (Bluetooth)
5. **Master:** Create your own features via git branches

---

## 📝 Git Commands

```bash
# View current branch
git branch

# List all branches
git branch -a

# Switch to a branch
git checkout branch-name

# Create a new branch
git checkout -b feat/your-feature

# Commit changes
git add .
git commit -m "Your commit message"

# View commit history
git log --oneline

# Push to GitHub
git push origin branch-name
```

---

## 🆘 Troubleshooting

### Voice Module Not Found
- Check pins 2 & 3 connections
- Verify 5V power supply
- Try different microphone
- See: `docs/USAGE.md`

### Servo Won't Move
- Verify 5V power supply (2-3A capacity)
- Check servo pin connections
- Test with Arduino-Voice-Robotic-Arm-4
- See: `hardware/pinout_reference.md`

### Serial Monitor Shows Garbage
- Set baud rate to **115200**
- Check USB cable
- Try different COM port
- See: `docs/SETUP.md`

For more help: See relevant README in each sketch folder

---

## 📋 File Locations

| Item | Location |
|------|----------|
| Main Project | `sketches/Arduino-Voice-Robotic-Arm-1/` |
| Bluetooth | `sketches/Arduino-Voice-Robotic-Arm-2/` |
| Simple Learning | `sketches/Arduino-Voice-Robotic-Arm-3/` |
| ESP32 Servo Test | `sketches/Arduino-Voice-Robotic-Arm-4/` |
| Stepper Motor | `sketches/Arduino-Voice-Robotic-Arm-5/` |
| WiFi/Archived | `sketches/Arduino-Voice-Robotic-Arm-6/` |
| Hardware Guides | `hardware/` |
| Documentation | `docs/` |

---

## 💡 Features Comparison

| Feature | ARM-1 | ARM-2 | ARM-3 | ARM-4 | ARM-5 |
|---------|-------|-------|-------|-------|-------|
| Voice Control | ✅ | ❌ | ❌ | ❌ | ❌ |
| Bluetooth | ❌ | ✅ | ❌ | ❌ | ❌ |
| 6-DOF Control | ✅ | ✅ | ❌ | ❌ | ✅ |
| 3-Servo Simple | ❌ | ❌ | ✅ | ✅ | ❌ |
| Stepper Motor | ❌ | ❌ | ❌ | ❌ | ✅ |
| ESP32 Support | ❌ | ❌ | ❌ | ✅ | ❌ |

---

## 📞 Support

- **Questions?** Read the relevant README.md file
- **Installation issues?** See `docs/SETUP.md`
- **Usage help?** See `docs/USAGE.md`
- **Git workflow?** See `docs/BRANCHES.md`
- **Hardware help?** See `hardware/` directory

---

## 📄 License

MIT License - See [LICENSE](LICENSE)

---

## 👨‍💻 About

**Project:** Arduino Voice-Controlled Robotic Arm  
**Author:** Youssef  
**Version:** 1.0 (Main Branch Stable)  
**Date:** March 2026  
**Status:** ✅ Production Ready

---

## 🎉 Ready to Build?

1. **Start here:** [Arduino-Voice-Robotic-Arm-1](sketches/Arduino-Voice-Robotic-Arm-1/README.md)
2. **Quick guide:** [QUICKSTART.md](QUICKSTART.md)
3. **Full setup:** [docs/SETUP.md](docs/SETUP.md)

**Happy Building! 🚀**
