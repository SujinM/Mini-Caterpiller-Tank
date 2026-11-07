# Keyestudio Mini Caterpillar Tank Robot V3.0 (KS0555) & ESP32-S3 Display Documentation

Comprehensive technical reference, hardware pinouts, component breakdown, and official resource documentation for the **Keyestudio Mini Caterpillar Tank Robot V3.0 (Kit KS0555)** and the attached **Waveshare ESP32-S3-Touch-LCD-3.49** display subsystem.

---

## 1. Device Overview

| Parameter | Main Robot Platform | Smart Display Subsystem |
| :--- | :--- | :--- |
| **Product Name** | Keyestudio Mini Caterpillar Tank Robot V3.0 | Waveshare ESP32-S3-Touch-LCD-3.49 |
| **Product SKU / Model** | **KS0555** | ESP32-S3-Touch-LCD-3.49 (Rev V2) |
| **Main Controller** | Keyestudio V4.0 (ATmega328P / Arduino Uno R3) | ESP32-S3 (Xtensa® 32-bit LX7 dual-core @ 240MHz) |
| **Operating Voltage** | 5V Logic (7.4V Battery Pack) | 3.3V Logic (5V USB-C input) |
| **Motor Driver** | Dual H-bridge driver (HR8833 / TB6612 compatible) | N/A |
| **Primary Display** | 8×16 AiP1640 LED Dot Matrix Facial Expression Board | 3.49" QSPI Touch Screen (172×640, AXS15231B) |
| **Wireless Control** | Bluetooth BLE (HM-10 / BT24) + Infrared Remote | 2.4 GHz Wi-Fi (802.11 b/g/n) + Bluetooth 5.0 LE |

---

## 2. Official Website Links & Documentation Resources

### Keyestudio KS0555 Tank Robot
* **Official Product Page:** [Keyestudio Mini Caterpillar Tank Robot V3.0](https://www.keyestudio.com/products/keyestudio-mini-caterpillar-tank-robot-v30-for-arduino-robot-kit-stem-education)
* **Online Tutorial & Wiki (ReadTheDocs):** [KS0555 ReadTheDocs User Manual](https://keyestudio-ks0555-mini-caterpillar-tank-robot.readthedocs.io/)
* **Official File Server / Manual:** [Keyestudio KS0555 Wiki Documentation](https://fs.keyestudio.com/KS0555)
* **Official GitHub Repository:** [keyestudio/KS0555-Keyestudio-Mini--Caterpillar-Tank-Robot](https://github.com/keyestudio/KS0555-Keyestudio-Mini--Caterpillar-Tank-Robot)
* **Arduino Sample Projects Archive:**
  - *Project 01-02:* Basic I/O & PWM
  - *Project 07:* 3-Way Line Tracking
  - *Project 08:* Ultrasonic Obstacle Avoidance & Servo Sweeping
  - *Project 09:* 8×16 Facial Expression LED Dot Matrix
  - *Project 10:* Light Following (Photoresistors)
  - *Project 11:* IR Remote Control
  - *Project 12:* Bluetooth App Multi-Function Control

### Waveshare ESP32-S3 Touch LCD 3.49"
* **Product Wiki & Hardware Manual:** [Waveshare ESP32-S3-Touch-LCD-3.49 Wiki](https://www.waveshare.com/wiki/ESP32-S3-Touch-LCD-3.49)
* **GitHub Repository:** [Waveshare ESP32-S3-Touch-LCD-3.49 Demo Code](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-3.49)

---

## 3. Robot Pin Details (Keyestudio V4.0 / Arduino Uno Shield)

The KS0555 expansion shield maps all sensors, motor drivers, and modules to standard Arduino Uno header pins:

### Motor & Drive System
| Function | Arduino Pin | Description | Logic / Signal |
| :--- | :---: | :--- | :--- |
| **Right Motor Direction (`MR_Ctrl`)** | `D2` | Sets forward/reverse direction for right track | `HIGH` / `LOW` |
| **Right Motor Speed (`MR_PWM`)** | `D5` | PWM speed control for right motor | PWM (`0`–`255`) |
| **Left Motor Direction (`ML_Ctrl`)** | `D4` | Sets forward/reverse direction for left track | `HIGH` / `LOW` |
| **Left Motor Speed (`ML_PWM`)** | `D6` | PWM speed control for left motor | PWM (`0`–`255`) |

### Facial Expression LED Matrix (8×16 Dot Matrix)
| Pin Label | Arduino Pin | Description | Protocol |
| :--- | :---: | :--- | :--- |
| **SDA (Data)** | `A4` | Data serial input for AiP1640 driver | Software Two-Wire Bus |
| **SCL (Clock)** | `A5` | Clock input for AiP1640 driver | Software Two-Wire Bus |
| **VCC** | `5V` | Power supply (+5V) | Power |
| **GND** | `GND` | Ground | Ground |

### Ultrasonic & Sensor Pan Servo
| Sensor / Peripheral | Arduino Pin | Description |
| :--- | :---: | :--- |
| **Ultrasonic Trigger (`Trig`)** | `D12` | 10µs trigger pulse output |
| **Ultrasonic Echo (`Echo`)** | `D13` | Pulse width return for distance calculation |
| **Servo Motor Signal** | `D10` | PWM signal to pan ultrasonic sensor (0°–180°) |

### Infrared & Line Tracking Sensors
| Sensor Module | Arduino Pin | Description |
| :--- | :---: | :--- |
| **IR Receiver (`RECV_PIN`)** | `D3` | Integrated 38kHz infrared remote control receiver |
| **Left Line Tracker (`L_pin`)** | `D11` | Infrared reflectance line sensor (Left) |
| **Middle Line Tracker (`M_pin`)** | `D7` | Infrared reflectance line sensor (Center) |
| **Right Line Tracker (`R_pin`)** | `D8` | Infrared reflectance line sensor (Right) |

### Light Following Photoresistors
| Sensor | Arduino Pin | Description |
| :--- | :---: | :--- |
| **Left Photocell** | `A1` | Analog voltage proportional to ambient light |
| **Right Photocell** | `A2` | Analog voltage proportional to ambient light |

### Communication & Status
| Interface | Arduino Pin | Description |
| :--- | :---: | :--- |
| **Bluetooth RX** | `D0` (`RX`) | Connects to Bluetooth module TX |
| **Bluetooth TX** | `D1` (`TX`) | Connects to Bluetooth module RX |
| **Onboard Test LED** | `D13` | Built-in Arduino status LED |

---

## 4. ESP32-S3 Display Subsystem Pin Details

Configured in `Display/ESP32_Project/include/config.h`:

| Function | ESP32 GPIO | Description |
| :--- | :---: | :--- |
| **LCD CS** | `GPIO 9` | SPI Chip Select |
| **LCD SCLK** | `GPIO 10` | SPI Clock |
| **LCD D0** | `GPIO 11` | QSPI Data line 0 |
| **LCD D1** | `GPIO 12` | QSPI Data line 1 |
| **LCD D2** | `GPIO 13` | QSPI Data line 2 |
| **LCD D3** | `GPIO 14` | QSPI Data line 3 |
| **LCD Reset (`RST`)** | `GPIO 21` | Hardware display reset |
| **LCD Backlight (`BL`)** | `GPIO 42` | Backlight enable (Active-LOW: `LOW` = ON) |
| **Touch SDA** | `GPIO 17` | AXS15231 Capacitive touch I2C Data (`0x3B`) |
| **Touch SCL** | `GPIO 18` | AXS15231 Capacitive touch I2C Clock |
| **IMU SDA** | `GPIO 47` | QMI8658 6-Axis IMU I2C Data (`0x6B`) |
| **IMU SCL** | `GPIO 48` | QMI8658 6-Axis IMU I2C Clock |

---

## 5. Components Available in the Robot Kit

### 1. Actuators & Motors
- **2× DC Geared Motors:** High-torque micro DC motors with output gearboxes.
- **1× 9G Micro Servo Motor:** Mounts to the ultrasonic bracket to pan left/right.

### 2. Sensors & Input Modules
- **HC-SR04 Ultrasonic Module:** Measures distance from 2cm to 400cm for collision avoidance.
- **3-Channel Line Tracking Module:** Integrated phototransistors/IR emitters for black line following.
- **2× Photoresistors (LDRs):** Detects light intensity to allow light-following mode.
- **38kHz Infrared Receiver:** Decodes NEC protocol commands from the handheld IR remote.

### 3. Display & Feedback
- **8×16 LED Dot Matrix Display:** AIP1640-driven panel showing custom facial expressions, smileys, and status arrows.
- **Optional Smart Display:** Waveshare 3.49" QSPI Capacitive Touch Screen (172×640) with ESP32-S3 controller.
- **Active / Passive Buzzer Module:** Produces alert tones, startup beeps, and musical tunes.

### 4. Communication Modules
- **Bluetooth BLE Module (HM-10 / BT24):** 2.4 GHz wireless communication with iOS/Android mobile apps.
- **IR Remote Controller:** 21-key wireless handheld remote.

### 5. Chassis & Mechanics
- **2× Heavy-Duty Rubber Caterpillar Tracks:** Continuous belt treads for climbing and off-road traction.
- **2× Drive Wheels & 4× Idler/Guide Wheels:** Plastic moulded wheels with bearing fixings.
- **Laser-Cut Acrylic Chassis Plates:** Transparent/blue protective mounting frame.
- **Battery Compartment:** Dual 18650 Li-ion battery holder (7.4V nominal output) with power switch.

---

## 6. Software Architecture in This Workspace

```
Mini Caterpiller Tank/
├── README.md                      # Complete system documentation (this file)
├── Program/                       # Arduino UNO Robot Firmware
│   ├── Program.ino                # Main application loop & command interpreter
│   ├── MotorControl.h             # Motor driver pin definitions & speed prototypes
│   ├── MotorControl.cpp           # Motor direction, PWM, and self-test routines
│   ├── MatrixDisplay.h            # 8x16 smiling face patterns & display API
│   ├── MatrixDisplay.cpp          # AiP1640 two-wire driver implementation
│   ├── RobotBluetooth.h           # Bluetooth module driver, fail-safe & telemetry
│   └── RobotBluetooth.cpp         # Hardware serial watchdog & packet parser
│
└── Display/ESP32_Project/         # PlatformIO ESP32-S3 Touch Display Firmware
    ├── platformio.ini             # Hardware specs, PSRAM (OPI), libraries & flags
    ├── include/
    │   ├── config.h               # Pinout definitions for QSPI LCD, Touch, and IMU
    │   └── colors.h               # Color palette definitions
    └── src/
        ├── main.cpp               # ESP32 application lifecycle & rendering loop
        ├── bsp/                   # Board Support Packages (Display, Touch, IMU, WiFi, BLE Robot)
        │   ├── bsp_ble_robot.h    # BLE Central controller for wireless robot commands
        │   └── bsp_ble_robot.cpp  # BLE client scanning, service discovery & UART TX
        └── ui/                    # LVGL 4-Deck UI Engine (SYS | TANK | AI | CTRL)
```

---

## 7. How to Upload Firmware

### Uploading Tank Robot Code (`Program.ino`)
1. Open **Arduino IDE**.
2. Go to **File $\rightarrow$ Open** and choose `Program/Program.ino`.
3. Select **Tools $\rightarrow$ Board $\rightarrow$ Arduino AVR Boards $\rightarrow$ Arduino Uno**.
4. Select the matching **Port** (e.g., `COM3`).
5. Click **Upload** (`Ctrl + U`).

### Uploading ESP32 Display Code (`platformio.ini`)
1. Open VS Code with the **PlatformIO IDE** extension installed.
2. Open the folder `Display/ESP32_Project`.
3. Connect the ESP32-S3 via a USB-C data cable.
4. Click the **PlatformIO Upload** arrow ($\rightarrow$) on the bottom status bar or run:
   ```bash
   pio run --target upload
   ```
