# Anti-Theft Locker System — Project Documentation

## 1. Project Title

**Anti-Theft Locker System**

---

## 2. Project Overview

The Anti-Theft Locker System is an Arduino UNO based electronic security locker prototype.

The system uses password-based authentication to control a simulated locker. A 4×4 keypad is used for password entry, an LCD displays system information, and a servo motor represents the locker locking and unlocking mechanism.

The system also includes security features such as failed-attempt detection, a three-attempt lockout mechanism, a red LED indicator, and a buzzer alarm.

The complete project has been developed and tested through **Wokwi virtual simulation** using **VS Code**.

> No physical electronic hardware was used for this implementation.

---

## 3. Project Objectives

The main objectives of this project are:

1. Implement password-based access control.
2. Control a servo motor as a simulated locker mechanism.
3. Display system status through a 16×2 I2C LCD.
4. Provide visual access indicators using LEDs.
5. Detect incorrect authentication attempts.
6. Implement a security lockout after three failed attempts.
7. Generate an audible security alert using a buzzer.
8. Automatically lock the system after successful access.
9. Implement system states for predictable operation.
10. Test the complete embedded system using virtual simulation.

---

## 4. Development Environment

| Category | Details |
|---|---|
| Microcontroller | Arduino UNO |
| Programming Language | Arduino C/C++ |
| Development Environment | VS Code |
| Simulation Platform | Wokwi |
| Simulation Type | Completely Virtual |
| Physical Hardware | Not Used |

---

## 5. Components Used

### 5.1 Arduino UNO

Arduino UNO is used as the central controller of the system.

It processes keypad input, performs password verification, controls the servo, updates the LCD, controls LEDs, and activates the buzzer during a security event.

### 5.2 4×4 Keypad

The keypad provides the user interface for entering the locker password.

The `#` key is used to submit the password.

The `*` key is used to clear the entered password.

### 5.3 Servo Motor

The servo represents the electronic locker mechanism.

The project uses:

- `0°` → Locked
- `90°` → Unlocked

### 5.4 16×2 I2C LCD

The LCD displays:

- Password entry
- Access granted
- Access denied
- Security alert
- Lockout countdown
- Locker status

### 5.5 Green LED

The green LED indicates successful authentication and unlocked status.

### 5.6 Red LED

The red LED indicates an authentication failure or security lockout.

### 5.7 Buzzer

The buzzer provides an audible security alert when the maximum number of failed attempts is reached.

---

## 6. Pin Configuration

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
| VCC | 5V |
| GND | GND |

---

## 7. Password Configuration

The default demonstration password is:

```text
1234

8. System States

The system is implemented using three primary states.

8.1 LOCKED

This is the normal initial state.

Characteristics:

Servo = 0°
Green LED = OFF
Red LED = OFF
Buzzer = OFF
Keypad accepts password input

8.2 UNLOCKED

This state is entered when the correct password is provided.

Characteristics:

Servo = 90°
Green LED = ON
Red LED = OFF
Buzzer = OFF
LCD displays access granted

The locker remains unlocked for approximately 5 seconds.

After this period, the system automatically returns to the LOCKED state.

8.3 LOCKOUT

This state is entered after three consecutive incorrect password attempts.

Characteristics:

Servo = 0°
Green LED = OFF
Red LED = ON
Buzzer = ON
LCD displays security information

The lockout lasts approximately 10 seconds.

After the lockout period, the system returns to the LOCKED state.