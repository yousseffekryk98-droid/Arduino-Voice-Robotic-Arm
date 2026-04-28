# Arduino Voice-Controlled Robotic Arm 🤖

A high-precision, 6-degree-of-freedom (6-DOF) robotic arm powered by Arduino and the PCA9685 PWM driver. This project features integrated voice command control using the Voice Recognition V3 module and a stepper-driven base for 360-degree rotation.

## 🌟 Key Features

- **6-Axis Articulation**: Full range of motion including Shoulder, Elbow, Wrist, and Twist
- **Voice Integration**: Real-time command execution via the Voice Recognition V3 module
- **Precise Gripper Control**: Calibrated servo limits (35° closed / 180° open) to prevent motor strain
- **I2C Efficiency**: Uses the PCA9685 driver to control multiple servos using only two Arduino pins (A4/A5)
- **Hybrid Actuation**: Combines high-torque servos with a stepper motor for a stable, rotating base
- **Coordinated Pick-and-Place Sequences**: Synchronized multi-servo movements

## 🛠️ Hardware Stack

| Component | Purpose |
|-----------|---------|
| Arduino Uno/Nano | Main Controller |
| PCA9685 | 16-Channel PWM Servo Driver (I2C) |
| Voice Recognition V3 | Audio Command Processing |
| 6x MG996R/SG90 Servos | Joint Actuation |
| Nema 17 Stepper | Base Rotation |

## 📌 Pin Mapping (PCA9685)

| Channel | Joint | Servo Type |
|---------|-------|-----------|
| 0 & 1 | Shoulder | Dual Synchronized |
| 2 | Elbow | Single |
| 3 | Wrist | Single |
| 4 | Twist | Single |
| 5 | Gripper | End Effector |

## Project Overview

This repository contains the **main stable version** of a voice-controlled robotic arm plus reference implementations for servo calibration, stepper control, and advanced voice features.

### Current Main Version (master branch)
**6-DOF Robotic Arm with Voice Control (v3)**
- Voice-activated servo control (7 commands)
- Coordinated pick-and-place sequences
- Gripper safety limits (35°-180°)
- Real-time Serial feedback

### Project Sketches (Reference Implementations)

1. **00 - Voice Control** (⭐ MAIN) - Voice-activated 6-servo arm
2. **01 - 6-Servo Bluetooth** - Bluetooth control with sequence recording
3. **02 - Simple 3-Servo** - Basic servo control via Serial
4. **03 - Servo Test** - ESP32 servo testing utility
5. **04 - Stepper Motor** - Stepper + PWM servo integration

### Git Branch Structure
```
main (master)
├── Stable voice-controlled arm (PRODUCTION READY)
│
├── feat/voice-integration
│   └── Advanced voice features & multi-command sequences
│
├── test/servo-calibration
│   └── Gripper calibration (35°-180° limits)
│
└── dev/stepper-base
    └── Base rotation with stepper motor experiments
```

## Quick Start

### 🎯 Getting Started (Main Branch - Voice Control)

**For the main voice-controlled robot:**

1. **Download** the [00_RoboticArm_VoiceControl_Main](sketches/00_RoboticArm_VoiceControl_Main) sketch
2. **Install** VoiceRecognitionV3 library (Arduino IDE > Manage Libraries)
3. **Connect** Arduino + 6 servos + voice module
4. **Upload** firmware
5. **Train** 7 voice commands via Serial Monitor
6. **Speak** commands to control arm

[Full Documentation](sketches/00_RoboticArm_VoiceControl_Main/README.md)

### 📁 Directory Structure

```
Robotic-Arm/
├── sketches/
│   ├── 00_RoboticArm_VoiceControl_Main/  ⭐ MAIN - Voice control
│   │   ├── RoboticArm_VoiceControl_Main.ino
│   │   └── README.md
│   ├── 01_RoboticArm_6Servo_Bluetooth/
│   │   ├── RoboticArm_6Servo_Bluetooth.ino
│   │   └── README.md
│   ├── 02_SimpleArm_3Servo/
│   │   ├── SimpleArm_3Servo.ino
│   │   └── README.md
│   ├── 03_ServoTest_ESP32/
│   │   ├── ServoTest_ESP32.ino
│   │   └── README.md
│   └── 04_StepperMotor_Control/
│       ├── StepperMotor_Control.ino
│       └── README.md
├── hardware/
│   ├── components_list.md
│   ├── pinout_reference.md
│   └── circuit_diagrams.md
├── docs/
│   ├── SETUP.md
│   └── USAGE.md
├── README.md
├── .gitignore
└── LICENSE
```

## Main Project: Voice-Controlled Robotic Arm ⭐

### Features
- **Voice Training & Recognition** - 7 customizable voice commands
- **6-DOF Arm** - Full range of movement and control
- **Safe Operation** - Gripper limits prevent damage
- **Coordinated Sequences** - Automated pick-and-place movements
- **Real-time Feedback** - Serial monitor status updates

### Hardware
- Arduino Uno/Nano
- 6x MG90S Servo Motors
- VoiceRecognitionV3 Module
- 5V/2-3A Power Supply

### Quick Start
1. Install **VoiceRecognitionV3** library
2. Connect hardware per pin configuration
3. Upload firmware
4. Train 7 voice commands (type 0-6 in Serial Monitor)
5. Speak commands to control arm

### [Full Documentation →](sketches/00_RoboticArm_VoiceControl_Main/README.md)

---

## Reference Implementations

### Project 01: 6-Servo Robotic Arm with Bluetooth 🎮
**Best for:** Wireless control with motion recording

**Features:**
- Bluetooth wireless control
- Sequence recording (up to 50 positions)
- Smooth interpolated movement
- Configurable speed control

[Documentation](sketches/01_RoboticArm_6Servo_Bluetooth/README.md)

### Project 02: Simple 3-Servo Arm 📟
**Best for:** Learning servo control basics

**Features:**
- Simple 3-servo control
- Serial/USB communication
- Easy command format

[Documentation](sketches/02_SimpleArm_3Servo/README.md)

### Project 03: Servo Test (ESP32) 🧪
**Best for:** Testing and calibrating servos on ESP32

**Features:**
- Continuous sweep pattern
- ESP32 compatible
- Good for debugging

[Documentation](sketches/03_ServoTest_ESP32/README.md)

### Project 04: Stepper Motor Control ⚙️
**Best for:** Complex robotic arms with base rotation

**Features:**
- Stepper motor control
- PWM servo driver (I2C)
- Multi-phase positioning

[Documentation](sketches/04_StepperMotor_Control/README.md)

## Installation & Setup

### 1. Clone Repository
```bash
git clone https://github.com/yourusername/robotic-arm.git
cd robotic-arm
```

### 2. Install Arduino IDE
- Download from [arduino.cc](https://www.arduino.cc)
- Install version 1.8.x or 2.0+

### 3. Install Required Libraries
Open Arduino IDE → **Sketch > Include Library > Manage Libraries**

**For Main Project (Voice Control):**
- `VoiceRecognitionV3` by DFRobot (**REQUIRED**)
- `Servo` (built-in)
- `SoftwareSerial` (built-in)

**For Reference Projects:**
- `ESP32Servo` (for Project 03)
- `Adafruit PWM Servo Driver` (for Project 04)

### 4. Select Board and Port
- **Tools > Board** → Select your Arduino (Uno, Nano, etc.)
- **Tools > Port** → Select COM port

### 5. Connect Hardware
Follow pin configuration in [00_RoboticArm_VoiceControl_Main/README.md](sketches/00_RoboticArm_VoiceControl_Main/README.md)

---

## Git Branches

This project uses feature branches for different development areas:

### 🔵 **main** (Current)
**Status:** ✅ Production Ready
- Voice-controlled 6-DOF robotic arm (stable)
- Tested and verified servo configuration
- Safe gripper limits (35°-180°)
- Use this branch for your project

```bash
git checkout main
```

### 🟢 **feat/voice-integration**
**Status:** 🔄 In Development
- Advanced voice features
- Multi-command sequences
- New voice patterns
- Experimental improvements

```bash
git checkout feat/voice-integration
```

### 🟡 **test/servo-calibration**
**Status:** 🧪 Testing Phase
- Gripper calibration experiments
- Servo limit testing (35°-180° gripper)
- PCA9685 logic optimization
- Performance benchmarks

```bash
git checkout test/servo-calibration
```

### 🔴 **dev/stepper-base**
**Status:** 🔄 Active Development
- Base rotation with stepper motor
- Synchronized servo control
- Rotation sequence optimization
- Integration testing

```bash
git checkout dev/stepper-base
```

---

## Hardware Documentation

## Troubleshooting

| Problem | Solution |
|---------|----------|
| Voice module not found | Check pins 2/3 connections |
| Command not recognized | Retrain in quiet environment |
| Servo won't move | Verify 5V power supply |
| Garbled serial output | Set 115200 baud rate |
| Gripper jams at 35° | Adjust mechanical limits |

See [docs/USAGE.md](docs/USAGE.md) for detailed troubleshooting.

## Contributing

Feel free to submit issues, pull requests, and suggestions for improvements across all branches!

## License

MIT License - See [LICENSE](LICENSE) file

## Author

**Youssef** - Robotics Enthusiast

---

## Useful Resources

- [Arduino Official Docs](https://www.arduino.cc/en/Reference)
- [Servo Motor Guide](https://create.arduino.cc/projecthub/hephaestos/servo-motors-with-arduino-a5108c)
- [VoiceRecognitionV3 Library](https://github.com/DFRobot/VoiceRecognitionV3)
- [DFRobot Forum](https://forum.dfrobot.com/)

---

## Status

| Component | Status |
|-----------|--------|
| Voice Control (Main) | ✅ Stable |
| Bluetooth Control | ✅ Tested |
| Servo Calibration | 🧪 Testing |
| Stepper Integration | 🔄 In Dev |
| Documentation | ✅ Complete |
<img width="1600" height="1200" alt="image" src="https://github.com/user-attachments/assets/553b40f2-9a28-4234-9324-dc3b07cedda3" />

**Happy Building! 🚀**

Start with the [Main Project →](sketches/00_RoboticArm_VoiceControl_Main/README.md)
