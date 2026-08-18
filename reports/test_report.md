# Test Report — Anti-Theft Locker System

## Test Environment

- Simulation: Wokwi
- Development: VS Code
- Controller: Arduino UNO
- Physical Hardware: Not used

## Test Results

| Test | Expected Result | Status |
|---|---|---|
| System startup | Locker locked | PASS |
| Password masking | Input displayed as * | PASS |
| Clear password | Input cleared | PASS |
| Correct password | Access granted | PASS |
| Servo unlock | Servo moves to 90° | PASS |
| Green LED | Turns ON | PASS |
| Automatic locking | Locks after 5 sec | PASS |
| Wrong password | Access denied | PASS |
| Three wrong attempts | Lockout activated | PASS |
| Red LED | Turns ON during lockout | PASS |
| Buzzer | Activates during lockout | PASS |
| Servo during lockout | Remains locked | PASS |
| Lockout recovery | Returns to locked state | PASS |
| Correct password after lockout | Unlocks successfully | PASS |

## Final Result

All major functional tests passed successfully in the Wokwi virtual simulation.
