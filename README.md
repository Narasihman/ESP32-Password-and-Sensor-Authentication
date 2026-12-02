# ESP32-Password-and-Sensor-Authentication
An ESP32-based two-factor authentication security system using IR sensor detection, touch authentication, and a 4x4 keypad password with LCD feedback and buzzer alerts

# 🔐 ESP32-Based Multi-Stage Door Authentication System

## 1. Project Overview

The **ESP32-Based Multi-Stage Door Authentication System** is an embedded security project designed to demonstrate sequential user verification using an ESP32 microcontroller.

The system integrates three verification stages:

1. IR-based proximity detection.
2. Capacitive touch verification.
3. PIN-based password authentication.

A 16x2 I2C LCD displays real-time authentication status, while a buzzer provides audio feedback during different stages.

The complete authentication sequence is controlled using a **State Machine Architecture**, ensuring that each stage must be completed before the next stage becomes active.

The ESP32 is powered directly through USB, eliminating the requirement for an external buck converter in this prototype.

## 2. Project Objectives

- Develop a multi-stage authentication system using ESP32.
- Implement proximity detection using an IR sensor.
- Integrate capacitive touch-based verification.
- Implement PIN authentication using a 4x4 matrix keypad.
- Display authentication messages using an I2C LCD.
- Generate audio feedback using a buzzer.
- Understand GPIO configuration and state machine implementation.
- Develop practical hardware integration and embedded C++ programming skills.

## 3. Hardware Components

| Component | Specification / Purpose |
|---|---|
| ESP32 DevKit | Main microcontroller |
| IR Sensor | Proximity detection |
| TTP223 Touch Sensor | Capacitive touch verification |
| 4x4 Matrix Keypad | PIN authentication |
| 16x2 I2C LCD | User interface |
| 5V Buzzer | Audio feedback |
| Breadboard | Circuit assembly |
| Jumper Wires | Hardware connections |
| USB Cable | Power supply and programming |

## 4. System Architecture

The system follows a sequential authentication architecture.

**Input Layer**
- IR Sensor
- TTP223 Touch Sensor
- 4x4 Matrix Keypad

**Processing Layer**
- ESP32 Microcontroller
- State Machine Logic
- Password Verification

**Output Layer**
- 16x2 I2C LCD
- Buzzer

## 5. System Working Principle

### Stage 0 – System Initialization
- ESP32 initializes the GPIO pins and connected peripherals.
- LCD displays `System is ready`.
- The system monitors the IR sensor.

### Stage 1 – Proximity Detection
- IR sensor detects an approaching object.
- LCD displays `User Found`.
- A short buzzer beep indicates detection.
- The system moves to touch verification.

### Stage 2 – Touch Verification
- User touches the TTP223 capacitive touch sensor.
- LCD displays `Touch detected`.
- Buzzer produces a continuous 3-second sound.
- The system proceeds to PIN authentication.

### Stage 3 – PIN Authentication
- LCD prompts the user to enter the password.
- User enters a 4-digit PIN using the 4x4 keypad.
- Each keypress generates a short buzzer beep.
- The entered PIN is compared with the predefined password.

### Stage 4 – Authentication Result

**Successful Authentication**
- LCD displays `1234 is the correct password`.
- After successful verification, LCD displays `Hello Siman`.
- System enters the final state and activates the buzzer continuously.

**Failed Authentication**
- LCD displays `Wrong Password`.
- The entered password is cleared.
- User can enter the password again.

## 6. State Machine Implementation

The firmware uses a sequential state machine controlled by an integer variable named `systemState`.

| State | Operation | Transition Condition |
|---|---|---|
| State 0 | IR Sensor Monitoring | IR output becomes LOW |
| State 1 | Touch Sensor Monitoring | Touch output becomes HIGH |
| State 2 | Keypad Password Verification | Three digits entered |
| State 3 | Authentication Complete | Correct PIN entered |

### State Transition Flow

```text
        SYSTEM START
             |
             v
      SYSTEM INITIALIZATION
             |
             v
       STATE 0: IR SENSOR
             |
       Object Detected?
             |
            YES
             v
       STATE 1: TOUCH
             |
       Touch Detected?
             |
            YES
             v
       STATE 2: KEYPAD
             |
       Enter 3-Digit PIN
             |
        Password Check
          /       \
       Correct   Incorrect
          |         |
          v         v
      STATE 3    Clear Input
          |         |
       Access    Retry PIN
      Confirmed

```

## 7. GPIO Pin Configuration

The following GPIO assignments are used for hardware integration.

| Component | Pin | ESP32 GPIO |
|---|---|---|
| IR Sensor | OUT | GPIO 27 |
| Touch Sensor | SIG | GPIO 32 |
| Buzzer | Positive / Signal | GPIO 33 |
| LCD | SDA | GPIO 21 |
| LCD | SCL | GPIO 22 |
| Keypad | Row 1 | GPIO 13 |
| Keypad | Row 2 | GPIO 14 |
| Keypad | Row 3 | GPIO 16 |
| Keypad | Row 4 | GPIO 17 |
| Keypad | Column 1 | GPIO 18 |
| Keypad | Column 2 | GPIO 19 |
| Keypad | Column 3 | GPIO 25 |
| Keypad | Column 4 | GPIO 26 |

### Power Connections

- ESP32 is powered through its USB connection.
- ESP32 VIN/5V and GND provide the breadboard power rails.
- All connected modules share a common ground.
- LCD, IR sensor and touch sensor receive their required supply voltage.

**Important:** Check the voltage requirements of each module before connecting it. A 5V buzzer should not be driven directly from an ESP32 GPIO unless its electrical requirements permit it. Use a suitable transistor driver when necessary.

## 8. Firmware Implementation

### Development Environment

- Arduino IDE
- ESP32 Board Package
- Embedded C++ (Arduino Framework)

### Required Libraries

| Library | Function |
|---|---|
| Wire.h | I2C communication |
| LiquidCrystal_I2C.h | LCD control |
| Keypad.h | Matrix keypad scanning |

### Important Firmware Variables

```cpp
String inputPassword = "";
String correctPassword = "127";

int systemState = 0;

const int irPin = 27;
const int touchPin = 32;
const int buzzerPin = 33;
```

### Main Programming Concepts

**1. GPIO Configuration**

The `pinMode()` function configures the sensor and buzzer pins as inputs or outputs.

**2. Digital Signal Reading**

The `digitalRead()` function reads the digital output from the IR and touch sensors.

**3. Keypad Scanning**

The Keypad library identifies the pressed key and stores it in the password input variable.

**4. Password Comparison**

The entered password is compared with the predefined password using conditional statements.

**5. State Machine Control**

The `systemState` variable determines which authentication stage is currently active.

**6. Buzzer Control**

The `digitalWrite()` function controls the buzzer output to generate audio feedback.

## 9. Software Installation and Execution

1. Install Arduino IDE.
2. Install the ESP32 board package through Boards Manager.
3. Install the required libraries through Library Manager.
4. Connect the ESP32 to the computer using a USB cable.
5. Select the appropriate ESP32 board and COM port.
6. Open the firmware from the `Code` folder.
7. Verify the GPIO assignments against the circuit connections.
8. Upload the firmware.
9. Open Serial Monitor at 115200 baud if serial debugging statements are enabled.
10. Test each authentication stage sequentially.

## 10. Hardware Debugging and Engineering Considerations

### GPIO Pin Selection
- GPIO 34 and GPIO 35 are input-only pins.
- GPIO 0, 2, 5, 12 and 15 have boot-strapping functions.
- GPIO 1 and GPIO 3 are generally used for UART0 programming and serial communication.
- GPIO 16 and GPIO 17 are used as RX2 and TX2 aliases on the selected board.

Selecting suitable GPIO pins helps avoid boot and peripheral conflicts.

### Keypad Troubleshooting
- Verify row and column connections.
- Check the keypad pin sequence.
- Test individual keypresses using Serial Monitor.
- Confirm that the keypad library uses the correct GPIO mapping.

### LCD Troubleshooting
- Check the I2C address (commonly 0x27).
- Verify SDA and SCL connections.
- Check the LCD supply voltage and contrast adjustment.

### Sensor Troubleshooting
- Verify the sensor supply voltage.
- Check the IR sensor's detection adjustment.
- Confirm that the IR output is LOW when an object is detected.
- Confirm that the TTP223 output becomes HIGH when touched.

## 11. Repository Structure

```text
ESP32-Two-Factor-Authentication-System/
│
├── Code/
│   └── ESP32_Authentication.ino
│
├── Connections/
│   └── Hardware_Connections/
│
├── Output/
│   └── System_Output/
│
├── Visuals/
│   └── Project_Images/
│
├── Circuit Connections.png
│
└── README.md
```

## 12. Current Project Limitations

- The password is stored directly in the firmware.
- The prototype uses a predefined PIN rather than dynamically generated credentials.
- The authentication sequence is implemented using blocking delays.
- There is no wireless authentication or cloud connectivity.
- No relay, solenoid or physical door-lock actuator is included in the documented hardware.
- The final buzzer state is continuous rather than a timed access notification.
- There is no automatic timeout or complete reset mechanism after authentication.

This prototype demonstrates sequential authentication and embedded hardware integration rather than a production-ready access-control system.

## 13. Future Improvements

- Integrate a relay module or electronic door-lock mechanism.
- Add an automatic authentication timeout.
- Implement a secure password storage mechanism.
- Add a maximum failed-attempt limit.
- Introduce a reset mechanism for repeated authentication.
- Replace blocking delays with non-blocking timing using `millis()`.
- Add Wi-Fi-based authentication logs using ESP32.
- Implement an administrator password reset facility.

## 14. Learning Outcomes

Through this project, the following practical concepts were explored:

- ESP32 GPIO configuration and peripheral interfacing.
- Digital sensor integration.
- I2C communication.
- Matrix keypad interfacing.
- Embedded C++ programming.
- Conditional statements and state machine architecture.
- Hardware troubleshooting and circuit integration.
- Firmware development using Arduino IDE.

## 15. Project Conclusion

The ESP32-Based Multi-Stage Door Authentication System demonstrates how multiple input devices can be integrated to create a sequential authentication process.

By combining IR detection, capacitive touch verification and keypad-based PIN authentication, the project provides practical experience in embedded systems development, hardware interfacing and firmware logic implementation.

---

**Project Category:** Embedded Systems / Hardware Integration

**Microcontroller:** ESP32

**Programming Language:** Embedded C++ (Arduino Framework)

**Development Platform:** Arduino IDE
