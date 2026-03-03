# Quick Reference Guide

**Last Updated:** March 2026

---

## 🎯 Main Project (Voice-Controlled Arm)

### Get Started in 5 Minutes
1. Go to: `sketches/00_RoboticArm_VoiceControl_Main/`
2. Read: `README.md`
3. Install: VoiceRecognitionV3 library
4. Connect: 6 servos + voice module
5. Upload: `RoboticArm_VoiceControl_Main.ino`

### Pin Quick Reference
```
Pin 5  → Base Servo 1
Pin 6  → Base Servo 2
Pin 9  → Elbow
Pin 10 → Wrist
A0     → Twist
A1     → Gripper
Pin 2  → Voice TX
Pin 3  → Voice RX
```

### Voice Commands
- **Type in Serial Monitor (115200 baud):**
  - `0` = Train OPEN command
  - `1` = Train CLOSE command
  - `2` = Train LEFT command
  - `3` = Train RIGHT command
  - `4` = Train PICK command
  - `5` = Train HOME command
  - `6` = Train RELAX command

### Safety
- Maximum gripper close: **35°** (prevents damage)
- Only use trained commands
- Keep arms clear during movement

---

## 📂 Project Folders

| Folder | Purpose | Use When |
|--------|---------|----------|
| `sketches/00_RoboticArm_VoiceControl_Main/` | **Main Project** | You want voice control |
| `sketches/01_RoboticArm_6Servo_Bluetooth/` | Bluetooth control | You want wireless Bluetooth |
| `sketches/02_SimpleArm_3Servo/` | Learning | You're learning servo basics |
| `sketches/03_ServoTest_ESP32/` | ESP32 testing | You're using ESP32 board |
| `sketches/04_StepperMotor_Control/` | Stepper motor | You want base rotation |
| `hardware/` | Hardware info | Pinouts, schematics, parts list |
| `docs/` | Documentation | Setup, usage, branching guides |

---

## 🌿 Git Branches (For Development)

| Branch | Status | Purpose |
|--------|--------|---------|
| **main** | ✅ Stable | Use this - production ready |
| **feat/voice-integration** | 🔄 Dev | Advanced voice features |
| **test/servo-calibration** | 🧪 Test | Servo tuning & testing |
| **dev/stepper-base** | 🔄 Dev | Stepper motor integration |

**For detailed branching guide:** Read `docs/BRANCHES.md`

---

## 🔧 Installation Checklist

- [ ] Arduino IDE installed and updated
- [ ] Board selected: Arduino Uno/Nano
- [ ] COM port selected
- [ ] VoiceRecognitionV3 library installed
- [ ] 6 servos connected to pins (5, 6, 9, 10, A0, A1)
- [ ] Voice module connected to pins (2, 3)
- [ ] Power supply connected (5V, 2-3A)
- [ ] 100µF capacitor on servo power
- [ ] Firmware uploaded
- [ ] Serial Monitor opened at 115200 baud

---

## 🚀 Getting Started

### Option 1: Voice Control (Recommended)
```
→ Read: sketches/00_RoboticArm_VoiceControl_Main/README.md
→ Follow: 5-step quick start
→ Enjoy: Voice-controlled robotic arm!
```

### Option 2: Bluetooth Control
```
→ Read: sketches/01_RoboticArm_6Servo_Bluetooth/README.md
→ Connect: HC-05 Bluetooth module
→ Use: Mobile app for wireless control
```

### Option 3: Learning Mode
```
→ Read: sketches/02_SimpleArm_3Servo/README.md
→ Use: Serial Monitor for control
→ Learn: Basic servo programming
→ Progress: To voice control mode
```

---

## ❓ Common Questions

### Q: What's the main difference from before?
**A:** Removed WiFi/mobile robot code (flame sensors, L298N motor driver). Focus is now pure servo arm control with voice recognition.

### Q: Do I need Bluetooth?
**A:** No, the main project uses voice recognition. Bluetooth is optional (Project 01).

### Q: Can I add features?
**A:** Yes! Read `docs/BRANCHES.md` for how to create a feature branch.

### Q: What if I want the WiFi robot code?
**A:** Archived versions exist. Create a separate repository for mobile robots.

### Q: Is the code ready to push to GitHub?
**A:** Yes! Everything is organized. Follow the GitHub push guide in `CHANGELOG.md`.

---

## 📖 Documentation Quick Links

| Document | Find Here | Read For |
|----------|-----------|----------|
| **Main README** | `README.md` | Project overview |
| **Voice Control Guide** | `sketches/00_RoboticArm_VoiceControl_Main/README.md` | Main project details |
| **Branching Guide** | `docs/BRANCHES.md` | Git workflow & development |
| **Setup Guide** | `docs/SETUP.md` | Installation & configuration |
| **Usage Guide** | `docs/USAGE.md` | Operating all projects |
| **Hardware Pinouts** | `hardware/pinout_reference.md` | Pin assignments |
| **Circuit Diagrams** | `hardware/circuit_diagrams.md` | Wiring schematics |
| **Components List** | `hardware/components_list.md` | Parts and suppliers |
| **Project Changes** | `CHANGELOG.md` | What changed and why |

---

## 💡 Tips

✅ **DO:**
- Keep main branch for production code
- Use feature branches for experiments
- Commit frequently with clear messages
- Update documentation as you develop
- Test on hardware before pushing

❌ **DON'T:**
- Push untested code to main
- Work directly on main branch
- Skip documentation updates
- Merge without review
- Force push to main branch

---

## 🎓 Learning Path

**Beginner → Intermediate → Advanced**

1. **Start Here:** Project 02 (Simple 3-Servo)
2. **Then Try:** Project 00 (Voice Control) - MAIN
3. **Explore:** Project 01 (Bluetooth)
4. **Experiment:** Create your own feature branch
5. **Master:** Contribute improvements to main

---

## 🐛 Troubleshooting

**Servo won't move?**
- Check power supply (5V minimum)
- Verify pin connections
- Test with servo test sketch (Project 03)

**Voice module not responding?**
- Check pins 2 & 3 connections
- Verify baud rate (9600)
- Try different microphone if available

**Serial monitor shows garbage?**
- Check baud rate (should be 115200)
- Verify USB cable
- Try different COM port

**Need more help?**
- Read the relevant README.md file
- Check `docs/SETUP.md` for installation issues
- Check `docs/USAGE.md` for operation issues

---

## 📞 Support Resources

- **Arduino:** https://www.arduino.cc/
- **VoiceRecognitionV3:** Search on DFRobot website
- **Servo Control:** Arduino servo documentation
- **GitHub Help:** https://docs.github.com/

---

## ✨ What's Next?

1. **Upload firmware** to your Arduino
2. **Train voice commands** (takes 5-10 minutes)
3. **Test arm movements** (record videos!)
4. **Push to GitHub** (share with the world!)
5. **Create features** (voice sequences, new commands)
6. **Contribute** back to the project

---

**Happy Building! 🚀**

Questions? Check the full documentation or the specific README for each project.
