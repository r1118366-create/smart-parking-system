#include <LiquidCrystal.h>
#include <Servo.h>
#include <IRremote.hpp>

// ================= PINS =================
const byte BUTTON = 2, RED = 3, YELLOW = 4, GREEN = 5;
const byte BUZZER = 6, SERVO_PIN = 7, IR_PIN = 8;
const byte TRIG = 9, ECHO = 10, TILT = 11;

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
Servo gate;

// ================= SETTINGS =================
const int CLOSED = 0, OPEN = 90;

const float DETECT_CM = 30;
const float WARNING_CM = 20;
const float DANGER_CM = 10;
const float OPEN_CM = 5;

const unsigned long OPEN_TIME = 10000;

// Real remote codes
const byte K0 = 22, K1 = 12, K2 = 24, K3 = 94, K4 = 8;
const byte K5 = 28, K6 = 90, K7 = 66, K8 = 82, K9 = 74;

// ================= STATES =================
bool systemOn = true;
bool gateOpen = false;
bool autoMode = true;
bool lockMode = false;
bool soundOn = true;

bool alarm = false;
bool tiltReady = true;

unsigned long openedAt = 0;
unsigned long lastBeep = 0;
bool beepState = false;

unsigned int cars = 0;

// =====================================================
void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(TILT, INPUT_PULLUP);

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  digitalWrite(BUZZER, LOW);

  gate.attach(SERVO_PIN);
  gate.write(CLOSED);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  lcd.begin(16, 2);
  Serial.begin(9600);

  lights(0, 0, 1);

  show("SMART PARKING", "SYSTEM START");
  beep(100);
  delay(100);
  beep(100);
  delay(500);

  show("AUTO MODE", "SYSTEM READY");
}

// =====================================================
void loop() {
  checkRemote();

  // MASTER OFF
  if (!systemOn) {
    buzzerOff();
    lights(0, 0, 0);
    gate.write(CLOSED);
    gateOpen = false;
    show("SYSTEM OFF", "PRESS 8 TO ON");
    return;
  }

  // SECURITY
  int tilt = digitalRead(TILT);

  if (!tiltReady && tilt == LOW) tiltReady = true;

  if (tiltReady && !alarm && tilt == HIGH) {
    alarm = true;
    tiltReady = false;
  }

  if (alarm) {
    securityAlarm();

    // Backup alarm reset
    if (digitalRead(BUTTON) == LOW) {
      resetAlarm();
      delay(300);
    }
    return;
  }

  // LOCK MODE
  if (lockMode) {
    gate.write(CLOSED);
    gateOpen = false;
    buzzerOff();
    lights(1, 0, 0);
    show("SECURITY MODE", "GATE LOCKED");
    return;
  }

  // Physical button = manual open
  if (digitalRead(BUTTON) == LOW && !gateOpen) {
    show("MANUAL ACCESS", "GATE OPENING");
    doubleBeep();
    openGate();
    delay(300);
    return;
  }

  float d = distanceCM();

  Serial.print("Distance: ");
  Serial.println(d);

  if (gateOpen) {
    handleOpenGate(d);
    return;
  }

  // DISTANCE ZONES
  if (d > DETECT_CM) {
    buzzerOff();
    lights(0, 0, 1);
    show(autoMode ? "AUTO MODE" : "MANUAL MODE", "SYSTEM READY");
  }

  else if (d > WARNING_CM) {
    buzzerOff();
    lights(0, 0, 1);
    showDistance("CAR APPROACH", d);
  }

  else if (d > DANGER_CM) {
    lights(0, 1, 0);
    warningBeep(900);
    showDistance("SLOW DOWN", d);
  }

  else if (d > OPEN_CM) {
    lights(1, 0, 0);
    warningBeep(300);
    showDistance(autoMode ? "GET CLOSER" : "WAIT ACCESS", d);
  }

  else {
    buzzerOff();

    if (autoMode) openGate();
    else {
      lights(1, 0, 0);
      show("WAIT FOR ACCESS", "BUTTON OR KEY 1");
    }
  }

  delay(30);
}

// =====================================================
// REMOTE
// =====================================================
void checkRemote() {
  if (!IrReceiver.decode()) return;

  byte key = IrReceiver.decodedIRData.command;
  IrReceiver.resume();

  Serial.print("REMOTE = ");
  Serial.println(key);

  // 8 = MASTER OFF / ON
  if (key == K8) {
    systemOn = !systemOn;

    alarm = false;
    lockMode = false;
    gateOpen = false;

    buzzerOff();
    gate.write(CLOSED);

    if (!systemOn) {
      lights(0, 0, 0);
      show("SYSTEM OFF", "PRESS 8 TO ON");
    } else {
      autoMode = true;
      tiltReady = false;
      lights(0, 0, 1);
      show("SYSTEM ON", "AUTO MODE");
      beep(100);
    }
    return;
  }

  // Ignore everything except 8 while OFF
  if (!systemOn) return;

  // 0 = ALARM RESET
  if (key == K0) {
    if (alarm) resetAlarm();
    else {
      show("SECURITY", "NO ACTIVE ALARM");
      beep(80);
    }
    return;
  }

  // During alarm only 0 and 8 work
  if (alarm) return;

  switch (key) {

    // 1 = OPEN
    case K1:
      if (!lockMode && !gateOpen) openGate();
      break;

    // 2 = SAFE CLOSE
    case K2:
      if (gateOpen) {
        float d = distanceCM();

        if (d > WARNING_CM) closeGate();
        else {
          lights(0, 1, 0);
          show("CLOSE BLOCKED", "CAR DETECTED");
          beep(120);
        }
      }
      break;

    // 3 = AUTO / MANUAL
    case K3:
      autoMode = !autoMode;
      show("MODE CHANGED", autoMode ? "AUTO MODE" : "MANUAL MODE");
      beep(100);
      break;

    // 4 = SOUND
    case K4:
      soundOn = !soundOn;
      buzzerOff();

      if (soundOn) {
        show("SOUND", "ON");
        beep(100);
      } else {
        show("SOUND", "MUTED");
      }
      break;

    // 5 = COUNTER
    case K5:
      lcd.clear();
      lcd.print("CARS ENTERED");
      lcd.setCursor(0, 1);
      lcd.print("TOTAL: ");
      lcd.print(cars);
      delay(1000);
      break;

    // 6 = DISTANCE
    case K6:
      showDistance("LIVE DISTANCE", distanceCM());
      delay(800);
      break;

    // 7 = LOCK
    case K7:
      lockMode = !lockMode;

      if (lockMode) {
        gate.write(CLOSED);
        gateOpen = false;
        lights(1, 0, 0);
        show("SECURITY MODE", "GATE LOCKED");
        beep(180);
      } else {
        lights(0, 0, 1);
        show("SECURITY MODE", "UNLOCKED");
        doubleBeep();
      }
      break;

    // 9 = DEMO
    case K9:
      demo();
      break;
  }
}

// =====================================================
// DISTANCE
// =====================================================
float distanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long duration = pulseIn(ECHO, HIGH, 30000);

  if (!duration) return 999;

  return duration * 0.0343 / 2.0;
}

// =====================================================
// GATE
// =====================================================
void openGate() {
  if (gateOpen || lockMode || !systemOn) return;

  gateOpen = true;
  openedAt = millis();

  lights(0, 0, 1);
  show("ACCESS GRANTED", "GATE OPEN");

  doubleBeep();
  gate.write(OPEN);
}

void handleOpenGate(float d) {
  unsigned long elapsed = millis() - openedAt;

  lights(0, 0, 1);

  // First 7 seconds
  if (elapsed < 7000) {
    buzzerOff();
    show("GATE OPEN", "PLEASE PROCEED");
    return;
  }

  // Countdown: 3,2,1
  if (elapsed < OPEN_TIME) {
    int left = (OPEN_TIME - elapsed + 999) / 1000;

    lcd.setCursor(0, 0);
    lcd.print("CLOSING IN      ");

    lcd.setCursor(0, 1);
    lcd.print(left);
    lcd.print(" SECONDS        ");

    warningBeep(1000);
    return;
  }

  buzzerOff();

  // Safety
  if (d <= WARNING_CM) {
    lights(0, 1, 0);
    show("CAR IN GATE", "PLEASE MOVE");
    warningBeep(700);
    return;
  }

  // Successful automatic entry
  closeGate();
  cars++;

  lcd.clear();
  lcd.print("CAR ENTERED!");
  lcd.setCursor(0, 1);
  lcd.print("TOTAL: ");
  lcd.print(cars);

  doubleBeep();
  delay(1200);
}

void closeGate() {
  if (!gateOpen) return;

  lights(1, 0, 0);
  show("GATE CLOSING", "PLEASE WAIT");

  beep(100);
  delay(80);
  beep(100);

  gate.write(CLOSED);
  delay(900);

  gateOpen = false;
  lights(0, 0, 1);
  buzzerOff();
}

// =====================================================
// SECURITY
// =====================================================
void securityAlarm() {
  gate.write(CLOSED);
  gateOpen = false;

  lights(1, 0, 0);
  show("SECURITY ALERT!", "REMOTE 0/BUTTON");

  // Active buzzer
  digitalWrite(BUZZER, soundOn ? HIGH : LOW);
}

void resetAlarm() {
  alarm = false;
  tiltReady = false;

  buzzerOff();
  lights(0, 0, 1);

  show("ALARM RESET", "SYSTEM READY");

  beep(80);
  delay(300);
}

// =====================================================
// DEMO
// =====================================================
void demo() {
  show("DEMO MODE", "OUTPUT TEST");

  lights(1, 0, 0);
  beep(80);
  delay(300);

  lights(0, 1, 0);
  beep(80);
  delay(300);

  lights(0, 0, 1);
  beep(80);
  delay(300);

  gate.write(OPEN);
  show("DEMO MODE", "GATE OPEN");
  delay(1200);

  gate.write(CLOSED);
  show("DEMO MODE", "GATE CLOSED");
  delay(1000);

  show("DEMO COMPLETE", "SYSTEM READY");
}

// =====================================================
// ACTIVE BUZZER
// =====================================================
void buzzerOff() {
  digitalWrite(BUZZER, LOW);
  beepState = false;
}

void beep(unsigned int ms) {
  if (!soundOn || !systemOn) return;

  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}

void doubleBeep() {
  if (!soundOn || !systemOn) return;

  beep(100);
  delay(80);
  beep(100);
}

void warningBeep(unsigned long interval) {
  if (!soundOn || !systemOn) {
    buzzerOff();
    return;
  }

  unsigned long now = millis();

  if (now - lastBeep >= interval) {
    lastBeep = now;
    beepState = !beepState;
    digitalWrite(BUZZER, beepState);
  }
}

// =====================================================
// LEDs + LCD
// =====================================================
void lights(bool r, bool y, bool g) {
  digitalWrite(RED, r);
  digitalWrite(YELLOW, y);
  digitalWrite(GREEN, g);
}

void show(String a, String b) {
  lcd.setCursor(0, 0);
  lcd.print(a);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print(b);
  lcd.print("                ");
}

void showDistance(String msg, float d) {
  lcd.setCursor(0, 0);
  lcd.print(msg);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(d, 1);
  lcd.print(" cm     ");
}