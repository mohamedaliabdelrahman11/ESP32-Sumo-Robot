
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
