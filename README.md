# 🔐 Anti-Theft Locker System

An Arduino UNO based electronic locker security system developed and tested completely through virtual simulation using **Wokwi** and **VS Code**.

The system provides password-based authentication, automatic locking, failed-attempt detection, security lockout, visual status indicators, LCD feedback, and an audible security alarm.

---

## 📌 Project Overview

The Anti-Theft Locker System is designed as a secure electronic access-control prototype.

A user enters a password through a 4×4 keypad.

If the password is correct:

- Access is granted.
- The servo unlocks the locker.
- The green LED turns ON.
- The LCD displays the access status.
- The locker automatically locks after 5 seconds.

If the password is incorrect:

- Access is denied.
- The failed-attempt counter increases.
- The locker remains locked.

After three consecutive incorrect attempts:

- Security lockout is activated.
- The red LED turns ON.
- The buzzer activates.
- The servo remains in the locked position.
- The keypad is temporarily ignored.
- The system remains locked for 10 seconds.
- After the lockout period, the system returns to normal operation.

---

## 🎯 Objectives

The main objectives of this project are:

1. Implement password-based locker authentication.
2. Control a servo motor for locking and unlocking.
3. Display system status using a 16×2 I2C LCD.
4. Provide visual feedback using LEDs.
5. Detect repeated unauthorized attempts.
6. Activate an audible security alarm.
7. Implement a temporary security lockout.
8. Demonstrate embedded-system state management.
9. Test the complete system through virtual simulation.

---

## 🛠️ Technology Stack

| Technology | Purpose |
|---|---|
| Arduino UNO | Main microcontroller |
| C/C++ | Embedded programming |
| Wokwi | Virtual hardware simulation |
| VS Code | Code development |
| 4×4 Keypad | Password input |
| Servo Motor | Lock/unlock mechanism |
| 16×2 I2C LCD | User feedback |
| Green LED | Access granted indicator |
| Red LED | Security/error indicator |
| Buzzer | Security alarm |

---

## 🧩 Components

### Arduino UNO

Acts as the main controller of the complete system.

### 4×4 Keypad

Used by the user to enter the authentication password.

### Servo Motor

Represents the physical locker locking mechanism.

### 16×2 I2C LCD

Displays:

- Password input
- Access granted
- Access denied
- Security alerts
- Lockout countdown
- Locker status

### Green LED

Indicates successful authentication and unlocked status.

### Red LED

Indicates authentication failure and security lockout.

### Buzzer

Provides an audible alert when the maximum number of failed attempts is reached.

---

## 🔌 Pin Configuration

| Component | Arduino UNO Pin |
|---|---|
| Keypad Row 1 | D2 |
| Keypad Row 2 | D3 |
| Keypad Row 3 | D4 |
| Keypad Row 4 | D5 |
| Keypad Column 1 | D6 |
| Keypad Column 2 | D7 |
| Keypad Column 3 | D8 |
| Keypad Column 4 | D9 |
| Servo Signal | D10 |
| Green LED | D11 |
| Red LED | D12 |
| Buzzer | D13 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Common Ground | GND |

---

## 🔑 Default Password

For simulation and demonstration:

```text
1234

To submit the password:

1234#

To clear the entered password:

*
🔐 Security Logic

The system uses three main operating states.

                ┌─────────────┐
                │   LOCKED    │
                └──────┬──────┘
                       │
             ┌─────────┴─────────┐
             │                   │
        Correct PIN          3 Wrong PINs
             │                   │
             ▼                   ▼
      ┌─────────────┐      ┌─────────────┐
      │  UNLOCKED   │      │   LOCKOUT   │
      └──────┬──────┘      └──────┬──────┘
             │                    │
          5 sec                 10 sec
             │                    │
             └─────────┬──────────┘
                       ▼
                ┌─────────────┐
                │   LOCKED    │
                └─────────────┘
🚨 Security Lockout

The system allows a maximum of:

3 failed attempts

After the third failed attempt:

Security Alert
      ↓
Red LED ON
      ↓
Buzzer ON
      ↓
Servo remains LOCKED
      ↓
10-second lockout
      ↓
System returns to LOCKED state
⚙️ System Working
Step 1 — System Startup

The system initializes:

Keypad
Servo
LCD
LEDs
Buzzer

The locker starts in the locked state.

Step 2 — Password Entry

The user enters the password through the keypad.

The LCD masks the password:

Password:
****
Step 3 — Authentication

The entered password is compared with the stored password.

Correct password:
ACCESS GRANTED
LOCKER OPEN

The servo moves to:

90 degrees

The green LED turns ON.

Step 4 — Automatic Locking

After approximately 5 seconds:

LOCKER LOCKED

The servo returns to:

0 degrees
Step 5 — Incorrect Password

For an incorrect password:

ACCESS DENIED
Attempt: 1

The locker remains locked.

Step 6 — Security Lockout

After three failed attempts:

SECURITY ALERT!
SYSTEM LOCKED

The buzzer activates and the red LED turns ON.

The system remains locked for approximately 10 seconds.

🧪 Testing

The project was tested through virtual simulation.

Test	Expected Result
System startup	Locker locked
Password entry	Input masked
Clear key *	Password cleared
Correct password	Access granted
Correct password	Servo unlocks
Correct password	Green LED ON
5-second timeout	Automatic locking
Wrong password	Access denied
Three wrong attempts	Security lockout
Lockout	Red LED ON
Lockout	Buzzer ON
Lockout	Servo remains locked
10-second timeout	Lockout ends
Correct password after lockout	Access granted

💻 Development Environment

This project was developed using:

VS Code

The embedded code is written in:

Arduino C/C++

🖥️ Simulation Environment

The complete project is simulated using:

Wokwi

No physical electronic components were required for this implementation.

The virtual simulation allows testing of:

Keypad input
Servo movement
LCD output
LED indicators
Buzzer alarm
Authentication
Security lockout
Automatic locking

📂 Project Structure
Anti-Theft-Locker-System/
│
├── arduino_code/
│   └── anti_theft_locker.ino
│
├── circuit_diagram/
│   └── diagram.json
│
├── docs/
│   └── docs_project.md
│
├── outputs/
│   └── serial_output.txt
│
├── reports/
│   └── test_report.md
│
├── screenshots/
│   ├── startup.png
│   ├── access_granted.png
│   ├── access_denied.png
│   └── security_lockout.png
│
├── .gitignore
└── README.md

## 🔗 Wokwi Simulation

The complete project is available as a virtual simulation on Wokwi.

**Wokwi Project:**  
https://wokwi.com/projects/472647537420144641

**🚀 Future Improvements**

Possible future improvements include:

RFID authentication
Fingerprint authentication
EEPROM-based password storage
Password change functionality
Multiple user accounts
Tamper detection sensor
GSM/IoT security notifications
Mobile application integration
Cloud-based access logging
Real hardware implementation

**📚 Learning Outcomes**

Through this project, the following concepts were practiced:

Embedded C/C++
Microcontroller programming
Digital I/O
Keypad interfacing
Servo motor control
LCD interfacing
I2C communication
Buzzer control
Authentication logic
State machines
Timer-based operations
Security mechanisms
Virtual hardware simulation
Embedded-system testing

👨‍💻** Author**

Ayush Kumar Dubey

Computer Science & Engineering

Buddha Institute of Technology, Gorakhpur

**⭐ Project Status**

Core Implementation : COMPLETE
Virtual Simulation   : COMPLETE
Integration Testing  : COMPLETE
Final Validation     : COMPLETE
Documentation        : IN PROGRESS
⚠️ Note

This project is an educational embedded-system prototype developed entirely through virtual simulation.