# Arduino-Voice-Robotic-Arm-10: PCA9685 Shoulder & Elbow Control

**Synchronized shoulder and elbow control using PCA9685 PWM driver**

---

## 📌 Overview

Focuses on:
- PCA9685 servo driver (I2C)
- Synchronized multi-servo movement
- Smooth interpolation between angles
- Shoulder and elbow coordination

---

## ⚙️ Hardware

### Microcontroller
- Arduino Uno/Nano

### Servo Driver
- PCA9685 (I2C: SDA->A4, SCL->A5)

### Servos
- Channel 6 → Shoulder 0
- Channel 7 → Shoulder 1
- Channel 2 → Elbow

---

## 🎯 Features

✅ **Synchronized Movement** - All servos move together  
✅ **Smooth Interpolation** - Linear movement between positions  
✅ **Adjustable Speed** - Control step delay for faster/slower movement  
✅ **Angle Mapping** - Automatic angle-to-PWM conversion  

---

## 📊 Movement Parameters

- **SERVOMIN:** 120 (0°)
- **SERVOMAX:** 600 (180°)
- **Default Step Delay:** 5ms
- **Default Max Steps:** Calculated from largest angle change

---

## 🔧 Usage

```cpp
// Syntax:
moveShoulderElbow(s0Start, s0End, s1Start, s1End, elbowStart, elbowEnd, delayMs);

// Example - Move to position then return home:
moveShoulderElbow(135, 45, 135, 180, 135, 90, 5);  // Move to pick position
delay(2000);
moveShoulderElbow(45, 135, 180, 135, 90, 135, 5);  // Return to home
delay(2000);
```

---

## 🚀 Setup

1. Install Adafruit PWM servo driver library

2. Connect PCA9685:
   - SDA → A4
   - SCL → A5
   - GND → GND
   - VCC → 5V

3. Connect servos to channels 2, 6, 7

4. Upload sketch

5. Open Serial Monitor (9600 baud)

---

For full project documentation, see main README.md
