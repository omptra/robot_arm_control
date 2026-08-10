# Robotic Arm Control System

A control system for a 6-axis robotic arm driven by an Arduino Uno R3, PCA9685 16-channel PWM servo controller, high-torque MG996R servos for primary arm links, and micro servos (SG90 / MG90) for wrist and end-effector control.

## Overview

This repository provides firmware code, wiring guidelines, and operational instructions for a 6-DOF robotic arm. Servo power is supplied by an external 5V 5A switched-mode power supply (SMPS) connected directly to the driver board terminal to handle current spikes during multi-axis motion.

The included software implements smooth motion interpolation between targets and incorporates safety software bounds on the gripper.

---

## Hardware Components & Bill of Materials

Components can be purchased from electronic suppliers such as **Robu.in** or **Robocraze**. Product link placeholders are provided below for both stores (with the robotic arm frame/hand sourced from **Amazon**).

1. **Robotic Arm Frame / Hand Kit**
   - Quantity: 1
   - Function: Physical chassis, structural brackets, and gripper mechanism.
   - Amazon Link: [Amazon Link](LINK_HERE)

2. **Arduino Uno R3**
   - Quantity: 1
   - Function: Microcontroller board running the control firmware and issuing I2C commands.
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

3. **PCA9685 16-Channel PWM Servo Driver Board**
   - Quantity: 1
   - Function: Offloads 50 Hz PWM generation from the microcontroller across servo outputs.
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

4. **MG996R Servo Motors**
   - Quantity: 3
   - Function: High-torque metal gear servos powering the primary structural joints (Base, Shoulder, Elbow).
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

5. **SG90 / MG90 Micro Servo Motors**
   - Quantity: 3
   - Function: Compact micro servos for Wrist Roll, Wrist Pitch, and Gripper actuation. MG90 / MG90S metal-gear micro servos can be used as a direct upgrade/alternative.
   - **Gear Type Note**: In standard hobby servo naming conventions, **SG** indicates plastic/nylon gearing (e.g., SG90), whereas **MG** indicates metal gearing (e.g., MG90, MG996R). Metal gears offer higher torque capacity and resistance to gear stripping under mechanical load.
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

6. **5V 5A Switched-Mode Power Supply (SMPS)**
   - Quantity: 1
   - Function: Supplies dedicated 5V power to the PCA9685 terminal block (V+) for servo power.
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

7. **Male-to-Female Jumper Wires**
   - Quantity: 1 set
   - Function: Signal connections between Arduino I2C pins, PCA9685 header pins, and ground lines.
   - Robu Link: [Robu Link](LINK_HERE)
   - Robocraze Link: [Robocraze Link](LINK_HERE)

---

## Video Guides and Setup Tutorials

Use these video resources for mechanical assembly, wiring, and software configuration:

- **Assembly Guide Video**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Step-by-step mechanical assembly of the robotic arm frame and servo horn positioning.

- **Wiring and Electrical Connection Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Wiring layout between the 5V SMPS, PCA9685 power terminal, and Arduino Uno.

- **Servo Calibration and Zeroing Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Centering servo horns prior to mechanical attachment to maintain expected zero offsets.

- **Operation and Software Setup Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Demonstrates uploading code via Arduino IDE and executing the pick-and-place task.

---

## Hardware Configuration and Wiring

### I2C Connections (Arduino Uno to PCA9685)

| Arduino Uno Pin | PCA9685 Pin | Description |
| :--- | :--- | :--- |
| A4 | SDA | I2C Data Line |
| A5 | SCL | I2C Clock Line |
| 5V | VCC | Logic Power (5V) |
| GND | GND | Common Logic Ground |

### Power Distribution

- **SMPS +5V Output** -> Connected to **PCA9685 Terminal Block (V+)**
- **SMPS GND Output** -> Connected to **PCA9685 Terminal Block (GND)**
- **Common Ground Connection**: Connect PCA9685 GND to Arduino GND so signal reference voltages align.

---

## Software Installation and Usage

### Prerequisites
- Arduino IDE (v1.8.x or v2.x)
- Required Library: `Adafruit PWM Servo Driver Library`

### Installation Steps
1. Open Arduino IDE.
2. Navigate to **Sketch** -> **Include Library** -> **Manage Libraries...**
3. Search for `Adafruit PWM Servo Driver` and install the package.
4. Open [pick_and_place.cpp](file:///c:/Users/DELL/Desktop/Work/robot_arm_control/pick_and_place.cpp) in your IDE or transfer logic into an `.ino` sketch.
5. Select **Arduino Uno** and your target port under **Tools**.
6. Compile and upload the sketch.

### Program Logic
1. **Initialization**: Establishes I2C communication with PCA9685 (`0x40`), sets frequency to 50 Hz, and moves joints to default positions.
2. **Smooth Interpolation**: `moveServoSmooth()` steps servo angles incrementally to reduce mechanical strain.
3. **Automated Sequence**: Executes automated pick, lift, base rotation, drop, and reverse home positioning.

---

## Operational Notes & Hardware Protection

- **Gripper Angle Constraint**: The software limits gripper movement (`GRIPPER_MAX_ANGLE = 75`) to avoid mechanical strain or binding on the end-effector.
- **Power Sequencing**: Turn on the 5V SMPS before or alongside the Arduino board to avoid logic resets caused by voltage drops under servo draw.
- **Pulse Width Tuning**: Min/Max pulse parameters (`SERVOMIN` = 102, `SERVOMAX` = 512) correspond to standard 1ms–2ms PWM pulse signals. Adjust in software if physical calibration varies across servo models.
