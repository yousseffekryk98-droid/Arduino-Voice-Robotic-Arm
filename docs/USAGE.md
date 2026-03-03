# Usage Guide

## Table of Contents
1. [General Operation](#general-operation)
2. [Project-Specific Usage](#project-specific-usage)
3. [Serial Communication](#serial-communication)
4. [WiFi Configuration](#wifi-configuration)
5. [Troubleshooting](#troubleshooting)

---

## General Operation

### Opening Serial Monitor

All Arduino projects use Serial Monitor for debugging and communication:

1. **Upload the sketch first** (Ctrl+U)
2. **Tools > Serial Monitor** (Ctrl+Shift+M)
3. **Set Baud Rate** (bottom right corner):
   - Arduino/Bluetooth: **9600** or specified baud
   - ESP32: **115200**
4. Type commands and press Enter

### Basic Servo Commands

For any project with servo control:
- Angle range: **0° to 180°**
- Typical operating range: **20° to 160°**
- Home position: Usually around **90°**
- Avoid continuous 0° or 180° (limits mechanical wear)

---

## Project-Specific Usage

### Project 01: 6-Servo Robotic Arm with Bluetooth 🎮

#### Connection Setup
1. Enable Bluetooth on your device
2. Search for "HC-05" or similar
3. Pair with PIN (default: 1234 or 0000)
4. Connect to the Bluetooth serial device

#### Commands via Bluetooth Terminal App

Download Bluetooth terminal app:
- **Android:** "Serial Bluetooth Terminal" by Kai Morich
- **iOS:** "BT Terminal"
- **Desktop:** PuTTY with COM port

**Command Examples:**
```
Individual Servo Movement:
s1 90     → Move servo 1 to 90°
s2 150    → Move servo 2 to 150°
s3 45     → Move servo 3 to 45°

Sequence Control:
SAVE      → Save current position
RUN       → Start sequence playback
PAUSE     → Pause sequence
RESET     → Clear all saved positions
ss 50     → Set playback speed to 50ms/position
```

#### Operating Sequence
1. **Record:** Move each servo individually with `s1`-`s6` commands
2. **Save:** Type `SAVE` to record current position
3. **Repeat:** Record 10-20 positions as needed
4. **Set Speed:** Use `ss <milliseconds>` to adjust
5. **Play:** Type `RUN` to replay motions
6. **Pause:** Type `PAUSE` during playback
7. **Resume:** Type `RUN` again to continue
8. **Reset:** Type `RESET` to clear sequence

#### Example Sequence

```
s1 90   s2 150  s3 35   s4 140  s5 85   s6 80
SAVE
(wait 1 second)
s1 100  s2 140  s3 50   s4 130  s5 95   s6 85
SAVE
(wait 1 second)
ss 100
RUN
```

#### Bluetooth Troubleshooting
- No connection? Check PIN (try 0000 or 1234)
- Garbled text? Check baud rate is 38400
- Module not responding? Reset by unplugging power
- Test with another Bluetooth app first

---

### Project 02: Simple 3-Servo Arm 📟

#### Serial Commands via USB

**Format:** `pin,angle`
- Pin: 9, 10, or 11
- Angle: 0-180

**Examples:**
```
9,0       → Servo on pin 9 to 0°
9,90      → Servo on pin 9 to 90°
10,45     → Servo on pin 10 to 45°
11,180    → Servo on pin 11 to 180°
```

**Operation:**
1. Open Serial Monitor at **9600 baud**
2. Type command (no extra spaces)
3. Press Enter
4. Watch servo move
5. Monitor shows confirmation message

**Sequence Example:**
```
9,0
(wait 1 second)
9,90
(wait 1 second)
10,90
(wait 1 second)
11,90
```

---

### Project 03: Servo Test (ESP32) 🧪

#### Automatic Testing

This sketch runs automatically - no input needed:
1. Upload firmware
2. Open Serial Monitor at **115200 baud**
3. Watch output:
   ```
   Servo Motor Test Ready. Centered at 90 degrees.
   Moving to 45 degrees (Right)
   Moving to 90 degrees (Center)
   Moving to 135 degrees (Left)
   ```

#### Modifying Test Parameters

Edit the sketch to change behavior:
```cpp
// Change sweep angles
myServo.write(45);      // Left position
myServo.write(90);      // Center position
myServo.write(135);     // Right position

// Change timing
delay(1000);            // 1000ms = 1 second between movements
```

#### Common Modifications
```cpp
// Test different speed
delay(500);             // Faster sweep
delay(2000);            // Slower sweep

// Change sweep range
myServo.write(0);       // Full left
myServo.write(180);     // Full right
```

---

### Project 04: Stepper Motor + Servo 🔧

#### Automatic Sequence

Script runs automatically after upload:
1. Shoulders move from 135° → 180° in 4 phases
2. Base rotates 180° via stepper motor
3. Returns to home position
4. Repeats cycle

#### Serial Monitor Output
```
--- CALIBRATION START ---
S0:135 | S1:135 | S2:90 | S3:90 | S4:90 | S5:10
Shoulders at 135. Ready.

MOVING TO PHASE: 155
S0:155 | S1:155 | S2:90 | S3:90 | S4:119 | S5:37
...

BASE ROTATE 180
RESET TO HOME
```

#### Configuration

Edit these parameters in sketch:
```cpp
// Servo angles at each phase
int shoulderAngles[] = {135, 155, 165, 180};

// Change delay between phases
delay(1000);     // Current: 1 second
delay(2000);     // New: 2 seconds

// Stepper speed (higher = slower)
moveStepper(100, true, 2000);   // Step count, direction, speed (us)
```

#### Troubleshooting Movement
- **Servo not moving?** Check I2C connections (A4/A5)
- **Stepper not rotating?** Check step/dir pins (2/3)
- **Wrong angles?** Adjust SERVOMIN/SERVOMAX calibration values
- **No output?** Check I2C address is 0x40

---

### Project 05: WiFi Robot v1 & v2 🤖

#### Network Setup

Edit these lines in sketch:
```cpp
const char* ssid     = "Your_WiFi_Network";
const char* password = "Your_Password";

// Your robot's IP address
IPAddress local_IP(192, 168, 1, 131);    // v1
IPAddress local_IP(192, 168, 1, 113);    // v2

// Control PC/phone IP
const char* pcIp = "192.168.1.101";      // v1
const char* pcIp = "192.168.1.100";      // v2
```

#### UDP Command Sender (Python)

Save as `robot_control.py`:
```python
#!/usr/bin/env python3
import socket
import time

ROBOT_IP = "192.168.1.131"      # Change to your robot IP
ROBOT_PORT = 5002               # v1: 5002, v2: 5003

def send_command(cmd):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.sendto(cmd.encode(), (ROBOT_IP, ROBOT_PORT))
    sock.close()
    print(f"Sent: {cmd}")
    time.sleep(0.5)

# Test sequence
commands = [
    "forward",      # Move forward
    "forward",
    "left",         # Turn left
    "stop",
    "backward",     # Move backward
    "right",        # Turn right
    "stop",
    "pump_on",      # Activate pump
    "pump_off",     # Deactivate pump
]

for cmd in commands:
    send_command(cmd)
    time.sleep(1)

print("Test complete!")
```

**Run:** `python3 robot_control.py`

#### v1 Commands

| Command | Action |
|---------|--------|
| `forward` | Motors go forward |
| `backward` | Motors go backward |
| `left` | Turn left (left motor slower) |
| `right` | Turn right (right motor slower) |
| `stop` | All motors stop |
| `pump_on` | Water pump activates |
| `pump_off` | Water pump stops |

#### v2 Additional Commands

| Command | Action |
|---------|--------|
| `mode_hold` | Disable motors (hold mode) |
| `mode_manual` | Enable manual control |
| `mode_auto` | Enable servo auto-scan |
| `scan` | Perform 3-point distance scan |

#### v2 Scan Example

Send `scan` command, receive:
```
L:25,C:20,R:15
```
- **L:** Left distance (150°):  25 cm
- **C:** Center distance (90°): 20 cm
- **R:** Right distance (30°):  15 cm

#### Serial Monitor Output

```
--- System Ready ---
Attempting WiFi connection...
WiFi connected!
IP address: 192.168.1.131
UDP Listening on port 5002

(Motor commands received via UDP)
Distance: 45.2cm
Distance: 44.8cm
```

#### Safety Features

**Automatic Fire Suppression:**
- Flame sensors continuously monitored
- Detects flame → Immediately stops motors
- Activates pump for 2 seconds
- Resumes operation after

**Testing Fire Detection:**
1. Hold lighter briefly near flame sensor
2. Robot should stop and pump
3. Wait 2 seconds for automatic recovery

#### Remote Control via Windows

Use **NetSend** or similar UDP tool:
```
netcat -u 192.168.1.131 5002
> forward
> stop
> pump_on
```

Or create batch file `robot_move.bat`:
```batch
@echo off
REM Send command to robot
powershell -Command "[System.Net.Sockets.UdpClient]::new().Send([System.Text.Encoding]::ASCII.GetBytes('%1'), [System.Text.Encoding]::ASCII.GetByteCount('%1'), '192.168.1.131', 5002)" > nul
echo Sent: %1
```

Usage: `robot_move.bat forward`

---

## Serial Communication

### Baud Rates by Project

| Project | Baud Rate | Protocol |
|---------|-----------|----------|
| 01 | 38400 | Bluetooth (HC-05) |
| 02 | 9600 | Serial (USB) |
| 03 | 115200 | Serial (ESP32) |
| 04 | 9600 | Serial (USB) |
| 05 | 115200 | UDP (WiFi) |

### Baud Rate Troubleshooting

**Symptoms:**
- Garbage characters in Serial Monitor
- Commands not recognized
- Connected but no response

**Solutions:**
1. Check code for `Serial.begin(xxxxx)`
2. Set Serial Monitor to same baud rate
3. Disconnect/reconnect device
4. Try common rates: 9600, 115200, 38400

### Error Messages

| Message | Meaning | Fix |
|---------|---------|-----|
| "Address already in use" | Port taken | Close other apps, restart IDE |
| "Line contains invalid characters" | Bad command format | Check command syntax |
| "Device timeout" | No response | Check board connection |
| "Flame detected" | Fire sensor triggered | Test sensor, avoid flame |

---

## WiFi Configuration

### Finding Your Network Details

**Windows:**
```powershell
ipconfig

# Look for:
# IPv4 Address: 192.168.x.x
# Default Gateway: 192.168.x.1
```

**Mac/Linux:**
```bash
ifconfig
# Look for inet address and gateway
```

### Setting Static IP on ESP32

```cpp
// Example configuration
IPAddress local_IP(192, 168, 1, 113);    // Robot IP
IPAddress gateway(192, 168, 1, 1);       // Router
IPAddress subnet(255, 255, 255, 0);      // Subnet mask

if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Config Failed!");
}
```

### Connecting to Hidden WiFi

```cpp
WiFi.begin(ssid, password);     // Works for hidden networks too
// Just ensure SSID is correct
```

### WiFi Troubleshooting

**Can't connect?**
- [ ] Check SSID spelling
- [ ] Verify password is correct
- [ ] Ensure WiFi is 2.4GHz (not 5GHz)
- [ ] Check router allows device connections
- [ ] Try connecting phone to same WiFi
- [ ] Reset ESP32: Hold EN button for 3 seconds

**Drops connection?**
- [ ] Move ESP32 closer to router
- [ ] Check for WiFi interference
- [ ] Update router firmware
- [ ] Add WiFi reconnect logic:
  ```cpp
  if (WiFi.status() != WL_CONNECTED) {
      WiFi.reconnect();
      delay(1000);
  }
  ```

---

## Troubleshooting

### Common Problems

#### Servo Won't Move
**Symptoms:** No response to commands
**Causes:**
- Insufficient power supply
- Wrong pin assignment
- Dead servo motor
- Damaged control line

**Solutions:**
1. Check power supply voltage (4.8-6V)
2. Verify pin numbers match sketch
3. Test with another servo
4. Use oscilloscope to check PWM signal

#### Bluetooth Not Connecting
**Symptoms:** Can't pair with module
**Causes:**
- Wrong PIN
- Module not powered
- Weak signal
- App not compatible

**Solutions:**
1. Try default PIN: 0000 or 1234
2. Check LED on Bluetooth module (should blink)
3. Get closer to module
4. Try different terminal app

#### WiFi Connection Fails
**Symptoms:** Can't connect to router
**Causes:**
- Wrong SSID/password
- WiFi band (5GHz instead of 2.4GHz)
- Router blocking device

**Solutions:**
1. Double-check credentials
2. Use 2.4GHz band only
3. Add ESP32 to whitelist if available
4. Restart router

#### Motors Not Responding
**Symptoms:** L298N driver not working
**Causes:**
- Low logic voltage
- Reversed pins
- Driver overheated
- Missing ground connection

**Solutions:**
1. Verify 5V logic supply
2. Check pin directions in code
3. Add heatsink to driver
4. Ensure common ground

#### Distance Sensor Returns Wrong Values
**Symptoms:** HC-SR04 showing incorrect distances
**Causes:**
- Reflective/absorptive surface
- Overheating
- Bent wires
- Code issues

**Solutions:**
1. Try different targets
2. Add 10-second cooldown
3. Check all connections
4. Replace sensor if damaged

### Debugging Tips

1. **Use Serial.print() liberally**
   ```cpp
   Serial.print("Servo 1: ");
   Serial.println(servoAngle);
   ```

2. **Check voltages with multimeter**
   - Logic circuits: 5V or 3.3V
   - Servo power: 5-6V
   - Motor power: 12V

3. **Verify connections with LED test**
   ```cpp
   digitalWrite(testPin, HIGH);
   delay(100);
   digitalWrite(testPin, LOW);
   ```

4. **Use binary search**
   - Disable half the code
   - Find which part fails
   - Debug that section

5. **Read datasheets**
   - Check pinout diagrams
   - Verify electrical ratings
   - Understand communication protocols

---

## Performance Optimization

### Speed Up Servo Movement
```cpp
// Reduce delay between angle changes
moveServo(servo01, target, current, 10);  // 10ms instead of 20ms
```

### Smooth Motor Control
```cpp
// Ramp up motor speed instead of on/off
for (int i = 0; i < 255; i++) {
    analogWrite(motorPin, i);
    delay(10);
}
```

### WiFi Reliability
```cpp
// Add auto-reconnect
if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, password);
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(100);
        attempts++;
    }
}
```

---

## Safety Reminders

⚠️ **Before Operating:**
- [ ] Check all connections are secure
- [ ] Verify power supply voltage/current
- [ ] Test in open space (away from people)
- [ ] Don't grab moving servos
- [ ] Keep fingers away from rotating parts
- [ ] Emergency stop should be accessible
- [ ] Fire suppression system armed (if equipped)

---

Have questions? Check the specific project README file for detailed information!
