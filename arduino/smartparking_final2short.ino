#include <LiquidCrystal.h>
#include <Servo.h>
#include <IRremote.hpp>
#include <DHT.h>

// ================= PINS =================
const byte BUTTON = 2;
const byte RED = 3;
const byte YELLOW = 4;
const byte GREEN = 5;
const byte BUZZER = 6;
const byte SERVO_PIN = 7;
const byte IR_PIN = 8;
const byte TRIG = 9;
const byte ECHO = 10;
const byte DHT_PIN = 11;

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
Servo gate;

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// ================= SETTINGS =================
const int CLOSED = 0;
const int OPEN = 90;

const float DETECT_CM = 30;
const float WARNING_CM = 20;
const float DANGER_CM = 10;
const float OPEN_CM = 5;

const float HUMIDITY_LIMIT = 60.0;

const unsigned long OPEN_TIME = 10000;
const unsigned long DHT_INTERVAL = 2000;
const unsigned long HUMIDITY_ALERT_TIME = 10000;

// ================= REMOTE CODES =================
const byte K0 = 22;
const byte K1 = 12;
const byte K2 = 24;
const byte K3 = 94;
const byte K4 = 8;
const byte K5 = 28;
const byte K6 = 90;
const byte K7 = 66;
const byte K8 = 82;
const byte K9 = 74;

// ================= SYSTEM STATES =================
bool systemOn = true;
bool gateOpen = false;
bool autoMode = true;
bool lockMode = false;
bool soundOn = true;

bool beepState = false;

unsigned int cars = 0;

unsigned long openedAt = 0;
unsigned long lastBeep = 0;

// ================= DHT STATES =================
float temperature = 0.0;
float humidity = 0.0;

bool dhtValid = false;

// Current humidity warning
bool humidityAlert = false;

// Remote 0 master switch
bool humidityAlertEnabled = true;

// Prevent repeated warning while humidity stays high
bool humidityArmed = true;

unsigned long lastDHTRead = 0;
unsigned long humidityAlertStartedAt = 0;

// =====================================================
// SETUP
// =====================================================
void setup() {
  pinMode(BUTTON, INPUT_PULLUP);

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

  dht.begin();

  lights(false, false, true);

  show("SMART PARKING", "SYSTEM START");

  beep(100);
  delay(100);
  beep(100);
  delay(500);

  show("AUTO MODE", "SYSTEM READY");

  sendDashboardStatus();
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {
  // Node-RED -> Arduino
  checkDashboardCommands();

  // Remote -> Arduino
  checkRemote();

  // DHT11
  updateDHT();
  updateHumidityAlert();

  // ================= MASTER OFF =================
  if (!systemOn) {
    buzzerOff();
    lights(false, false, false);

    humidityAlert = false;

    if (gateOpen) {
      forceGateClosed();
    }

    show("SYSTEM OFF", "PRESS 8 TO ON");
    return;
  }

  // ================= LOCK MODE =================
  if (lockMode) {
    if (gateOpen) {
      forceGateClosed();
    }

    buzzerOff();
    lights(true, false, false);

    show("SECURITY MODE", "GATE LOCKED");
    return;
  }

  // ================= PHYSICAL BUTTON =================
  if (digitalRead(BUTTON) == LOW) {

    // If humidity warning is active,
    // button resets only the current warning.
    if (humidityAlert) {
      stopHumidityAlert();

      show("HUMIDITY ALERT", "RESET");
      Serial.println("HUMIDITY:RESET");

      delay(300);
      return;
    }

    // Original button function
    if (!gateOpen) {
      show("MANUAL ACCESS", "GATE OPENING");

      openGate();

      delay(300);
      return;
    }
  }

  // ================= DISTANCE =================
  float distance = distanceCM();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (gateOpen) {
    handleOpenGate(distance);
    return;
  }

  handleDistanceZones(distance);

  delay(30);
}

// =====================================================
// DHT11
// =====================================================
void updateDHT() {
  unsigned long now = millis();

  if (now - lastDHTRead < DHT_INTERVAL) {
    return;
  }

  lastDHTRead = now;

  float newHumidity = dht.readHumidity();
  float newTemperature = dht.readTemperature();

  if (isnan(newHumidity) || isnan(newTemperature)) {
    dhtValid = false;
    Serial.println("DHT:READ_FAILED");
    return;
  }

  dhtValid = true;

  humidity = newHumidity;
  temperature = newTemperature;

  // Send to Node-RED
  Serial.print("TEMP:");
  Serial.println(temperature, 1);

  Serial.print("HUM:");
  Serial.println(humidity, 1);

  // Humidity must go below 60% before
  // another automatic alert can happen.
  if (humidity < HUMIDITY_LIMIT) {
    humidityArmed = true;
  }

  // Start a new humidity alert
  if (
    systemOn &&
    humidityAlertEnabled &&
    humidityArmed &&
    !humidityAlert &&
    humidity >= HUMIDITY_LIMIT
  ) {
    humidityAlert = true;
    humidityArmed = false;
    humidityAlertStartedAt = millis();

    lights(true, false, false);

    show("HIGH HUMIDITY!", "RED ALERT");

    Serial.println("HUMIDITY:ALERT");
  }
}

// =====================================================
// HUMIDITY ALERT TIMER
// =====================================================
void updateHumidityAlert() {
  if (!humidityAlert) {
    return;
  }

  // Keep red LED ON during alert
  digitalWrite(RED, HIGH);

  // Automatic OFF after 10 seconds
  if (
    millis() - humidityAlertStartedAt >=
    HUMIDITY_ALERT_TIME
  ) {
    stopHumidityAlert();

    Serial.println("HUMIDITY:ALERT_OFF");
  }
}

// =====================================================
// STOP CURRENT HUMIDITY ALERT
// =====================================================
void stopHumidityAlert() {
  humidityAlert = false;

  digitalWrite(RED, LOW);

  if (systemOn && !lockMode && !gateOpen) {
    lights(false, false, true);
  }
}

// =====================================================
// REMOTE 0 - HUMIDITY ALERT MASTER SWITCH
// =====================================================
void toggleHumidityAlertSystem() {
  humidityAlertEnabled = !humidityAlertEnabled;

  // OFF = hard cutoff
  if (!humidityAlertEnabled) {
    stopHumidityAlert();

    // Even if humidity is 80%, 90%, etc.,
    // no alert can start while disabled.
    humidityArmed = false;

    show("HUMIDITY ALERT", "DISABLED");

    Serial.println("HUMIDITY:DISABLED");

    beep(80);
    return;
  }

  // Turn system back ON
  humidityArmed = true;

  show("HUMIDITY ALERT", "ENABLED");

  Serial.println("HUMIDITY:ENABLED");

  beep(80);
}

// =====================================================
// DASHBOARD -> ARDUINO
// =====================================================
void checkDashboardCommands() {
  if (!Serial.available()) {
    return;
  }

  String command = Serial.readStringUntil('\n');
  command.trim();

  if (command.length() == 0) {
    return;
  }

  // ================= OPEN =================
  if (command == "OPEN") {

    if (!systemOn) {
      Serial.println("CMD:OPEN:BLOCKED:SYSTEM_OFF");
      return;
    }

    if (lockMode) {
      Serial.println("CMD:OPEN:BLOCKED:LOCKED");
      return;
    }

    if (gateOpen) {
      Serial.println("CMD:OPEN:ALREADY_OPEN");
      sendGateStatus();
      return;
    }

    show("DASHBOARD", "OPENING GATE");

    openGate();

    Serial.println("CMD:OPEN:OK");
    return;
  }

  // ================= CLOSE =================
  if (command == "CLOSE") {

    if (!gateOpen) {
      Serial.println("CMD:CLOSE:ALREADY_CLOSED");
      sendGateStatus();
      return;
    }

    float distance = distanceCM();

    // Safety check
    if (distance <= WARNING_CM) {
      lights(false, true, false);

      show("CLOSE BLOCKED", "CAR DETECTED");

      beep(120);

      Serial.println("CMD:CLOSE:BLOCKED");
      return;
    }

    show("DASHBOARD", "CLOSING GATE");

    closeGate();

    Serial.println("CMD:CLOSE:OK");
    return;
  }
}

// =====================================================
// REMOTE CONTROL
// =====================================================
void checkRemote() {
  if (!IrReceiver.decode()) {
    return;
  }

  byte key = IrReceiver.decodedIRData.command;

  IrReceiver.resume();

  Serial.print("REMOTE = ");
  Serial.println(key);

  // ================= 8 = MASTER OFF / ON =================
  if (key == K8) {
    systemOn = !systemOn;

    lockMode = false;
    humidityAlert = false;

    buzzerOff();
    forceGateClosed();

    sendSystemStatus();

    if (!systemOn) {
      lights(false, false, false);

      show("SYSTEM OFF", "PRESS 8 TO ON");
    }
    else {
      autoMode = true;

      lights(false, false, true);

      show("SYSTEM ON", "AUTO MODE");

      sendModeStatus();

      beep(100);
    }

    return;
  }

  // While OFF only key 8 works
  if (!systemOn) {
    return;
  }

  // ================= 0 = HUMIDITY CUT-OFF =================
  if (key == K0) {
    toggleHumidityAlertSystem();
    return;
  }

  switch (key) {

    // 1 = OPEN
    case K1:
      openGate();
      break;

    // 2 = SAFE CLOSE
    case K2:
      safeCloseGate();
      break;

    // 3 = AUTO / MANUAL
    case K3:
      autoMode = !autoMode;

      show(
        "MODE CHANGED",
        autoMode ? "AUTO MODE" : "MANUAL MODE"
      );

      sendModeStatus();

      beep(100);
      break;

    // 4 = SOUND ON / OFF
    case K4:
      soundOn = !soundOn;

      buzzerOff();

      if (soundOn) {
        show("SOUND", "ON");
        beep(100);
      }
      else {
        show("SOUND", "MUTED");
      }

      break;

    // 5 = CARS ENTERED
    case K5:
      lcd.clear();

      lcd.print("CARS ENTERED");

      lcd.setCursor(0, 1);
      lcd.print("TOTAL: ");
      lcd.print(cars);

      sendCars();

      delay(1000);
      break;

    // 6 = LIVE DISTANCE
    case K6:
      showDistance(
        "LIVE DISTANCE",
        distanceCM()
      );

      delay(800);
      break;

    // 7 = LOCK / UNLOCK
    case K7:
      lockMode = !lockMode;

      if (lockMode) {
        forceGateClosed();

        lights(true, false, false);

        show("SECURITY MODE", "GATE LOCKED");

        beep(180);
      }
      else {
        lights(false, false, true);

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
// DISTANCE ZONES
// =====================================================
void handleDistanceZones(float d) {

  // Humidity warning has priority
  if (humidityAlert) {
    lights(true, false, false);

    show(
      "HIGH HUMIDITY!",
      "PRESS 0/BUTTON"
    );

    return;
  }

  // > 30 cm
  if (d > DETECT_CM) {
    buzzerOff();
    lights(false, false, true);

    show(
      autoMode ? "AUTO MODE" : "MANUAL MODE",
      "SYSTEM READY"
    );
  }

  // 21 - 30 cm
  else if (d > WARNING_CM) {
    buzzerOff();
    lights(false, false, true);

    showDistance("CAR APPROACH", d);
  }

  // 11 - 20 cm
  else if (d > DANGER_CM) {
    lights(false, true, false);

    warningBeep(900);

    showDistance("SLOW DOWN", d);
  }

  // 6 - 10 cm
  else if (d > OPEN_CM) {
    lights(true, false, false);

    warningBeep(300);

    showDistance(
      autoMode ? "GET CLOSER" : "WAIT ACCESS",
      d
    );
  }

  // <= 5 cm
  else {
    buzzerOff();

    if (autoMode) {
      openGate();
    }
    else {
      lights(true, false, false);

      show(
        "WAIT FOR ACCESS",
        "BUTTON OR KEY 1"
      );
    }
  }
}

// =====================================================
// ULTRASONIC
// =====================================================
float distanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
    pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.0343 / 2.0;
}

// =====================================================
// OPEN GATE
// =====================================================
void openGate() {
  if (
    gateOpen ||
    lockMode ||
    !systemOn
  ) {
    return;
  }

  gateOpen = true;
  openedAt = millis();

  lights(false, false, true);

  show(
    "ACCESS GRANTED",
    "GATE OPEN"
  );

  doubleBeep();

  gate.write(OPEN);

  sendGateStatus();
}

// =====================================================
// SAFE CLOSE
// =====================================================
void safeCloseGate() {
  if (!gateOpen) {
    return;
  }

  float distance = distanceCM();

  if (distance <= WARNING_CM) {
    lights(false, true, false);

    show(
      "CLOSE BLOCKED",
      "CAR DETECTED"
    );

    beep(120);
    return;
  }

  closeGate();
}

// =====================================================
// FORCE GATE CLOSED
// Used for Lock / Master OFF
// =====================================================
void forceGateClosed() {
  gate.write(CLOSED);

  bool wasOpen = gateOpen;

  gateOpen = false;

  if (wasOpen) {
    sendGateStatus();
  }
}

// =====================================================
// OPEN GATE TIMER
// =====================================================
void handleOpenGate(float distance) {
  unsigned long elapsed =
    millis() - openedAt;

  if (humidityAlert) {
    lights(true, false, false);
  }
  else {
    lights(false, false, true);
  }

  // First 7 seconds
  if (elapsed < 7000) {
    buzzerOff();

    show(
      "GATE OPEN",
      "PLEASE PROCEED"
    );

    return;
  }

  // Last 3 seconds
  if (elapsed < OPEN_TIME) {
    int secondsLeft =
      (OPEN_TIME - elapsed + 999) / 1000;

    lcd.setCursor(0, 0);
    lcd.print("CLOSING IN      ");

    lcd.setCursor(0, 1);
    lcd.print(secondsLeft);
    lcd.print(" SECONDS        ");

    warningBeep(1000);

    return;
  }

  buzzerOff();

  // Safety
  if (distance <= WARNING_CM) {
    lights(false, true, false);

    show(
      "CAR IN GATE",
      "PLEASE MOVE"
    );

    warningBeep(700);

    return;
  }

  // Successful automatic close
  closeGate();

  cars++;

  sendCars();

  lcd.clear();

  lcd.print("CAR ENTERED!");

  lcd.setCursor(0, 1);
  lcd.print("TOTAL: ");
  lcd.print(cars);

  doubleBeep();

  delay(1200);
}

// =====================================================
// CLOSE GATE
// =====================================================
void closeGate() {
  if (!gateOpen) {
    return;
  }

  lights(true, false, false);

  show(
    "GATE CLOSING",
    "PLEASE WAIT"
  );

  beep(100);
  delay(80);
  beep(100);

  gate.write(CLOSED);

  delay(900);

  gateOpen = false;

  sendGateStatus();

  if (humidityAlert) {
    lights(true, false, false);
  }
  else {
    lights(false, false, true);
  }

  buzzerOff();
}

// =====================================================
// DEMO
// =====================================================
void demo() {
  show(
    "DEMO MODE",
    "OUTPUT TEST"
  );

  lights(true, false, false);
  beep(80);
  delay(300);

  lights(false, true, false);
  beep(80);
  delay(300);

  lights(false, false, true);
  beep(80);
  delay(300);

  gate.write(OPEN);
  gateOpen = true;

  sendGateStatus();

  show(
    "DEMO MODE",
    "GATE OPEN"
  );

  delay(1200);

  gate.write(CLOSED);
  gateOpen = false;

  sendGateStatus();

  show(
    "DEMO MODE",
    "GATE CLOSED"
  );

  delay(1000);

  show(
    "DEMO COMPLETE",
    "SYSTEM READY"
  );
}

// =====================================================
// DASHBOARD STATUS
// =====================================================
void sendGateStatus() {
  Serial.print("GATE:");
  Serial.println(
    gateOpen ? "OPEN" : "CLOSED"
  );
}

void sendCars() {
  Serial.print("CARS:");
  Serial.println(cars);
}

void sendSystemStatus() {
  Serial.print("SYSTEM:");
  Serial.println(
    systemOn ? "ON" : "OFF"
  );
}

void sendModeStatus() {
  Serial.print("MODE:");
  Serial.println(
    autoMode ? "AUTO" : "MANUAL"
  );
}

void sendEnvironmentStatus() {
  if (!dhtValid) {
    return;
  }

  Serial.print("TEMP:");
  Serial.println(temperature, 1);

  Serial.print("HUM:");
  Serial.println(humidity, 1);
}

void sendDashboardStatus() {
  sendGateStatus();
  sendCars();
  sendSystemStatus();
  sendModeStatus();
  sendEnvironmentStatus();
}

// =====================================================
// ACTIVE BUZZER
// =====================================================
void buzzerOff() {
  digitalWrite(BUZZER, LOW);
  beepState = false;
}

void beep(unsigned int ms) {
  if (
    !soundOn ||
    !systemOn
  ) {
    return;
  }

  digitalWrite(BUZZER, HIGH);

  delay(ms);

  digitalWrite(BUZZER, LOW);
}

void doubleBeep() {
  if (
    !soundOn ||
    !systemOn
  ) {
    return;
  }

  beep(100);

  delay(80);

  beep(100);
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

  unsigned long now = millis();

  if (
    now - lastBeep >=
    interval
  ) {
    lastBeep = now;

    beepState =
      !beepState;

    digitalWrite(
      BUZZER,
      beepState ? HIGH : LOW
    );
  }
}

// =====================================================
// LEDs
// =====================================================
void lights(
  bool r,
  bool y,
  bool g
) {
  digitalWrite(
    RED,
    r ? HIGH : LOW
  );

  digitalWrite(
    YELLOW,
    y ? HIGH : LOW
  );

  digitalWrite(
    GREEN,
    g ? HIGH : LOW
  );
}

// =====================================================
// LCD
// =====================================================
void show(
  String line1,
  String line2
) {
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print(line2);
  lcd.print("                ");
}

void showDistance(
  String message,
  float distance
) {
  lcd.setCursor(0, 0);
  lcd.print(message);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(distance, 1);
  lcd.print(" cm     ");
}
