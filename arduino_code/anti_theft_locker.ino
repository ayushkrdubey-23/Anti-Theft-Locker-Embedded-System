#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================================
// ANTI-THEFT LOCKER SYSTEM
// STEP 11 - FINAL VALIDATION VERSION
//
// Platform     : Arduino UNO
// Simulation   : Wokwi
// Development  : VS Code
//
// FEATURES
// -----------------------------------------------------
// 1. 4x4 Keypad
// 2. Password Authentication
// 3. Password Masking
// 4. Failed Attempt Counter
// 5. Security Lockout
// 6. Servo Lock / Unlock
// 7. Automatic Relocking
// 8. Manual Lock
// 9. 16x2 I2C LCD
// 10. Green LED
// 11. Red LED
// 12. Buzzer Alarm
// 13. State Management
// 14. Lockout Countdown
// 15. Serial Monitoring
// =====================================================


// =====================================================
// 1. KEYPAD CONFIGURATION
// =====================================================

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);


// =====================================================
// 2. SERVO CONFIGURATION
// =====================================================

Servo lockerServo;

const int SERVO_PIN = 10;

const int LOCKED_ANGLE = 0;
const int UNLOCKED_ANGLE = 90;

const unsigned long UNLOCK_DURATION = 5000;


// =====================================================
// 3. LED CONFIGURATION
// =====================================================

const int GREEN_LED_PIN = 11;
const int RED_LED_PIN = 12;


// =====================================================
// 4. BUZZER CONFIGURATION
// =====================================================

const int BUZZER_PIN = 13;

const int ALARM_FREQUENCY = 1000;


// =====================================================
// 5. LCD CONFIGURATION
// =====================================================

const int LCD_ADDRESS = 0x27;

LiquidCrystal_I2C lcd(
  LCD_ADDRESS,
  16,
  2
);


// =====================================================
// 6. PASSWORD SECURITY
// =====================================================

const char correctPassword[] = "1234";

String enteredPassword = "";

int failedAttempts = 0;

const int MAX_ATTEMPTS = 3;


// =====================================================
// 7. LOCKOUT CONFIGURATION
// =====================================================

const unsigned long LOCKOUT_DURATION = 10000;


// =====================================================
// 8. SYSTEM STATES
// =====================================================

enum SystemState {

  STATE_LOCKED,

  STATE_UNLOCKED,

  STATE_LOCKOUT
};

SystemState currentState = STATE_LOCKED;


// =====================================================
// 9. TIMERS
// =====================================================

unsigned long unlockStartTime = 0;

unsigned long lockoutStartTime = 0;

unsigned long lastCountdownUpdate = 0;


// =====================================================
// 10. SETUP
// =====================================================

void setup() {

  // ---------------------------------------------------
  // SERIAL
  // ---------------------------------------------------

  Serial.begin(9600);


  // ---------------------------------------------------
  // LED SETUP
  // ---------------------------------------------------

  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);


  // ---------------------------------------------------
  // BUZZER SETUP
  // ---------------------------------------------------

  pinMode(BUZZER_PIN, OUTPUT);

  noTone(BUZZER_PIN);


  // ---------------------------------------------------
  // SERVO SETUP
  // ---------------------------------------------------

  lockerServo.attach(SERVO_PIN);

  lockerServo.write(LOCKED_ANGLE);


  // ---------------------------------------------------
  // LCD SETUP
  // ---------------------------------------------------

  lcd.init();

  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Anti-Theft");

  lcd.setCursor(0, 1);
  lcd.print("Locker System");

  delay(2000);


  // ---------------------------------------------------
  // STARTUP SCREEN
  // ---------------------------------------------------

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  lcd.setCursor(0, 1);
  lcd.print("Please Wait");

  delay(1500);


  // ---------------------------------------------------
  // SERIAL HEADER
  // ---------------------------------------------------

  Serial.println();
  Serial.println("========================================");
  Serial.println("        ANTI-THEFT LOCKER SYSTEM");
  Serial.println("========================================");

  Serial.println("Platform    : Arduino UNO");
  Serial.println("Simulation  : Wokwi");
  Serial.println("Development : VS Code");

  Serial.println();
  Serial.println("Initializing system...");

  delay(500);

  Serial.println("Keypad      : READY");
  Serial.println("Servo       : READY");
  Serial.println("LCD         : READY");
  Serial.println("Green LED   : READY");
  Serial.println("Red LED     : READY");
  Serial.println("Buzzer      : READY");

  Serial.println();
  Serial.println("ALL COMPONENTS READY");

  delay(1000);


  // ---------------------------------------------------
  // START LOCKED
  // ---------------------------------------------------

  setLockedState();
}


// =====================================================
// 11. MAIN LOOP
// =====================================================

void loop() {

  switch (currentState) {

    case STATE_LOCKED:

      handleLockedState();

      break;


    case STATE_UNLOCKED:

      handleUnlockedState();

      break;


    case STATE_LOCKOUT:

      handleLockoutState();

      break;
  }
}


// =====================================================
// 12. LOCKED STATE
// =====================================================

void handleLockedState() {

  char key = keypad.getKey();

  if (key) {

    processKey(key);
  }
}


// =====================================================
// 13. UNLOCKED STATE
// =====================================================

void handleUnlockedState() {

  // ---------------------------------------------------
  // AUTOMATIC LOCK
  // ---------------------------------------------------

  if (millis() - unlockStartTime >= UNLOCK_DURATION) {

    Serial.println();
    Serial.println("5-second unlock period completed.");

    Serial.println("Automatic locking activated.");

    setLockedState();

    return;
  }


  // ---------------------------------------------------
  // MANUAL LOCK
  // ---------------------------------------------------

  char key = keypad.getKey();

  if (key == '*') {

    Serial.println();
    Serial.println("Manual lock requested.");

    setLockedState();
  }
}


// =====================================================
// 14. LOCKOUT STATE
// =====================================================

void handleLockoutState() {

  unsigned long elapsedTime =
    millis() - lockoutStartTime;


  // ---------------------------------------------------
  // LOCKOUT ACTIVE
  // ---------------------------------------------------

  if (elapsedTime < LOCKOUT_DURATION) {

    updateLockoutCountdown();

    return;
  }


  // ---------------------------------------------------
  // LOCKOUT COMPLETE
  // ---------------------------------------------------

  Serial.println();
  Serial.println("Security lockout completed.");

  Serial.println("Returning to normal operation.");

  setLockedState();
}


// =====================================================
// 15. LOCKOUT COUNTDOWN
// =====================================================

void updateLockoutCountdown() {

  if (millis() - lastCountdownUpdate < 1000) {

    return;
  }

  lastCountdownUpdate = millis();


  unsigned long elapsedTime =
    millis() - lockoutStartTime;


  unsigned long remainingTime =
    (LOCKOUT_DURATION - elapsedTime + 999) / 1000;


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SYSTEM LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("Wait ");

  lcd.print(remainingTime);

  lcd.print(" sec");
}


// =====================================================
// 16. PROCESS KEYPAD INPUT
// =====================================================

void processKey(char key) {

  // ---------------------------------------------------
  // CLEAR PASSWORD
  // ---------------------------------------------------

  if (key == '*') {

    enteredPassword = "";

    Serial.println();
    Serial.println("Password cleared.");

    showPasswordScreen();

    return;
  }


  // ---------------------------------------------------
  // SUBMIT PASSWORD
  // ---------------------------------------------------

  if (key == '#') {

    verifyPassword();

    return;
  }


  // ---------------------------------------------------
  // PASSWORD DIGIT
  // ---------------------------------------------------

  if (key >= '0' && key <= '9') {

    if (enteredPassword.length() < 4) {

      enteredPassword += key;

      Serial.print("*");

      showMaskedPassword();
    }
  }
}


// =====================================================
// 17. PASSWORD VERIFICATION
// =====================================================

void verifyPassword() {

  Serial.println();


  // ---------------------------------------------------
  // EMPTY PASSWORD
  // ---------------------------------------------------

  if (enteredPassword.length() == 0) {

    showError(
      "NO PASSWORD",
      "ENTER FIRST"
    );

    return;
  }


  // ---------------------------------------------------
  // CORRECT PASSWORD
  // ---------------------------------------------------

  if (enteredPassword == correctPassword) {

    Serial.println("ACCESS GRANTED");

    Serial.println("Authentication successful.");

    failedAttempts = 0;

    enteredPassword = "";

    setUnlockedState();

    return;
  }


  // ---------------------------------------------------
  // WRONG PASSWORD
  // ---------------------------------------------------

  failedAttempts++;

  Serial.println("ACCESS DENIED");

  Serial.print("Failed attempt: ");

  Serial.println(failedAttempts);


  digitalWrite(GREEN_LED_PIN, LOW);

  digitalWrite(RED_LED_PIN, HIGH);


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ACCESS DENIED");

  lcd.setCursor(0, 1);
  lcd.print("Attempt: ");

  lcd.print(failedAttempts);

  delay(1500);


  // ---------------------------------------------------
  // MAXIMUM ATTEMPTS
  // ---------------------------------------------------

  if (failedAttempts >= MAX_ATTEMPTS) {

    enteredPassword = "";

    setLockoutState();

    return;
  }


  // ---------------------------------------------------
  // NORMAL FAILURE
  // ---------------------------------------------------

  enteredPassword = "";

  digitalWrite(RED_LED_PIN, LOW);

  showPasswordScreen();
}


// =====================================================
// 18. SET LOCKED STATE
// =====================================================

void setLockedState() {

  currentState = STATE_LOCKED;


  // ---------------------------------------------------
  // SERVO
  // ---------------------------------------------------

  lockerServo.write(LOCKED_ANGLE);


  // ---------------------------------------------------
  // LEDS
  // ---------------------------------------------------

  digitalWrite(GREEN_LED_PIN, LOW);

  digitalWrite(RED_LED_PIN, LOW);


  // ---------------------------------------------------
  // BUZZER
  // ---------------------------------------------------

  noTone(BUZZER_PIN);


  // ---------------------------------------------------
  // RESET PASSWORD
  // ---------------------------------------------------

  enteredPassword = "";


  // ---------------------------------------------------
  // RESET COUNTDOWN DATA
  // ---------------------------------------------------

  lastCountdownUpdate = 0;


  // ---------------------------------------------------
  // LCD
  // ---------------------------------------------------

  showPasswordScreen();


  // ---------------------------------------------------
  // SERIAL STATUS
  // ---------------------------------------------------

  Serial.println();
  Serial.println("----------------------------------------");
  Serial.println("SYSTEM STATE: LOCKED");
  Serial.println("Servo       : 0 degrees");
  Serial.println("Green LED   : OFF");
  Serial.println("Red LED     : OFF");
  Serial.println("Buzzer      : OFF");
  Serial.println("System      : READY");
  Serial.println("----------------------------------------");
}


// =====================================================
// 19. SET UNLOCKED STATE
// =====================================================

void setUnlockedState() {

  currentState = STATE_UNLOCKED;


  // ---------------------------------------------------
  // SERVO
  // ---------------------------------------------------

  lockerServo.write(UNLOCKED_ANGLE);

  unlockStartTime = millis();


  // ---------------------------------------------------
  // LEDS
  // ---------------------------------------------------

  digitalWrite(GREEN_LED_PIN, HIGH);

  digitalWrite(RED_LED_PIN, LOW);


  // ---------------------------------------------------
  // BUZZER
  // ---------------------------------------------------

  noTone(BUZZER_PIN);


  // ---------------------------------------------------
  // LCD
  // ---------------------------------------------------

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");

  lcd.setCursor(0, 1);
  lcd.print("LOCKER OPEN");


  // ---------------------------------------------------
  // SERIAL STATUS
  // ---------------------------------------------------

  Serial.println();
  Serial.println("----------------------------------------");
  Serial.println("SYSTEM STATE: UNLOCKED");
  Serial.println("Servo       : 90 degrees");
  Serial.println("Green LED   : ON");
  Serial.println("Red LED     : OFF");
  Serial.println("Buzzer      : OFF");
  Serial.println("Auto-lock   : 5 seconds");
  Serial.println("----------------------------------------");
}


// =====================================================
// 20. SET LOCKOUT STATE
// =====================================================

void setLockoutState() {

  currentState = STATE_LOCKOUT;


  // ---------------------------------------------------
  // SERVO MUST REMAIN LOCKED
  // ---------------------------------------------------

  lockerServo.write(LOCKED_ANGLE);


  // ---------------------------------------------------
  // LEDS
  // ---------------------------------------------------

  digitalWrite(GREEN_LED_PIN, LOW);

  digitalWrite(RED_LED_PIN, HIGH);


  // ---------------------------------------------------
  // BUZZER
  // ---------------------------------------------------

  tone(BUZZER_PIN, ALARM_FREQUENCY);


  // ---------------------------------------------------
  // START LOCKOUT TIMER
  // ---------------------------------------------------

  lockoutStartTime = millis();

  lastCountdownUpdate = millis();


  // ---------------------------------------------------
  // LCD
  // ---------------------------------------------------

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SECURITY ALERT!");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM LOCKED");


  // ---------------------------------------------------
  // SERIAL STATUS
  // ---------------------------------------------------

  Serial.println();
  Serial.println("========================================");
  Serial.println("          SECURITY LOCKOUT");
  Serial.println("========================================");

  Serial.println("SYSTEM STATE: LOCKOUT");
  Serial.println("Reason      : 3 failed attempts");
  Serial.println("Servo       : 0 degrees");
  Serial.println("Green LED   : OFF");
  Serial.println("Red LED     : ON");
  Serial.println("Buzzer      : ON");
  Serial.println("Duration    : 10 seconds");

  Serial.println("========================================");
}


// =====================================================
// 21. PASSWORD SCREEN
// =====================================================

void showPasswordScreen() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");

  lcd.setCursor(0, 1);

  for (unsigned int i = 0;
       i < enteredPassword.length();
       i++) {

    lcd.print("*");
  }
}


// =====================================================
// 22. MASK PASSWORD
// =====================================================

void showMaskedPassword() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Password:");

  lcd.setCursor(0, 1);

  for (unsigned int i = 0;
       i < enteredPassword.length();
       i++) {

    lcd.print("*");
  }
}


// =====================================================
// 23. ERROR DISPLAY
// =====================================================

void showError(
  const char* line1,
  const char* line2
) {

  Serial.println();
  Serial.println("INPUT ERROR");

  Serial.println(line1);
  Serial.println(line2);


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print(line2);


  digitalWrite(RED_LED_PIN, HIGH);

  delay(1200);

  digitalWrite(RED_LED_PIN, LOW);


  enteredPassword = "";

  showPasswordScreen();
}
