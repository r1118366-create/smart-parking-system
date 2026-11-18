#include <LiquidCrystal.h>
#include <Servo.h>
#include <IRremote.hpp>

// =====================================================
// PINS
// =====================================================
const byte BUTTON_PIN = 2;
const byte RED_LED = 3;
const byte YELLOW_LED = 4;
const byte GREEN_LED = 5;
const byte BUZZER = 6;
const byte SERVO_PIN = 7;
const byte IR_PIN = 8;
const byte TRIG_PIN = 9;
const byte ECHO_PIN = 10;
const byte TILT_PIN = 11;

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
Servo gateServo;

// =====================================================
// SETTINGS
// =====================================================
const int GATE_CLOSED = 0;
const int GATE_OPEN = 90;

const float DETECT_CM = 30.0;
const float WARNING_CM = 20.0;
const float DANGER_CM = 10.0;
const float OPEN_CM = 5.0;

const unsigned long OPEN_TIME = 10000;

// =====================================================
// REAL REMOTE CODES
// =====================================================
const byte KEY_0 = 22;  // Alarm Reset
const byte KEY_1 = 12;  // Open
const byte KEY_2 = 24;  // Safe Close
const byte KEY_3 = 94;  // Auto / Manual
const byte KEY_4 = 8;   // Sound ON/OFF
const byte KEY_5 = 28;  // Cars Counter
const byte KEY_6 = 90;  // Distance
const byte KEY_7 = 66;  // Lock
const byte KEY_8 = 82;  // MASTER OFF / ON
const byte KEY_9 = 74;  // Demo

// =====================================================
// SYSTEM STATE
// =====================================================
bool systemOn = true;

bool gateIsOpen = false;
bool autoMode = true;
bool lockMode = false;
bool soundOn = true;

bool alarmActive = false;
bool tiltReady = true;

unsigned long gateOpenedAt = 0;
unsigned long lastBeepTime = 0;

bool warningBuzzerState = false;

unsigned int carsEntered = 0;

// =====================================================
// SETUP
// =====================================================
void setup() {

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(TILT_PIN, INPUT_PULLUP);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(BUZZER, LOW);

  gateServo.attach(SERVO_PIN);
  gateServo.write(GATE_CLOSED);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  lcd.begin(16, 2);

  Serial.begin(9600);

  setLights(false, false, true);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM START");

  beep(100);
  delay(100);
  beep(100);

  delay(500);

  showLCD(
    "AUTO MODE",
    "SYSTEM READY"
  );
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {

  // =================================================
  // REMOTE IS ALWAYS READ FIRST
  // This allows KEY 8 to turn system back ON.
  // =================================================
  checkRemote();

  // =================================================
  // MASTER OFF
  // =================================================
  if (!systemOn) {

    // Everything OFF
    buzzerOff();

    setLights(
      false,
      false,
      false
    );

    gateServo.write(
      GATE_CLOSED
    );

    gateIsOpen = false;

    lcd.setCursor(0, 0);
    lcd.print("SYSTEM OFF      ");

    lcd.setCursor(0, 1);
    lcd.print("PRESS 8 TO ON   ");

    // IMPORTANT:
    // Stop here.
    // No sensor, Tilt, button or automatic logic.
    return;
  }

  // =================================================
  // TILT SECURITY
  // =================================================
  int tiltState =
    digitalRead(TILT_PIN);

  // After reset Tilt must return LOW
  if (
    !tiltReady &&
    tiltState == LOW
  ) {

    tiltReady = true;
  }

  // New movement
  if (
    tiltReady &&
    !alarmActive &&
    tiltState == HIGH
  ) {

    alarmActive = true;
    tiltReady = false;

    Serial.println(
      "SECURITY ALERT"
    );
  }

  // =================================================
  // SECURITY ALARM
  // =================================================
  if (alarmActive) {

    runAlarm();

    // Physical Button = backup reset
    if (
      digitalRead(BUTTON_PIN) == LOW
    ) {

      resetAlarm();

      delay(300);
    }

    return;
  }

  // =================================================
  // LOCK MODE
  // =================================================
  if (lockMode) {

    gateServo.write(
      GATE_CLOSED
    );

    gateIsOpen = false;

    buzzerOff();

    setLights(
      true,
      false,
      false
    );

    showLCD(
      "SECURITY MODE",
      "GATE LOCKED"
    );

    delay(30);

    return;
  }

  // =================================================
  // PUSH BUTTON
  // Normal = Manual Open
  // =================================================
  if (
    digitalRead(BUTTON_PIN) == LOW &&
    !gateIsOpen
  ) {

    showLCD(
      "MANUAL ACCESS",
      "GATE OPENING"
    );

    doubleBeep();

    openGate();

    delay(300);

    return;
  }

  // =================================================
  // READ DISTANCE
  // =================================================
  float distance =
    readDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // =================================================
  // GATE IS OPEN
  // =================================================
  if (gateIsOpen) {

    handleOpenGate(
      distance
    );

    return;
  }

  // =================================================
  // > 30 CM
  // =================================================
  if (
    distance > DETECT_CM
  ) {

    setLights(
      false,
      false,
      true
    );

    buzzerOff();

    if (autoMode) {

      showLCD(
        "AUTO MODE",
        "SYSTEM READY"
      );
    }

    else {

      showLCD(
        "MANUAL MODE",
        "SYSTEM READY"
      );
    }
  }

  // =================================================
  // 21 - 30 CM
  // =================================================
  else if (
    distance > WARNING_CM
  ) {

    setLights(
      false,
      false,
      true
    );

    buzzerOff();

    showDistance(
      "CAR APPROACH",
      distance
    );
  }

  // =================================================
  // 11 - 20 CM
  // =================================================
  else if (
    distance > DANGER_CM
  ) {

    setLights(
      false,
      true,
      false
    );

    warningBeep(900);

    showDistance(
      "SLOW DOWN",
      distance
    );
  }

  // =================================================
  // 6 - 10 CM
  // =================================================
  else if (
    distance > OPEN_CM
  ) {

    setLights(
      true,
      false,
      false
    );

    warningBeep(300);

    if (autoMode) {

      showDistance(
        "GET CLOSER",
        distance
      );
    }

    else {

      showDistance(
        "WAIT ACCESS",
        distance
      );
    }
  }

  // =================================================
  // <= 5 CM
  // =================================================
  else {

    buzzerOff();

    if (autoMode) {

      openGate();
    }

    else {

      setLights(
        true,
        false,
        false
      );

      showLCD(
        "WAIT FOR ACCESS",
        "BUTTON OR KEY 1"
      );
    }
  }

  delay(30);
}

// =====================================================
// REMOTE CONTROL
// =====================================================
void checkRemote() {

  if (!IrReceiver.decode()) {

    return;
  }

  byte command =
    IrReceiver.decodedIRData.command;

  Serial.print("REMOTE = ");
  Serial.println(command);

  IrReceiver.resume();

  // =================================================
  // KEY 8 = MASTER OFF / ON
  // ALWAYS AVAILABLE
  // =================================================
  if (
    command == KEY_8
  ) {

    // ---------------- MASTER OFF ----------------
    if (systemOn) {

      systemOn = false;

      alarmActive = false;
      lockMode = false;

      buzzerOff();

      gateServo.write(
        GATE_CLOSED
      );

      gateIsOpen = false;

      setLights(
        false,
        false,
        false
      );

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SYSTEM OFF");

      lcd.setCursor(0, 1);
      lcd.print("PRESS 8 TO ON");

      Serial.println(
        "MASTER OFF"
      );
    }

    // ---------------- MASTER ON ----------------
    else {

      systemOn = true;

      alarmActive = false;
      tiltReady = false;

      lockMode = false;
      autoMode = true;

      buzzerOff();

      gateServo.write(
        GATE_CLOSED
      );

      gateIsOpen = false;

      setLights(
        false,
        false,
        true
      );

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SYSTEM ON");

      lcd.setCursor(0, 1);
      lcd.print("AUTO MODE");

      beep(100);

      Serial.println(
        "MASTER ON"
      );

      delay(500);
    }

    return;
  }

  // =================================================
  // SYSTEM OFF:
  // IGNORE EVERY BUTTON EXCEPT KEY 8
  // =================================================
  if (!systemOn) {

    return;
  }

  // =================================================
  // KEY 0 = ALARM RESET
  // =================================================
  if (
    command == KEY_0
  ) {

    if (alarmActive) {

      resetAlarm();
    }

    else {

      showLCD(
        "SECURITY",
        "NO ACTIVE ALARM"
      );

      beep(80);

      delay(500);
    }

    return;
  }

  // =================================================
  // DURING ALARM:
  // ONLY KEY 0 OR KEY 8 WORK
  // =================================================
  if (alarmActive) {

    return;
  }

  // =================================================
  // KEY 1 = OPEN GATE
  // =================================================
  if (
    command == KEY_1
  ) {

    if (
      !lockMode &&
      !gateIsOpen
    ) {

      showLCD(
        "REMOTE ACCESS",
        "OPENING GATE"
      );

      openGate();
    }
  }

  // =================================================
  // KEY 2 = SAFE CLOSE
  // =================================================
  else if (
    command == KEY_2
  ) {

    if (gateIsOpen) {

      float distance =
        readDistance();

      if (
        distance > WARNING_CM
      ) {

        // Manual close does NOT add a car
        closeGate();
      }

      else {

        setLights(
          false,
          true,
          false
        );

        showLCD(
          "CLOSE BLOCKED",
          "CAR DETECTED"
        );

        beep(120);
      }
    }
  }

  // =================================================
  // KEY 3 = AUTO / MANUAL
  // =================================================
  else if (
    command == KEY_3
  ) {

    autoMode =
      !autoMode;

    if (autoMode) {

      showLCD(
        "MODE CHANGED",
        "AUTO MODE"
      );
    }

    else {

      showLCD(
        "MODE CHANGED",
        "MANUAL MODE"
      );
    }

    beep(100);

    delay(400);
  }

  // =================================================
  // KEY 4 = SOUND ON / OFF
  // =================================================
  else if (
    command == KEY_4
  ) {

    soundOn =
      !soundOn;

    buzzerOff();

    if (soundOn) {

      showLCD(
        "SOUND",
        "ON"
      );

      beep(100);
    }

    else {

      showLCD(
        "SOUND",
        "MUTED"
      );
    }

    delay(500);
  }

  // =================================================
  // KEY 5 = CARS ENTERED
  // =================================================
  else if (
    command == KEY_5
  ) {

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("CARS ENTERED");

    lcd.setCursor(0, 1);
    lcd.print("TOTAL: ");

    lcd.print(
      carsEntered
    );

    delay(1200);
  }

  // =================================================
  // KEY 6 = LIVE DISTANCE
  // =================================================
  else if (
    command == KEY_6
  ) {

    float distance =
      readDistance();

    showDistance(
      "LIVE DISTANCE",
      distance
    );

    delay(1000);
  }

  // =================================================
  // KEY 7 = LOCK / UNLOCK
  // =================================================
  else if (
    command == KEY_7
  ) {

    lockMode =
      !lockMode;

    if (lockMode) {

      gateServo.write(
        GATE_CLOSED
      );

      gateIsOpen = false;

      setLights(
        true,
        false,
        false
      );

      showLCD(
        "SECURITY MODE",
        "GATE LOCKED"
      );

      beep(180);
    }

    else {

      setLights(
        false,
        false,
        true
      );

      showLCD(
        "SECURITY MODE",
        "UNLOCKED"
      );

      doubleBeep();
    }

    delay(500);
  }

  // =================================================
  // KEY 9 = DEMO
  // =================================================
  else if (
    command == KEY_9
  ) {

    runDemo();
  }
}

// =====================================================
// ULTRASONIC
// =====================================================
float readDistance() {

  digitalWrite(
    TRIG_PIN,
    LOW
  );

  delayMicroseconds(2);

  digitalWrite(
    TRIG_PIN,
    HIGH
  );

  delayMicroseconds(10);

  digitalWrite(
    TRIG_PIN,
    LOW
  );

  unsigned long duration =
    pulseIn(
      ECHO_PIN,
      HIGH,
      30000
    );

  if (
    duration == 0
  ) {

    return 999;
  }

  return
    duration * 0.0343 / 2.0;
}

// =====================================================
// OPEN GATE
// =====================================================
void openGate() {

  if (
    gateIsOpen ||
    lockMode ||
    !systemOn
  ) {

    return;
  }

  gateIsOpen = true;

  gateOpenedAt =
    millis();

  setLights(
    false,
    false,
    true
  );

  showLCD(
    "ACCESS GRANTED",
    "GATE OPEN"
  );

  doubleBeep();

  gateServo.write(
    GATE_OPEN
  );
}

// =====================================================
// OPEN GATE TIMER
// =====================================================
void handleOpenGate(
  float distance
) {

  unsigned long elapsed =
    millis() -
    gateOpenedAt;

  setLights(
    false,
    false,
    true
  );

  // First 7 seconds
  if (
    elapsed < 7000
  ) {

    buzzerOff();

    showLCD(
      "GATE OPEN",
      "PLEASE PROCEED"
    );

    return;
  }

  // Last 3 seconds
  if (
    elapsed < OPEN_TIME
  ) {

    int secondsLeft =
      (
        OPEN_TIME -
        elapsed +
        999
      ) / 1000;

    lcd.setCursor(0, 0);
    lcd.print("CLOSING IN      ");

    lcd.setCursor(0, 1);
    lcd.print(secondsLeft);
    lcd.print(" SECONDS        ");

    warningBeep(1000);

    return;
  }

  buzzerOff();

  // Safety Check
  if (
    distance <= WARNING_CM
  ) {

    setLights(
      false,
      true,
      false
    );

    showLCD(
      "CAR IN GATE",
      "PLEASE MOVE"
    );

    warningBeep(700);

    return;
  }

  // Safe automatic close
  closeGate();

  // Count one car after successful auto close
  carsEntered++;

  Serial.print(
    "CAR ENTERED. TOTAL = "
  );

  Serial.println(
    carsEntered
  );

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("CAR ENTERED!");

  lcd.setCursor(0, 1);
  lcd.print("TOTAL: ");

  lcd.print(
    carsEntered
  );

  doubleBeep();

  delay(1200);
}

// =====================================================
// CLOSE GATE
// =====================================================
void closeGate() {

  if (!gateIsOpen) {

    return;
  }

  setLights(
    true,
    false,
    false
  );

  showLCD(
    "GATE CLOSING",
    "PLEASE WAIT"
  );

  beep(100);

  delay(80);

  beep(100);

  gateServo.write(
    GATE_CLOSED
  );

  delay(900);

  gateIsOpen = false;

  setLights(
    false,
    false,
    true
  );

  buzzerOff();
}

// =====================================================
// SECURITY ALARM
// =====================================================
void runAlarm() {

  gateServo.write(
    GATE_CLOSED
  );

  gateIsOpen = false;

  setLights(
    true,
    false,
    false
  );

  lcd.setCursor(0, 0);
  lcd.print("SECURITY ALERT! ");

  lcd.setCursor(0, 1);
  lcd.print("REMOTE 0/BUTTON ");

  if (soundOn) {

    digitalWrite(
      BUZZER,
      HIGH
    );
  }

  else {

    digitalWrite(
      BUZZER,
      LOW
    );
  }
}

// =====================================================
// RESET ALARM
// =====================================================
void resetAlarm() {

  alarmActive = false;

  tiltReady = false;

  buzzerOff();

  setLights(
    false,
    false,
    true
  );

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ALARM RESET");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  Serial.println(
    "ALARM RESET"
  );

  beep(80);

  delay(400);
}

// =====================================================
// DEMO MODE
// =====================================================
void runDemo() {

  if (!systemOn) {

    return;
  }

  showLCD(
    "DEMO MODE",
    "OUTPUT TEST"
  );

  setLights(
    true,
    false,
    false
  );

  beep(100);
  delay(300);

  setLights(
    false,
    true,
    false
  );

  beep(100);
  delay(300);

  setLights(
    false,
    false,
    true
  );

  beep(100);
  delay(300);

  gateServo.write(
    GATE_OPEN
  );

  showLCD(
    "DEMO MODE",
    "GATE OPEN"
  );

  delay(1200);

  gateServo.write(
    GATE_CLOSED
  );

  showLCD(
    "DEMO MODE",
    "GATE CLOSED"
  );

  delay(1000);

  showLCD(
    "DEMO COMPLETE",
    "SYSTEM READY"
  );
}

// =====================================================
// ACTIVE BUZZER
// =====================================================
void buzzerOff() {

  digitalWrite(
    BUZZER,
    LOW
  );

  warningBuzzerState =
    false;
}

void beep(
  unsigned int durationMs
) {

  if (
    !soundOn ||
    !systemOn
  ) {

    return;
  }

  digitalWrite(
    BUZZER,
    HIGH
  );

  delay(
    durationMs
  );

  digitalWrite(
    BUZZER,
    LOW
  );
}

void doubleBeep() {

  if (
    !soundOn ||
    !systemOn
  ) {

    return;
  }

  digitalWrite(
    BUZZER,
    HIGH
  );

  delay(100);

  digitalWrite(
    BUZZER,
    LOW
  );

  delay(80);

  digitalWrite(
    BUZZER,
    HIGH
  );

  delay(100);

  digitalWrite(
    BUZZER,
    LOW
  );
}

void warningBeep(
  unsigned long interval
) {

  if (
    !soundOn ||
    !systemOn
  ) {

    buzzerOff();

    return;
  }

  unsigned long now =
    millis();

  if (
    now - lastBeepTime
    >= interval
  ) {

    lastBeepTime = now;

    warningBuzzerState =
      !warningBuzzerState;

    digitalWrite(
      BUZZER,
      warningBuzzerState
        ? HIGH
        : LOW
    );
  }
}

// =====================================================
// LEDs
// =====================================================
void setLights(
  bool red,
  bool yellow,
  bool green
) {

  digitalWrite(
    RED_LED,
    red ? HIGH : LOW
  );

  digitalWrite(
    YELLOW_LED,
    yellow ? HIGH : LOW
  );

  digitalWrite(
    GREEN_LED,
    green ? HIGH : LOW
  );
}

// =====================================================
// LCD
// =====================================================
void showLCD(
  String line1,
  String line2
) {

  lcd.setCursor(0, 0);

  lcd.print(line1);

  lcd.print(
    "                "
  );

  lcd.setCursor(0, 1);

  lcd.print(line2);

  lcd.print(
    "                "
  );
}

void showDistance(
  String message,
  float distance
) {

  lcd.setCursor(0, 0);

  lcd.print(message);

  lcd.print(
    "                "
  );

  lcd.setCursor(0, 1);

  lcd.print("Dist: ");

  lcd.print(
    distance,
    1
  );

  lcd.print(
    " cm     "
  );
}