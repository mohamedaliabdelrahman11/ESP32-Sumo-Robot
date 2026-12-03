
# ESP32 4-Wheel Sumo Robot

## Project Overview

This project presents the design and implementation of a 4-Wheel Sumo Robot controlled wirelessly using an ESP32 development board and a PlayStation 4 (DualShock 4) controller.

The robot uses four DC gear motors to provide movement in different directions, while two BTS7960 motor drivers control the motors.

The system allows the user to control the robot's movement and speed through the wireless controller.


## Components Used

The project was built using the following hardware components:

1. ESP32-WROOM-32 Development Board.
2. 4 × 12V DC Gear Motors (25GA370).
3. 2 × BTS7960 Motor Driver Modules.
4. LM2596 DC-DC Buck Converter.
5. Rechargeable Battery Pack.
6. PlayStation 4 (DualShock 4) Controller.
7. Robot Chassis with Four Wheels.
8. Connecting Wires.

## Software and Tools

- Arduino IDE.
- ESP32 Board Package.
- PS4 Controller Library.
- C/C++ Programming Language.

## Hardware Connections

### 1. ESP32 to BTS7960 Motor Drivers

The ESP32 is responsible for sending PWM control signals to the BTS7960 motor driver modules.

**Left Motor Driver:**
- GPIO 25 → RPWM
- GPIO 26 → LPWM

**Right Motor Driver:**
- GPIO 27 → RPWM
- GPIO 14 → LPWM

### 2. BTS7960 Power Connections

For both motor drivers:
- VCC → 5V
- R_EN → 5V
- L_EN → 5V
- GND → Common GND
- B+ → Battery Positive
- B- → Battery Negative

### 3. Motor Connections

- Left Motor Driver → Two Left-Side Motors.
- Right Motor Driver → Two Right-Side Motors.

### 4. ESP32 Power Supply

The LM2596 DC-DC Buck Converter is used to regulate the battery voltage to 5V for powering the ESP32.

All power supply grounds are connected together to provide a common ground reference.

## Control System

The robot is wirelessly controlled using a PlayStation 4 (DualShock 4) controller connected to the ESP32 via Bluetooth.

### Analog Stick Control

The Left Analog Stick is used to control the robot's movement:

- **Forward:** Push the analog stick forward.
- **Backward:** Push the analog stick backward.
- **Left:** Move the analog stick to the left.
- **Right:** Move the analog stick to the right.
- **Diagonal Movement:** The robot can move diagonally by combining forward/backward and left/right inputs.

The ESP32 processes the analog stick values and calculates separate speed values for the left and right motor sides, allowing smooth directional control.

### Speed Control

The robot starts with a default speed of 50%.

- **R1 Button:** Increases the speed by 25% with each press.
- **R2 Button:** Decreases the speed by 25% with each press.
- **Minimum Speed:** 50%.
- **Maximum Speed:** 100%.

The speed changes in steps, with each button press changing the selected speed by 25%.

### Emergency Stop

- **L1 Button:** Immediately stops all motors while pressed.

### Motor Control

The ESP32 uses PWM signals with a frequency of 20 kHz and an 8-bit resolution to control the two BTS7960 motor drivers.

The control algorithm uses a differential drive system, adjusting the left and right motor speeds independently to achieve forward, backward, and turning movements.

### Safety and Connection Handling

- A dead zone is applied to the analog stick to prevent unwanted movement caused by small joystick fluctuations.
- If the controller disconnects, all motors stop automatically.
- The robot starts with all motors stopped.

## Software Description

The software was developed using Arduino IDE and C/C++ programming.

The ESP32 acts as the main controller, receiving wireless commands from the PlayStation 4 controller and processing them to control the robot's movement.

### Program Operation

1. Initialize the Serial Monitor for debugging.
2. Configure the PWM channels and attach them to the motor driver pins.
3. Initialize the PS4 controller Bluetooth connection.
4. Check the controller connection continuously.
5. Read the analog stick values and button states.
6. Calculate the required speed and direction for each motor side.
7. Generate PWM signals to control the BTS7960 motor drivers.
8. Stop all motors if the controller disconnects or the emergency stop button is pressed.

### PWM Configuration

- PWM Frequency: 20 kHz.
- PWM Resolution: 8-bit.
- PWM Channels: 4.
- Speed Range: 50% – 100%.

### Motor Mixing Algorithm

The program uses a differential drive mixing algorithm to combine the horizontal and vertical analog stick inputs.

This allows independent control of the left and right motor sides for different movement directions.

## Project Results

The 4-Wheel Sumo Robot was successfully designed, implemented, and tested.

The robot responds to wireless commands from the PlayStation 4 controller, allowing forward, backward, and turning movements with adjustable speed.

The project demonstrates the practical integration of embedded systems, motor control, PWM signals, Bluetooth communication, and hardware-software interfacing.

## Project Demonstration

Photos and videos of the completed robot, hardware implementation, and practical testing will be presented in this section.

