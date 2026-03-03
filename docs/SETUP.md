# Setup Guide

## Installation Steps

### 1. Download & Install Arduino IDE

#### Option A: Arduino IDE 2.0 (Recommended)
1. Visit [arduino.cc/en/software](https://arduino.cc/en/software)
2. Download Arduino IDE 2.0 for your OS (Windows/Mac/Linux)
3. Run the installer and follow prompts
4. Launch Arduino IDE

#### Option B: Arduino IDE 1.8.x (Legacy)
1. Visit [arduino.cc/en/software/older_releases](https://www.arduino.cc/en/software/OldSoftwareReleases)
2. Download version 1.8.x
3. Install and launch

### 2. Configure Board Support

#### For Arduino Uno/Nano (Usually pre-installed)
- **Tools > Board > Arduino AVR Boards > Arduino Uno** (or Nano)

#### For ESP32
1. Open **File > Preferences**
2. In "Additional Boards Manager URLs" add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Click **Tools > Board > Board Manager**
4. Search for "ESP32" by Espressif Systems
5. Click Install (version 2.0.0+)
6. Select your board: **Tools > Board > ESP32 > ESP32 Dev Module**

### 3. Install Required Libraries

#### Via Library Manager (Recommended)
1. Open **Sketch > Include Library > Manage Libraries**
2. Search for and install:

**Essential Libraries:**
- `Servo` (usually pre-installed)
- `SoftwareSerial` (usually pre-installed)

**Optional (by project):**
- `ESP32Servo` - For Project 03 & 05v2
- `Adafruit PWM Servo Driver` - For Project 04
- `WiFi` - Built-in for ESP32

#### Via ZIP File
1. Download library as ZIP
2. **Sketch > Include Library > Add .ZIP Library**
3. Select the downloaded ZIP file

### 4. Select COM Port

1. Connect your board via USB cable
2. Go to **Tools > Port**
3. Select appropriate port:
   - **COM3, COM4, etc.** (Windows)
   - **/dev/ttyUSB0**, **/dev/tty.usbserial-** (Linux/Mac)

### 5. Install CH340 Driver (if needed)

Some clone boards use CH340 USB chip:
1. If device doesn't appear in Port menu
2. Download CH340 driver from [WCH.CN](http://wch.cn/downloads/ch341ser_exe.html)
3. Install the driver
4. Restart Arduino IDE
5. Reconnect board

---

## Project-Specific Setup

### Project 01: 6-Servo Robotic Arm with Bluetooth

**Prerequisites:**
- Arduino Uno/Nano
- 6x Servo Motors (MG90S recommended)
- HC-05 Bluetooth Module
- Power supply (5V, 2-3A)

**Setup Steps:**
1. Install TL above
2. Connect hardware according to [circuit_diagrams.md](circuit_diagrams.md)
3. Select **Board: Arduino Uno** or **Arduino Nano**
4. Select appropriate **Port**
5. Open `RoboticArm_6Servo_Bluetooth.ino`
6. Click **Sketch > Upload** (or Ctrl+U)
7. Monitor output: **Tools > Serial Monitor** (Baud: 9600)

**Verification:**
- Servos should move to initial positions
- Bluetooth module should indicate ready status

### Project 02: Simple 3-Servo Arm

**Prerequisites:**
- Any Arduino board
- 3x Servo Motors
- USB connection

**Setup Steps:**
1. Complete general setup above
2. Connect 3 servos to pins 9, 10, 11
3. Open `SimpleArm_3Servo.ino`
4. Upload to board
5. Open **Tools > Serial Monitor** at 9600 baud
6. Send commands: `9,90` then press Enter

### Project 03: Servo Test (ESP32)

**Prerequisites:**
- ESP32 Dev Board
- 1x Servo Motor
- USB cable

**Setup Steps:**
1. Install ESP32 board support (see section 2 above)
2. Select **Board: ESP32 Dev Module**
3. Select **Port: COM[X]** (ESP32 connected)
4. Connect servo to GPIO 15
5. Open `ServoTest_ESP32.ino`
6. Click **Upload**
7. Open **Serial Monitor** at 115200 baud
8. Watch servo sweep from 45° → 90° → 135° → 90°

### Project 04: Stepper Motor Control

**Prerequisites:**
- Arduino board
- PCA9685 PWM Servo Driver
- Stepper motor + driver
- Up to 6 servo motors
- I2C pull-up resistors (if not on board)

**Setup Steps:**
1. Complete general setup
2. Install `Adafruit PWM Servo Driver` library
3. Verify I2C connections (A4=SDA, A5=SCL)
4. Open `StepperMotor_Control.ino`
5. Upload to board
6. Open **Serial Monitor** at 9600 baud
7. Watch servo sequences and stepper movement

**Troubleshooting I2C:**
- If "not found" error, verify connections
- Use this I2C scanner to find address:
  ```cpp
  #include <Wire.h>
  void setup() {
    Wire.begin();
    Serial.begin(9600);
  }
  void loop() {
    for(byte i=8; i<120; i++) {
      Wire.beginTransmission(i);
      if(Wire.endTransmission()==0) {
        Serial.print("Found device at 0x");
        Serial.println(i, HEX);
      }
    }
    delay(5000);
  }
  ```

### Project 05: WiFi Robot

**Prerequisites:**
- ESP32 Dev Board
- 2x DC Motors + L298N driver
- HC-SR04 Distance Sensor
- HC-05 or HC-06 Bluetooth (optional)
- 2x Flame Sensors (IR)
- Pump with relay
- 12V battery
- WiFi network

**Setup Steps:**

1. **Board Selection:**
   - Go to **Tools > Board > ESP32 > ESP32 Dev Module**

2. **WiFi Configuration:**
   - Edit SSID and password in sketch:
   ```cpp
   const char* ssid     = "your_network_name";
   const char* password = "your_password";
   ```

3. **IP Configuration:**
   - Set static IP (if desired):
   ```cpp
   IPAddress local_IP(192, 168, 1, 113);    // Your robot's IP
   IPAddress gateway(192, 168, 1, 1);       // Your router IP
   const char* pcIp = "192.168.1.100";      // Control PC IP
   ```

4. **Upload:**
   - Select appropriate **Port**
   - Click **Upload**

5. **Testing:**
   - Open **Serial Monitor** at **115200 baud**
   - Watch for WiFi connection message
   - Verify IP address displayed
   - Test UDP commands using Python script or UDP sender tool

**UDP Control Script (Python Example):**
```python
import socket

# Configuration
ROBOT_IP = "192.168.1.113"
ROBOT_PORT = 5003
commands = ["forward", "backward", "left", "right", "stop"]

def send_command(cmd):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.sendto(cmd.encode(), (ROBOT_IP, ROBOT_PORT))
    sock.close()
    print(f"Sent: {cmd}")

# Send commands
for cmd in commands:
    send_command(cmd)
    time.sleep(1)
```

---

## Library Installation Details

### Installing Adafruit PWM Servo Driver

```
1. Open Sketch > Include Library > Manage Libraries
2. Search: "Adafruit PWM Servo Driver"
3. By Adafruit Industries
4. Click Install
5. Wait for dependencies to install
6. Use: #include <Adafruit_PWMServoDriver.h>
```

### Installing ESP32Servo for ESP32

```
1. Open Sketch > Include Library > Manage Libraries
2. Search: "ESP32Servo"
3. By Kevin Harrington
4. Click Install
5. Use: #include <ESP32Servo.h>
```

---

## Troubleshooting Setup Issues

### "Board not found" error
**Solution:**
- Check USB cable (USB data cable, not power-only)
- Install CH340 driver (for clone boards)
- Restart Arduino IDE
- Try different USB port

### "COM port greyed out"
**Solution:**
- Connect Arduino via USB
- Windows: Device Manager > COM & LPT ports
- Install driver if needed
- Restart IDE

### "Upload failed" / "Compilation error"
**Solution:**
- Check selected board type
- Verify IDE version compatibility
- Update libraries: Sketch > Include Library > Manage Libraries
- Try removing custom code and uploading blank sketch

### "Can't find library"
**Solution:**
- Install via Library Manager (preferred)
- Check import statements match library name
- Restart IDE after installation
- Verify no typos in #include

### WiFi connection fails on ESP32
**Solution:**
- Check SSID and password spelling
- Verify WiFi is 2.4GHz (ESP32 needs 2.4GHz, not 5GHz)
- Check router allows device connections
- Try connecting phone to same WiFi to verify connectivity

### Serial Monitor shows garbage
**Solution:**
- Change baud rate to match code:
  - Arduino/HC-05: 9600 or 38400
  - ESP32: 115200
- Check USB cable integrity

---

## Next Steps

1. **Choose a project** from the sketches folder
2. **Connect hardware** according to circuit diagrams
3. **Upload code** to your board
4. **Open Serial Monitor** for debugging output
5. **Test functionality** with your specific hardware
6. **Refer to specific README** for command/usage details

- [6-Servo Arm](../sketches/01_RoboticArm_6Servo_Bluetooth/README.md)
- [3-Servo Simple](../sketches/02_SimpleArm_3Servo/README.md)
- [Servo Test](../sketches/03_ServoTest_ESP32/README.md)
- [Stepper Control](../sketches/04_StepperMotor_Control/README.md)
- [WiFi Robot](../sketches/05_WiFiRobot_Versions/README_v1.md)

---

## Testing Checklist

- [ ] Board appears in Port menu
- [ ] Sketch uploads without errors
- [ ] Serial Monitor opens at correct baud rate
- [ ] Servos respond to commands
- [ ] Motors move in correct direction
- [ ] Bluetooth/WiFi connects successfully
- [ ] Sensors return reasonable values
- [ ] All components receive power
