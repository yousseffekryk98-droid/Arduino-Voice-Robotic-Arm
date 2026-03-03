# 6-DOF Robotic Arm with Voice Control (Main Branch)

## Overview
This is the **main stable version** of the robotic arm project. It features a 6-degree-of-freedom arm controlled via voice commands using the VoiceRecognitionV3 module.

## Features
✅ **Voice Training & Recognition** - Train 7 custom voice commands  
✅ **6 Independent Servos** - Full arm control (base, elbow, wrist, twist, gripper)  
✅ **Coordinated Movements** - Complex sequences like pick-and-place  
✅ **Safe Operation** - Gripper limits (35°-180°) to prevent damage  
✅ **Real-time Feedback** - Serial monitor feedback for all actions  

## Hardware Requirements

### Microcontroller
- **Arduino Uno / Nano / Pro Mini**
- USB connection for programming

### Servos (6x)
- **MG90S or SG90** servo motors recommended
- Operating voltage: 4.8-6V
- Torque: ~4.8kg/cm for MG90S

### Voice Recognition Module
- **VoiceRecognitionV3** by DFRobot
- Supports 7 voice commands
- Operating voltage: 5V
- Communication: 9600 baud

### Power Supply
- **5V regulated power** for all servos (2-3A capacity)
- **100µF capacitor** across servo power (noise filtering)
- Separate 5V supply or USB power for Arduino

### Miscellaneous
- Breadboard
- Jumper wires (male-to-male)
- USB cable for programming

## Pin Configuration

```
SERVO CONNECTIONS:
  Base Servo 1 (Left/Right) → Pin 5
  Base Servo 2 (Sync)       → Pin 6
  Elbow                     → Pin 9
  Wrist                     → Pin 10
  Twist/Roll                → Analog Pin A0
  Gripper                   → Analog Pin A1

VOICE MODULE CONNECTIONS:
  TX (Voice Module) → Pin 2
  RX (Voice Module) → Pin 3
  GND               → GND
  VCC               → 5V

POWER:
  All Servo GND     → Common GND
  All Servo VCC     → +5V (through capacitor)
  Arduino GND       → Common GND
```

## Voice Commands (7 Total)

Train and use these commands via Serial Monitor:

| Index | Command | Action | Gripper | Base |
|-------|---------|--------|---------|------|
| **0** | OPEN | Open gripper completely | 180° | - |
| **1** | CLOSE | Close gripper safely | 35° | - |
| **2** | LEFT | Rotate base left | - | 150° |
| **3** | RIGHT | Rotate base right | - | 30° |
| **4** | PICK | Full pick-and-place sequence | 35° | - |
| **5** | HOME | Return to home/neutral position | Safe | 90° |
| **6** | RELAX | Relaxed safe position | 180° | 90° |

## Operation Guide

### Step 1: Upload Firmware
1. Open Arduino IDE
2. Select **Board: Arduino Uno** (or Nano)
3. Select appropriate **COM Port**
4. Upload the sketch

### Step 2: Train Voice Commands
1. Open **Serial Monitor** at **115200 baud**
2. See startup message: "VOICE MODULE FOUND - READY FOR TRAINING!"
3. Type **0** in Serial Monitor and press Enter
4. Wait for ">>> Speak NOW for Index: 0"
5. **Speak the command** clearly (e.g., "OPEN")
6. Module LED should blink while listening
7. Receive confirmation: "SUCCESS: Command 0 saved!"
8. Repeat for indices 1-6

### Step 3: Use Voice Control
1. Once all 7 commands are trained
2. Speak a trained command
3. Module recognizes and executes arm movement
4. Serial Monitor shows: ">>> RECOGNIZED: Command X"
5. Arm performs action automatically

### Example Training Sequence
```
Type 0 (enter) → Say "OPEN" 
Type 1 (enter) → Say "CLOSE"
Type 2 (enter) → Say "LEFT"
Type 3 (enter) → Say "RIGHT"
Type 4 (enter) → Say "PICK"
Type 5 (enter) → Say "HOME"
Type 6 (enter) → Say "RELAX"
```

## Servo Specifications

### Home Position
```
Base1 (Pin 5):   90°  (center)
Base2 (Pin 6):   90°  (center)
Elbow (Pin 9):   110° (slightly bent)
Wrist (Pin 10):  90°  (center)
Twist (A0):      90°  (center)
Gripper (A1):    180° (open, safe)
```

### Gripper Safety Limits
- **Maximum Close:** 35° (prevents over-gripping)
- **Maximum Open:** 180° (full extension)
- **Never force beyond these limits**

## Voice Training Tips

✅ **Do:**
- Speak clearly and consistently
- Use the same word/phrase each time
- Train in quiet environment
- Allow module to blink completely
- Wait for "SUCCESS" message before next command

❌ **Don't:**
- Speak too loud or soft
- Vary pronunciation
- Train in noisy environment
- Skip the "SUCCESS" confirmation
- Train commands too close together

## Coordinated Actions

### PICK Sequence Breakdown
1. **Gripper OPEN** (180°) - Release object
2. **Wait 500ms**
3. **Elbow DOWN** (60°) - Move down to target
4. **Wait 500ms**
5. **Gripper CLOSE** (35°) - Grasp object
6. **Wait 500ms**
7. **Elbow UP** (120°) - Lift object
8. Complete - Object picked and raised

### HOME Position
- All servos move to neutral angles
- Safe starting position for experiments
- Good for daily reset

### RELAX Position
- Base returns to center (90°)
- Gripper fully open (180°)
- Safe idle state
- Minimizes servo wear

## Serial Monitor Output Examples

### Successfully Trained Command
```
>>> Speak NOW for Index: 0
SUCCESS: Command 0 saved!
```

### Voice Command Recognized
```
>>> RECOGNIZED: Command 2
ACTION: Base LEFT
```

### Pick Sequence Execution
```
>>> RECOGNIZED: Command 4
ACTION: PICK sequence started
ACTION: PICK sequence complete
```

## Troubleshooting

| Problem | Cause | Solution |
|---------|-------|----------|
| Module not found | Wiring issue | Check TX/RX connections (pins 2/3) |
| Training fails | Mic error | Check microphone, retry in quiet room |
| Command not recognized | Poor training | Retrain same index with consistent speech |
| Servo won't move | Power issue | Verify 5V supply, check servo connections |
| Garbled Serial output | Wrong baud | Set to **115200 baud** |
| Index out of range | Invalid input | Type only 0-6 |

## Libraries Required

### Must Install
1. **VoiceRecognitionV3** by DFRobot
   - Search in Arduino IDE: Sketch > Include Library > Manage Libraries
   - Type "VoiceRecognitionV3"
   - Click Install

### Built-in (No installation needed)
- `SoftwareSerial.h` - Software serial for voice module
- `Servo.h` - Standard servo control

## Power Supply Recommendations

### Minimum Setup
- 5V/2A regulated power
- 100µF capacitor across positive/negative
- USB power from Arduino (if no other loads)

### Recommended Setup
- 5V/3A dedicated power supply
- Arduino powered via USB
- Separate 100µF + 10µF caps on servo power bus
- Common ground between all components

## Mechanical Calibration

### Gripper Alignment
- Ensure 35° closes fully without jamming
- Ensure 180° opens fully and doesn't bind
- Apply mechanical stops if needed

### Base Rotation
- Check synchronized base servos (base1, base2)
- Both should move together
- Max left: ~150°, Max right: ~30°

### Elbow Movement
- Range: 60° (fully down) to 120° (fully up)
- Smooth operation without grinding
- Adequate clearance from body

## Next Steps

1. **Train your voice commands** within first 10 minutes
2. **Test each servo individually** before using sequences
3. **Practice pick-and-place** movements
4. **Calibrate gripper limits** if needed
5. **Experiment with new voice commands** by retraining indices

## Safety Reminders

⚠️ **Always:**
- Keep fingers away from moving parts
- Set gripper max close to 35° (prevents crushing)
- Keep voice module microphone safe
- Test in open space first
- Have emergency reset ready

⚠️ **Never:**
- Force servo beyond physical limits
- Override gripper limits
- Operate without supervision initially
- Apply external force to moving joints
- Leave arm unattended while moving

## Related Git Branches

See [main README](../../README.md) for other project versions:
- **feat/voice-integration** - Advanced voice features
- **test/servo-calibration** - Gripper limit experiments  
- **dev/stepper-base** - Base rotation optimization

---

**Version:** 1.0 (Main Stable Release)  
**Last Updated:** March 2026  
**Status:** ✅ Production Ready
