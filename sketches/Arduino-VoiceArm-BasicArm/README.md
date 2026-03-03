# Arduino-VoiceArm-BasicArm: PCA9685 Gripper Control

**Simple gripper servo control using PCA9685 PWM driver**

---

## 📌 Overview

Focuses on:
- PCA9685 servo driver (I2C)
- Smooth gripper servo movement
- Serial command control
- Simple open/close operation

---

## ⚙️ Hardware

### Microcontroller
- Arduino Uno/Nano

### Servo Driver
- PCA9685 (I2C: SDA->A4, SCL->A5)

### Gripper Servo
- Channel 5 → Gripper (MG996R or similar)

---

## 🎯 Features

✅ **Smooth Movement** - Angle interpolation  
✅ **Simple Control** - Type 'open' or 'close'  
✅ **Adjustable Speed** - Control step delay  
✅ **Serial Feedback** - Monitor gripper status  

---

## 🚀 Setup

1. Install Adafruit PWM servo driver library

2. Connect PCA9685:
   - SDA → A4
   - SCL → A5

3. Connect gripper servo to channel 5

4. Upload and open Serial Monitor (9600 baud)

5. Type commands:
   ```
   open   → Open gripper (0° to 90°)
   close  → Close gripper (90° to 0°)
   ```

---

## 📊 Parameters

- **Channel:** 5
- **Open Angle:** 90°
- **Close Angle:** 0°
- **Step Delay:** 20ms (adjustable)
- **SERVOMIN:** 120
- **SERVOMAX:** 600

---

For full project documentation, see main README.md
