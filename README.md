# Robotic Arm Control System

A control system for a 6-axis robotic arm driven by an Arduino Uno R3, PCA9685 16-channel PWM servo controller, high-torque MG996R servos for primary arm links, and micro servos (SG90 or MG90S) for wrist and end-effector control.

## Overview

This repository provides firmware code, wiring guidelines, and operational instructions for a 6-DOF robotic arm. Servo power is supplied by an external 5V 5A switched-mode power supply (SMPS) connected directly to the driver board terminal to handle current spikes during multi-axis motion.

The included software implements smooth motion interpolation between targets and incorporates safety software bounds on the gripper.

---

## Hardware Components & Bill of Materials

You are free to purchase these components from any vendor or platform of your choice. The links provided below represent the exact parts used in this project build.

- **Vendor Availability Note**: **Robocraze** is recommended primarily for faster delivery within Bangalore, whereas **Robu.in** provides reliable delivery across India.

### 1. Robotic Arm Frame & Hand Kit
- Quantity: 1
- Description: Mechanical arm frame structure, joints, and end-effector gripper assembly.
- Amazon Link: [Buy on Amazon](https://amzn.in/d/0aBZkqDW)

### 2. Arduino Uno R3
- Quantity: 1
- Description: Microcontroller running control firmware and transmitting I2C commands to the servo driver board.
- **Important Note**: Ensure whether your selected listing includes the **USB Type-B cable**. If purchasing the bare board without a bundled cable, you must acquire a USB Type-B cable separately to flash firmware from a computer.
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/uno-smd-board-compatible-with-arduino?_pos=1&_sid=d8d68b1e8&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/arduino-uno-r3/)

### 3. PCA9685 16-Channel PWM Servo Driver Board
- Quantity: 1
- Description: Offloads 50 Hz PWM signal generation from the microcontroller via I2C interface.
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/pca9685-16-channel-servo-motor-driversoldered?_pos=1&_sid=59d16c838&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/16-channel-12-bit-pwmservo-driver-i2c-interface-pca9685-arduino-raspberry-pi/)

### 4. MG996R Servo Motors
- Quantity: 3
- Description: High-torque metal gear servos powering the primary load-bearing joints (Base, Shoulder, Elbow).
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/mg996r-servo-motor?_pos=1&_sid=9baf387c8&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/towerpro-mg996r-digital-high-torque-servo-motor/)

### 5. Micro Servo Motors (SG90 or MG90S)
- Quantity: 3
- Description: Compact micro servos for Wrist Roll, Wrist Pitch, and Gripper actuation.
- **Author Build Note**: This specific build uses **SG90 micro servos**, but you are free to use **MG90S servos** with zero issues or modifications required.
- **Gear Type Difference**:
  - **SG Series (SG90)**: Features plastic / nylon gears. Lightweight and budget-friendly.
  - **MG Series (MG90S)**: Features metal gears. Provides higher durability, resistance to mechanical wear, and better torque under load.

#### Option A: SG90 Micro Servos (Plastic Gears)
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/sg90-micro-servo-motor?_pos=1&_sid=b9a083096&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/towerpro-sg90-9gm-1-2kg-180-degree-rotation-servo-motor-good-quality/)

#### Option B: MG90S Micro Servos (Metal Gears - Recommended Alternative)
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/mg90s-servo-motor?_pos=1&_sid=ba1144eab&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/mg90s-9g-servo-metal-gear/)

### 6. 5V 5A Switched-Mode Power Supply (SMPS) & AC Plug Cable
- Quantity: 1
- Description: Delivers dedicated 5V power to the PCA9685 terminal block (V+) to handle joint motor currents without overloading the Arduino.
- **Specification Note**: A **5V 5A supply is the minimum baseline requirement** for steady multi-servo operation. You can source a 5V 5A SMPS from other suppliers if desired.
- **AC Wires & 3-Pin Plug Top**: You will need a **3-pin plug top with AC wires** to connect wall socket AC power to the SMPS input terminals (L = Live, N = Neutral, Earth/GND = Ground). Using a standard 3-pin plug top ensures safety grounding and allows easy plugging into and unplugging from wall sockets. Feel free to buy this 3-pin plug top and wire from any local electrical shop or online store.
- **Wiring Setup Video**: [Watch SMPS Connection Tutorial on YouTube](https://www.youtube.com/watch?v=aw3myKC9ZSE)
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/5v-5a-smps-power-supply-1?variant=42924666683616&country=IN&currency=INR)
- Robu Link: N/A (Not listed on Robu; can be sourced elsewhere if needed)

### 7. Jumper Wires
- Quantity: 1 set
- Description: Wire connections between Arduino I2C pins, PCA9685 logic headers, and common ground terminals.

#### Option A: Male-to-Female (M2F) Jumper Wires Only (Required for this build)
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/f2m-jumper-wires-20cm-40pcs?_pos=2&_sid=f84d54f21&_ss=r)
- Robu Link: [Buy on Robu](https://robu.in/product/male-to-female-jumper-wires-40-pcs-10cm/)

#### Option B: Complete Jumper Wire Combo Set (M2M + M2F + F2F)
- Description: Recommended if you plan to expand your setup, use breadboards, or work on future prototyping projects.
- Robocraze Link: [Buy on Robocraze](https://robocraze.com/products/jumper-wire-set-m2m-m2f-f2f-40-pcs-each?_pos=1&_sid=f84d54f21&_ss=r)
- Robu Link: N/A (Combo set not available on Robu)

---

## Video Guides & External Reference Tutorials

These general video resources by community creators cover mechanical assembly, wiring concepts, and operational setups. You can use these videos as visual references for constructing your arm and modify your robotic arm setup to perform whatever custom routines or tasks you desire.

1. **Robotic Arm Reference Guide 1**
   - Video Link: [Watch on YouTube](https://www.youtube.com/watch?v=ZEir102PxJ8)
   - Description: General overview covering arm assembly, servo positioning, and control setups.

2. **Robotic Arm Reference Guide 2**
   - Video Link: [Watch on YouTube](https://www.youtube.com/watch?v=c6mrcNEFBoA)
   - Description: Comprehensive tutorial detailing hardware interconnections and operational demonstrations.

3. **Robotic Arm Reference Guide 3**
   - Video Link: [Watch on YouTube](https://www.youtube.com/watch?v=_B3gWd3A_SI)
   - Description: Walkthrough demonstrating servo wiring, driver connections, and arm control concepts.

---

## Hardware Configuration and Wiring

### I2C Connections (Arduino Uno to PCA9685)

Connect the Arduino Uno logic and I2C lines directly to the header pins on the PCA9685 driver board:

- **Arduino SDA** -> Connected to **PCA9685 SDA**
- **Arduino SCL** -> Connected to **PCA9685 SCL**
- **Arduino 5V** -> Connected to **PCA9685 VCC** *(Logic power for the PCA9685 board)*
- **Arduino GND** -> Connected to **PCA9685 GND** *(Common ground reference)*

| Arduino Uno Pin | PCA9685 Header Pin | Description |
| :--- | :--- | :--- |
| SDA | SDA | I2C Data Line |
| SCL | SCL | I2C Clock Line |
| 5V | VCC | 5V Driver Logic Power |
| GND | GND | Common Logic Ground |

### Power Distribution

- **AC Mains Connection**: Wire a **3-pin plug top** with AC wires (Live, Neutral, Earth/Ground) to the SMPS input screw terminals. Using a 3-pin plug top ensures safety grounding and enables quick plugging and unplugging from wall sockets.
- **SMPS +5V Output** -> Connected to **PCA9685 Green Screw Terminal (V+)**
- **SMPS GND Output** -> Connected to **PCA9685 Green Screw Terminal (GND)**
- **Critical Wiring Warning**: Connect the external 5V 5A power supply lines ONLY to the **green 2-pin screw terminal block located at the top-middle of the PCA9685 board** (as shown in the diagram below). Do **NOT** wire the main power supply into any other `V+` or `GND` header pins on the side of the board.
- **Common Ground Connection**: Connect PCA9685 GND to Arduino GND so signal reference voltages align.
- **SMPS Wiring Tutorial**: For detailed visual instructions on connecting the 5V 5A SMPS to AC mains and the PCA9685 driver, refer to this video guide: [Watch SMPS Connection Guide on YouTube](https://www.youtube.com/watch?v=aw3myKC9ZSE)

### PCA9685 Board Wiring Diagram

![PCA9685 Board Wiring Diagram](./pca9685_circuit_diagram.jpg)

> **Wiring Reference**: As illustrated in the diagram above, external 5V power from the SMPS must be wired directly into the **green 2-pin screw terminal block at the top middle of the board**, not the secondary side header pins.

---

## Verifying I2C Communication

Before physically assembling the arm or running the main firmware, verify that your wiring is correct by checking that the Arduino and PCA9685 are communicating properly over I2C.

### C++ I2C Scanner Code

```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200); // 115200 baud rate
  while (!Serial);
  Serial.println("\nI2C Scanner Initializing...");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Scanning I2C bus...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    }
  }

  if (nDevices == 0) {
    Serial.println("No I2C devices found. Check SDA/SCL wiring and VCC/GND connections.");
  } else {
    Serial.println("I2C Scan Complete.\n");
  }

  delay(5000);
}
```

### How to Check via Arduino IDE Serial Monitor
1. Upload the code above to your Arduino Uno.
2. Open the Serial Monitor in Arduino IDE (**Tools** -> **Serial Monitor** or `Ctrl + Shift + M`).
3. In the bottom-right corner dropdown menu of the Serial Monitor, select **115200 baud**.
4. You will see live I2C bus scan updates every 5 seconds.

> **Expected Output**: When connected properly, the Serial Monitor (at **115200 baud**) will display:  
> `I2C device found at address 0x40 !` (Default PCA9685 driver address).

---

## Physical Assembly — 90° Servo Alignment (Do This Before Attaching Arm Links)

Keep your Arduino Uno and PCA9685 powered ON and running the alignment sketch below while attaching mechanical arm links and screwing down servo horns.

If you mount arm links onto unpowered servos or at random angles, operating the arm later will cause the motors to hit physical end-stops, resulting in loud **gear-grinding sounds**, jammed mechanical joints, or stripped gears.

> **Note on Channels**: Channel assignments in the code below (CH0 to CH5) are examples. Channels may vary depending on which header port on the PCA9685 board you plug each servo motor into.

### C++ Alignment & Zeroing Code

```cpp
/*
  90-Degree Servo Alignment & Calibration Sketch
  -----------------------------------------------
  Run this sketch while attaching mechanical limbs and servo horns.
  This holds all structural servos at 90 degrees (neutral center)
  and keeps the gripper within its 0 to 75 degree mechanical limit.
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN 102 // Pulse length for 0 degrees
#define SERVOMAX 512 // Pulse length for 180 degrees

// Example channel mapping (Adjust channel numbers based on your PCA9685 wiring)
#define BASE_CH        0 // MG996R (Base rotation)
#define SHOULDER_CH    1 // MG996R (Shoulder lift)
#define ELBOW_CH       2 // MG996R (Elbow joint)
#define WRIST_ROLL_CH  3 // SG90 / MG90S (Wrist rotation)
#define WRIST_PITCH_CH 4 // SG90 / MG90S (Wrist tilt)
#define GRIPPER_CH     5 // SG90 / MG90S (Gripper claw: MUST be 0-75 deg MAX)

int angleToPulse(int angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

void setup() {
  pwm.begin();
  pwm.setPWMFreq(50); // 50 Hz servo refresh rate
  delay(10);

  // Hold all major arm joints at 90 degrees (neutral position)
  pwm.setPWM(BASE_CH, 0, angleToPulse(90));
  pwm.setPWM(SHOULDER_CH, 0, angleToPulse(90));
  pwm.setPWM(ELBOW_CH, 0, angleToPulse(90));
  pwm.setPWM(WRIST_ROLL_CH, 0, angleToPulse(90));
  pwm.setPWM(WRIST_PITCH_CH, 0, angleToPulse(90));

  // Gripper: Set to 0 degrees open (DO NOT exceed 75 degrees max for gripper)
  pwm.setPWM(GRIPPER_CH, 0, angleToPulse(0));
}

void loop() {
  // Keep holding neutral 90-degree positions continuously during physical assembly
}
```

---

## Software Installation and Usage

### Prerequisites
- **Arduino IDE**
- **Required Libraries**:
  - `Adafruit PWM Servo Driver Library` (Author: **Adafruit**)
  - `Wire` (Built-in standard library, Author: **Arduino**)

### Installation Steps
1. Open **Arduino IDE**.
2. Navigate to **Sketch** -> **Include Library** -> **Manage Libraries...**
3. Search for `Adafruit PWM Servo Driver` by **Adafruit** and click **Install**.
4. Open [`pick_and_place.cpp`](./pick_and_place.cpp) in your IDE (or copy logic into an `.ino` sketch file).
5. Under **Tools**, configure the target board settings:
   - **Board**: `Arduino Uno`
   - **Port**: Select your connected COM port
   - **Programmer**: Select `Arduino as ISP`
6. Click **Upload** to compile and flash the firmware to your Arduino Uno.

### Program Logic
1. **Initialization**: Establishes I2C communication with PCA9685 (`0x40`), sets frequency to 50 Hz, and moves joints to default positions.
2. **Smooth Interpolation**: `moveServoSmooth()` steps servo angles incrementally to reduce mechanical strain.
3. **Automated Sequence**: Executes automated pick, lift, base rotation, drop, and reverse home positioning.

---

## Operational Notes & Hardware Protection

- **Gripper Angle Constraint**: The gripper mechanism physically cannot exceed **75 degrees**. Software must strictly constrain gripper targets to `0° - 75°` (`GRIPPER_MAX_ANGLE = 75`) to avoid mechanical binding and servo burn-out.
- **Power Sequencing**: Turn on the 5V SMPS before or alongside the Arduino board to avoid logic resets caused by voltage drops under servo draw.
- **Pulse Width Tuning**: Min/Max pulse parameters (`SERVOMIN` = 102, `SERVOMAX` = 512) correspond to standard 1ms–2ms PWM pulse signals. Adjust in software if physical calibration varies across servo models.
