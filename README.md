# Robotic Arm Control System

A control system for a 6-axis robotic arm using an Arduino Uno R3, PCA9685 16-channel PWM driver, high-torque MG996R servos for major structural joints, and SG90 micro servos for wrist and gripper movement.

## Overview

This repository provides the complete control code, wiring specification, and setup instructions for operating a 6-DOF robotic arm. Power distribution is handled separately via a dedicated 5V 5A switched-mode power supply (SMPS) to satisfy current demands during multi-servo operation.

The control software features smooth position transitions to eliminate abrupt movement spikes and enforces safety angle constraints on the gripper mechanism.

---

## Hardware Components and Bill of Materials

Below is the required hardware list for building and operating the robot arm. Product links can be filled into the brackets below:

1. **Arduino Uno R3**
   - Quantity: 1
   - Function: Primary microcontroller running control routines and transmitting I2C commands.
   - Product Link: [Product Link](LINK_HERE)

2. **PCA9685 16-Channel PWM Servo Driver Board**
   - Quantity: 1
   - Function: Generates precise 50 Hz PWM signals across all 6 servo channels via I2C interface.
   - Product Link: [Product Link](LINK_HERE)

3. **MG996R Metal Gear Servo Motors**
   - Quantity: 3
   - Function: High-torque actuation for Base (CH0), Shoulder (CH2), and Elbow (CH8).
   - Product Link: [Product Link](LINK_HERE)

4. **SG90 Micro Servo Motors**
   - Quantity: 3
   - Function: Lightweight actuation for Wrist Roll (CH10), Wrist Pitch (CH13), and Gripper (CH15).
   - Product Link: [Product Link](LINK_HERE)

5. **5V 5A Switched-Mode Power Supply (SMPS)**
   - Quantity: 1
   - Function: Direct power supply to the PCA9685 terminal block for servo power line (V+).
   - Product Link: [Product Link](LINK_HERE)

6. **Male-to-Female Jumper Wires**
   - Quantity: 1 set
   - Function: Interconnecting Arduino pins to PCA9685 signal header pins and common ground lines.
   - Product Link: [Product Link](LINK_HERE)

---

## Video Guides and Setup Tutorials

Use these video resources for mechanical assembly, electrical wiring, and operational tuning:

- **Assembly Guide Video**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Step-by-step mechanical assembly of the arm frame and servo horn installation.

- **Wiring and Electrical Connection Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Demonstrates proper wiring from SMPS to PCA9685 terminal block and Arduino I2C lines.

- **Servo Calibration and Zeroing Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Instructs how to zero servos before attaching mechanical arm links.

- **Operation and Software Setup Guide**
  - Video Link: [Watch Video](LINK_HERE)
  - Description: Demonstrates uploading firmware and running the pick-and-place automation routine.

---

## Hardware Configuration and Wiring

### I2C Connections (Arduino Uno to PCA9685)

| Arduino Uno Pin | PCA9685 Pin | Description |
| :--- | :--- | :--- |
| A4 | SDA | I2C Data Line |
| A5 | SCL | I2C Clock Line |
| 5V | VCC | Logic Power (5V) |
| GND | GND | Common Logic Ground |

### Power Supply Connections

- **SMPS +5V Output** -> Connected to **PCA9685 Blue Power Terminal Block (V+)**
- **SMPS GND Output** -> Connected to **PCA9685 Blue Power Terminal Block (GND)**
- **Common Ground**: Ensure a wire connects PCA9685 GND to Arduino GND so signal reference voltages align.

### Servo Channel Assignment Table

| Channel | Servo Type | Joint Function | Range of Motion | Notes |
| :--- | :--- | :--- | :--- | :--- |
| Channel 0 | MG996R | Base Rotation | 0° to 180° | Main rotation axis |
| Channel 2 | MG996R | Shoulder | 0° to 180° | Main lift joint |
| Channel 8 | MG996R | Elbow | 0° to 180° | Forearm extension joint |
| Channel 10 | SG90 | Wrist Roll | 0° to 180° | Hand rotation |
| Channel 13 | SG90 | Wrist Pitch | 0° to 180° | Hand tilt |
| Channel 15 | SG90 | Gripper / End Effector | 0° to 75° | Restricted by software safety limit |

---

## Software Installation and Usage

### Prerequisites
- Arduino IDE (v1.8.x or v2.x)
- Required Library: `Adafruit PWM Servo Driver Library`

### Installation Steps
1. Open Arduino IDE.
2. Go to **Sketch** -> **Include Library** -> **Manage Libraries...**
3. Search for `Adafruit PWM Servo Driver` and click **Install**.
4. Open [pick_and_place.cpp](file:///c:/Users/DELL/Desktop/Work/robot_arm_control/pick_and_place.cpp) in your IDE or copy its contents into an `.ino` sketch file.
5. Select your board (**Arduino Uno**) and proper COM port under **Tools**.
6. Upload the program.

### Program Flow
1. **Initialization**: Connects to PCA9685 at I2C address `0x40`, sets PWM frequency to 50 Hz, and moves all joints to home position (90° for arm joints, 0° for gripper).
2. **Smooth Interpolation**: The `moveServoSmooth()` function increments joint angles step-by-step with configured delays to avoid harsh mechanical shock.
3. **Pick and Place Routine**: Moves arm to pick location, closes gripper, raises object, rotates base to place location, lowers arm, opens gripper, and reverses the sequence.

---

## Operational Guidelines & Safety Warnings

- **Gripper Safety Constraint**: `GRIPPER_MAX_ANGLE` is set to `75`. Exceeding this angle may cause mechanical jamming or strip the SG90 nylon gears.
- **Power Order**: Connect the external 5V 5A SMPS power supply before initializing the Arduino to prevent voltage drops or board resets when servos draw current.
- **Mechanical Tuning**: Pulse width bounds `SERVOMIN` (102) and `SERVOMAX` (512) correspond to typical 1ms - 2ms servo control pulses. Adjust these in code if your specific servos require minor calibration.
