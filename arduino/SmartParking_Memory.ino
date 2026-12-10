// Smart Parking System - Arduino UNO + Node-RED
#include <LiquidCrystal.h>
#include <Servo.h>
#include <IRremote.hpp>
#include <DHT.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <avr/pgmspace.h>

// Hardware pins and remote codes
const byte BUTTON = 2, RED = 3, YELLOW = 4, GREEN = 5, BUZZER = 6;
const byte SERVO_PIN = 7, IR_PIN = 8, TRIG = 9, ECHO = 10, DHT_PIN = 11;
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
Servo gate;
DHT dht(DHT_PIN, DHT11);
const byte K0 = 22, K1 = 12, K2 = 24, K3 = 94, K4 = 8, K5 = 28, K6 = 90, K7 = 66, K8 = 82, K9 = 74;

// Adjustable settings
float detectCM = 30, warningCM = 20, dangerCM = 10, openCM = 5, humidityLimit = 60;
unsigned long OPEN_TIME = 10000, ALERT_TIME = 10000;
const int CLOSED = 0, OPEN = 90;
const float NO_ECHO = 999;
const unsigned long CLEAR_TIME = 500, DETECTION_TIME = 500, CLOSE_MOVE_TIME = 900;
const unsigned long DHT_INTERVAL = 2000, DIST_INTERVAL = 100, COUNTDOWN_TIME = 3000;
const unsigned long BUTTON_DEBOUNCE = 30;

// System states
bool systemOn = true, autoMode = true, lockMode = false, soundOn = true;
bool gateOpen = false, closing = false, closeRequested = false, countOnClose = false;
bool vehicleReady = true, vehicleClearStarted = false, detectionStarted = false;
bool humidityAlert = false, humidityEnabled = true, humidityArmed = true;
bool clearStarted = false, buttonRaw = HIGH, buttonStable = HIGH;
float distance = NO_ECHO;
unsigned long cars = 0, openedAt = 0, closingAt = 0, alertAt = 0;
unsigned long lastDHT = 0, lastDistance = 0, clearSince = 0;
unsigned long vehicleClearSince = 0, detectionSince = 0, buttonChanged = 0;
unsigned long noticeAt = 0, noticeDuration = 0, demoAt = 0;
char notice1[17], notice2[17], previousLCD[2][17], serialLine[64];
byte serialLength = 0, demoStage = 0, beepCount = 0;
bool discardLine = false, beepHigh = false, customLCD = false;
unsigned long beepAt = 0, beepDuration = 0;
char customLine1[17] = "WELCOME", customLine2[17] = "SMART PARKING";

// LCD: update only changed text
void show(const char *a, const char *b) {
  const char *lines[] = {
    a, b
  };
  for (byte row = 0; row < 2; row++) {
    char text[17];
    snprintf_P(text, 17, PSTR("%-16.16s"), lines[row]);
    if (strcmp(previousLCD[row], text)) {
      lcd.setCursor(0, row);
      lcd.print(text);
      strcpy(previousLCD[row], text);
    }
  }
}
void notice(const char *a, const char *b, unsigned long duration = 800) {
  snprintf_P(notice1, 17, PSTR("%.16s"), a);
  snprintf_P(notice2, 17, PSTR("%.16s"), b);
  noticeAt = millis();
  noticeDuration = duration;
}
void distanceText(char *line) {
  if (distance == NO_ECHO) {
    strcpy_P(line, PSTR("OUT OF RANGE"));
    return;
  }
  char n[12];
  dtostrf(distance, 1, 1, n);
  snprintf_P(line, 17, PSTR("Dist: %s cm"), n);
}
void showDistance(const char *message) {
  char line[17];
  distanceText(line);
  show(message, line);
}

// LEDs and non-blocking buzzer
void lights(bool r, bool y, bool g) {
  digitalWrite(RED, r);
  digitalWrite(YELLOW, y);
  digitalWrite(GREEN, g);
}
void buzzerOff() {
  beepCount = 0;
  beepHigh = false;
  digitalWrite(BUZZER, LOW);
}
void beep(unsigned long duration = 100, byte count = 1) {
  if (!soundOn || !systemOn) return;
  beepAt = millis();
  beepDuration = duration;
  beepCount = count;
  beepHigh = true;
  digitalWrite(BUZZER, HIGH);
}
void updateBuzzer(unsigned long interval) {
  if (!soundOn || !systemOn) {
    buzzerOff();
    return;
  }
  unsigned long now = millis();
  if (beepCount) {
    if (beepHigh && now - beepAt >= beepDuration) {
      beepHigh = false;
      beepAt = now;
      beepCount--;
      digitalWrite(BUZZER, LOW);
    } else if (!beepHigh && now - beepAt >= 80) {
      beepHigh = true;
      beepAt = now;
      digitalWrite(BUZZER, HIGH);
    }
  } else digitalWrite(BUZZER, interval && (now / interval) % 2);
}

// Dashboard status and synchronization
void sendGateStatus() {
  Serial.print(F("GATE:"));
  Serial.println(gateOpen ? F("OPEN") : F("CLOSED"));
}
void sendCars() {
  Serial.print(F("CARS:"));
  Serial.println(cars);
}
void sendControlStatus() {
  Serial.print(F("SYSTEM:"));
  Serial.println(systemOn ? F("ON") : F("OFF"));
  Serial.print(F("MODE:"));
  Serial.println(autoMode ? F("AUTO") : F("MANUAL"));
  Serial.print(F("LOCK:"));
  Serial.println(lockMode ? F("ON") : F("OFF"));
  Serial.print(F("SOUND:"));
  Serial.println(soundOn ? F("ON") : F("OFF"));
  Serial.print(F("HUM_ENABLED:"));
  Serial.println(humidityEnabled ? F("ON") : F("OFF"));
  Serial.print(F("HUM_ACTIVE:"));
  Serial.println(humidityAlert ? F("ON") : F("OFF"));
}
void sendSettings() {
  Serial.print(F("DETECT_LIMIT:"));
  Serial.println(detectCM, 1);
  Serial.print(F("WARNING_LIMIT:"));
  Serial.println(warningCM, 1);
  Serial.print(F("DANGER_LIMIT:"));
  Serial.println(dangerCM, 1);
  Serial.print(F("OPEN_LIMIT:"));
  Serial.println(openCM, 1);
  Serial.print(F("HUM_LIMIT:"));
  Serial.println(humidityLimit, 1);
  Serial.print(F("OPEN_TIME:"));
  Serial.println(OPEN_TIME / 1000);
  Serial.print(F("ALERT_TIME:"));
  Serial.println(ALERT_TIME / 1000);
}
void sendLCDStatus() {
  Serial.print(F("LCD_MODE:"));
  Serial.println(customLCD ? F("CUSTOM") : F("AUTO"));
  Serial.print(F("LCD1:"));
  Serial.println(customLine1);
  Serial.print(F("LCD2:"));
  Serial.println(customLine2);
}
void sendStatus() {
  sendGateStatus();
  sendCars();
  sendControlStatus();
  sendSettings();
  sendLCDStatus();
}

// Ultrasonic sensor
// Convert echo round-trip duration (microseconds) to distance (cm).
// A missing echo is represented by the sentinel value 999, not a measured distance.
float distanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO, HIGH, 30000);
  if (!duration) return NO_ECHO;
  float d = duration*0.0343f / 2;
  return d <= 400 ? d : NO_ECHO;
}
// Model closing logic: no echo is treated as an empty path
bool safeDistance() {
  return distance > warningCM;
}
void updateSafety() {
  if (!safeDistance()) {
    clearStarted = false;
    return;
  }
  if (!clearStarted) {
    clearStarted = true;
    clearSince = millis();
  }
}
bool clearForClose() {
  return safeDistance() && clearStarted && millis() - clearSince >= CLEAR_TIME && millis() - lastDistance <= 250;
}

// Confirm stable vehicle detection before opening
void updateVehicleDetection() {
  bool valid = systemOn && autoMode && !lockMode && !gateOpen && !closing &&
  !demoStage && !humidityAlert && vehicleReady && distance >= 2 && distance <= openCM;
  if (!valid) {
    detectionStarted = false;
    return;
  }
  if (!detectionStarted) {
    detectionStarted = true;
    detectionSince = millis();
  }
}
bool vehicleConfirmed() {
  return detectionStarted && distance >= 2 && distance <= openCM &&
  millis() - detectionSince >= DETECTION_TIME && millis() - lastDistance <= 250;
}
void updateVehicleCycle() {
  if (gateOpen || closing) {
    vehicleClearStarted = false;
    return;
  }
  if (distance == NO_ECHO || distance > detectCM) {
    if (!vehicleClearStarted) {
      vehicleClearStarted = true;
      vehicleClearSince = millis();
    }
    if (millis() - vehicleClearSince >= CLEAR_TIME) vehicleReady = true;
  } else vehicleClearStarted = false;
}
void updateDistance() {
  if (millis() - lastDistance < DIST_INTERVAL) return;
  if (millis() - lastDistance > 250) {
    clearStarted = false;
    vehicleClearStarted = false;
    detectionStarted = false;
  }
  distance = distanceCM();
  lastDistance = millis();
  updateSafety();
  updateVehicleCycle();
  updateVehicleDetection();
  Serial.print(F("Distance: "));
  Serial.println(distance, 2);
}

// Gate control
void openGate() {
  if (!systemOn || lockMode) return;
  closeRequested = false;
  detectionStarted = false;
  if (gateOpen && !closing) {
    openedAt = millis();
    return;
  }
  closing = false;
  countOnClose = false;
  gateOpen = true;
  vehicleReady = false;
  vehicleClearStarted = false;
  clearStarted = false;
  openedAt = millis();
  gate.write(OPEN);
  sendGateStatus();
  beep(100, 2);
  notice("ACCESS GRANTED", "GATE OPEN");
}
bool safeCloseGate(bool count = false) {
  if (!gateOpen || closing || !clearForClose()) return false;
  closing = true;
  countOnClose = count;
  closingAt = millis();
  gate.write(CLOSED);
  beep(100, 2);
  return true;
}
void requestClose() {
  demoStage = 0;
  if (gateOpen && !closing) {
    closeRequested = true;
    notice("CLOSE REQUEST", "CHECKING GATE");
  }
}
void updateGate() {
  if (closing) {
    // Reopen if an obstacle appears during closing
    if (!safeDistance() || millis() - lastDistance > 250) {
      gate.write(OPEN);
      closing = false;
      countOnClose = false;
      openedAt = millis();
      clearStarted = false;
      if (demoStage == 5) demoStage = 4;
      notice("CLOSE BLOCKED", "GATE REOPENED");
      Serial.println(F("CMD:CLOSE:BLOCKED"));
      return;
    }
    if (millis() - closingAt >= CLOSE_MOVE_TIME) {
      closing = false;
      gateOpen = false;
      closeRequested = false;
      vehicleClearStarted = false;
      detectionStarted = false;
      sendGateStatus();
      if (countOnClose) {
        cars++;
        sendCars();
        char line[17];
        snprintf_P(line, 17, PSTR("TOTAL: %lu"), cars);
        notice("CAR ENTERED!", line, 2000);
        beep(100, 2);
      }
      countOnClose = false;
    }
  } else if (gateOpen && !demoStage) {
    bool expired = millis() - openedAt >= OPEN_TIME;
    if ((closeRequested || lockMode || !systemOn || expired) && clearForClose())
    safeCloseGate(expired && systemOn && !lockMode && !closeRequested);
  }
}

// DHT11 and humidity alert
void stopHumidityAlert() {
  humidityAlert = false;
  Serial.println(F("HUM_ACTIVE:OFF"));
}
void setHumidityEnabled(bool enabled) {
  if (humidityEnabled == enabled) {
    sendControlStatus();
    return;
  }
  humidityEnabled = enabled;
  stopHumidityAlert();
  humidityArmed = enabled;
  notice("HUMIDITY ALERT", enabled ? "ENABLED" : "DISABLED");
  Serial.println(enabled ? F("HUMIDITY:ENABLED") : F("HUMIDITY:DISABLED"));
  sendControlStatus();
  beep(80);
}
void updateDHT() {
  if (millis() - lastDHT < DHT_INTERVAL) return;
  lastDHT = millis();
  float h = dht.readHumidity(), t = dht.readTemperature();
  if (isnan(h) || isnan(t) || isinf(h) || isinf(t) || h < 0 || h > 100) {
    Serial.println(F("DHT:READ_FAILED"));
    return;
  }
  Serial.print(F("TEMP:"));
  Serial.println(t, 1);
  Serial.print(F("HUM:"));
  Serial.println(h, 1);
  if (h < humidityLimit) humidityArmed = true;
  if (systemOn && humidityEnabled && humidityArmed && !humidityAlert && h >= humidityLimit) {
    humidityAlert = true;
    humidityArmed = false;
    alertAt = millis();
    detectionStarted = false;
    Serial.println(F("HUMIDITY:ALERT"));
    Serial.println(F("HUM_ACTIVE:ON"));
  }
}
void updateHumidityAlert() {
  if (humidityAlert && millis() - alertAt >= ALERT_TIME) {
    stopHumidityAlert();
    Serial.println(F("HUMIDITY:ALERT_OFF"));
  }
}

// Shared remote and dashboard controls
void setSystem(bool enabled) {
  if (systemOn == enabled) {
    sendControlStatus();
    return;
  }
  systemOn = enabled;
  lockMode = false;
  demoStage = 0;
  detectionStarted = false;
  stopHumidityAlert();
  buzzerOff();
  if (enabled) {
    autoMode = true;
    closeRequested = false;
  }
  else if (gateOpen && !closing) requestClose();
  sendControlStatus();
}
void setMode(bool automatic) {
  autoMode = automatic;
  detectionStarted = false;
  notice("MODE CHANGED", autoMode ? "AUTO MODE" : "MANUAL MODE");
  sendControlStatus();
  beep();
}
void setSound(bool enabled) {
  soundOn = enabled;
  buzzerOff();
  notice("SOUND", enabled ? "ON" : "MUTED");
  sendControlStatus();
  if (enabled) beep();
}
void setLock(bool enabled) {
  lockMode = enabled;
  demoStage = 0;
  detectionStarted = false;
  if (enabled && gateOpen && !closing) requestClose();
  if (!enabled) closeRequested = false;
  notice("LOCK MODE", enabled ? "LOCKED" : "UNLOCKED");
  sendControlStatus();
  beep();
}
void displayCars() {
  char line[17];
  snprintf_P(line, 17, PSTR("TOTAL: %lu"), cars);
  notice("CARS ENTERED", line, 2000);
  sendCars();
}
void displayDistance() {
  char line[17];
  distanceText(line);
  notice("LIVE DISTANCE", line);
}
void startDemo() {
  if (!systemOn || lockMode || gateOpen) return;
  detectionStarted = false;
  demoStage = 1;
  demoAt = millis();
  beep(80);
}

// Validate custom LCD messages
bool updateLCD(char *c) {
  if (!strcmp_P(c, PSTR("LCD_AUTO"))) {
    customLCD = false;
    Serial.println(F("CMD:LCD_AUTO:OK"));
    sendLCDStatus();
    return true;
  }
  if (strncmp_P(c, PSTR("LCD1:"), 5) && strncmp_P(c, PSTR("LCD2:"), 5)) return false;
  char *value = c + 5;
  bool valid = strlen(value) <= 16;
  for (byte i = 0; value[i]; i++) if (value[i] < 32 || value[i] > 126) valid = false;
  if (!valid) {
    Serial.println(F("CMD:LCD:INVALID"));
    sendLCDStatus();
    return true;
  }
  strcpy(c[3] == '1' ? customLine1 : customLine2, value);
  customLCD = true;
  Serial.println(F("CMD:LCD:OK"));
  sendLCDStatus();
  return true;
}

// Validate adjustable settings
bool updateThreshold(char *c) {
  char *sep = strchr(c, ':');
  if (!sep) return false;
  *sep = 0;
  char *end;
  float v = strtod(sep + 1, & end);
  bool accepted = false;
  if (end != sep + 1 && *end == 0 && !isnan(v) && !isinf(v)) {
    if (!strcmp_P(c, PSTR("SET_HUMIDITY")) && v >= 0 && v <= 100) {
      humidityLimit = v;
      humidityArmed = true;
      stopHumidityAlert();
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_DETECT")) && v > warningCM && v <= 400) {
      detectCM = v;
      vehicleClearStarted = false;
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_WARNING")) && v > dangerCM && v < detectCM) {
      warningCM = v;
      clearStarted = false;
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_DANGER")) && v > openCM && v < warningCM) {
      dangerCM = v;
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_OPEN")) && v >= 2 && v < dangerCM) {
      openCM = v;
      detectionStarted = false;
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_OPEN_TIME")) && v >= 5 && v <= 60 && floor(v) == v) {
      OPEN_TIME = (unsigned long) v*1000UL;
      accepted = true;
    }
    else if (!strcmp_P(c, PSTR("SET_ALERT_TIME")) && v >= 1 && v <= 60 && floor(v) == v) {
      ALERT_TIME = (unsigned long) v*1000UL;
      accepted = true;
    }
  }
  Serial.println(accepted ? F("CMD:SET:OK") : F("CMD:SET:INVALID"));
  sendSettings();
  return true;
}

// Commands from Node-RED
// Commands are newline-terminated; the serial reader limits work per loop.
void processCommand(char *c) {
  if (!strcmp_P(c, PSTR("STATUS"))) {
    sendStatus();
    return;
  }
  if (!strcmp_P(c, PSTR("SYSTEM_ON"))) {
    setSystem(true);
    return;
  }
  if (!strcmp_P(c, PSTR("SYSTEM_OFF"))) {
    setSystem(false);
    return;
  }
  if (updateLCD(c) || updateThreshold(c)) return;
  if (!systemOn) {
    Serial.println(F("CMD:BLOCKED:SYSTEM_OFF"));
    return;
  }
  if (!strcmp_P(c, PSTR("OPEN"))) {
    if (lockMode) Serial.println(F("CMD:OPEN:BLOCKED:LOCKED"));
    else {
      demoStage = 0;
      Serial.println(F("OPEN_SOURCE:DASHBOARD"));
      openGate();
      Serial.println(F("CMD:OPEN:OK"));
    }
  } else if (!strcmp_P(c, PSTR("CLOSE"))) {
    if (!gateOpen) Serial.println(F("CMD:CLOSE:ALREADY_CLOSED"));
    else if (closing) Serial.println(F("CMD:CLOSE:IN_PROGRESS"));
    else {
      requestClose();
      Serial.println(F("CMD:CLOSE:REQUESTED"));
    }
  } else if (!strcmp_P(c, PSTR("AUTO"))) setMode(true);
  else if (!strcmp_P(c, PSTR("MANUAL"))) setMode(false);
  else if (!strcmp_P(c, PSTR("SOUND_ON"))) setSound(true);
  else if (!strcmp_P(c, PSTR("SOUND_OFF"))) setSound(false);
  else if (!strcmp_P(c, PSTR("LOCK"))) setLock(true);
  else if (!strcmp_P(c, PSTR("UNLOCK"))) setLock(false);
  else if (!strcmp_P(c, PSTR("HUM_ON"))) setHumidityEnabled(true);
  else if (!strcmp_P(c, PSTR("HUM_OFF"))) setHumidityEnabled(false);
  else if (!strcmp_P(c, PSTR("HUM_RESET"))) {
    stopHumidityAlert();
    Serial.println(F("HUMIDITY:RESET"));
  }
  else if (!strcmp_P(c, PSTR("SHOW_CARS"))) displayCars();
  else if (!strcmp_P(c, PSTR("SHOW_DISTANCE"))) displayDistance();
  else if (!strcmp_P(c, PSTR("DEMO"))) startDemo();
  else Serial.println(F("CMD:UNKNOWN"));
}
void checkDashboardCommands() {
  byte budget = 64;
  while (Serial.available() && budget--) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (!discardLine && serialLength) {
        serialLine[serialLength] = 0;
        processCommand(serialLine);
      }
      serialLength = 0;
      discardLine = false;
    } else if (!discardLine) {
      if (c == 0) discardLine = true;
      else if (serialLength < sizeof(serialLine) - 1) serialLine[serialLength++] = c;
      else discardLine = true;
    }
  }
}

// Push button debounce
void checkButton() {
  bool raw = digitalRead(BUTTON);
  unsigned long now = millis();
  if (raw != buttonRaw) {
    buttonRaw = raw;
    buttonChanged = now;
  }
  if (raw == buttonStable || now - buttonChanged < BUTTON_DEBOUNCE) return;
  buttonStable = raw;
  if (raw != LOW || !systemOn) return;
  if (humidityAlert) {
    stopHumidityAlert();
    notice("HUMIDITY ALERT", "RESET");
    Serial.println(F("HUMIDITY:RESET"));
  }
  else if (!lockMode && !gateOpen) {
    demoStage = 0;
    Serial.println(F("OPEN_SOURCE:BUTTON"));
    openGate();
  }
}

// IR remote control
void checkRemote() {
  if (!IrReceiver.decode()) return;
  byte key = IrReceiver.decodedIRData.command;
  bool repeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
  bool valid = IrReceiver.decodedIRData.protocol != UNKNOWN;
  IrReceiver.resume();
  if (repeat || !valid) return;
  if (key == K8) {
    setSystem(!systemOn);
    return;
  }
  if (!systemOn) return;
  switch (key) {
    case K0: setHumidityEnabled(!humidityEnabled);
    break;
    case K1: demoStage = 0;
    if (!lockMode) {
      Serial.println(F("OPEN_SOURCE:REMOTE"));
      openGate();
    }
    break;
    case K2: requestClose();
    break;
    case K3: setMode(!autoMode);
    break;
    case K4: setSound(!soundOn);
    break;
    case K5: displayCars();
    break;
    case K6: displayDistance();
    break;
    case K7: setLock(!lockMode);
    break;
    case K9: startDemo();
    break;
  }
}

// Non-blocking demo
void updateDemo() {
  if (!demoStage) return;
  unsigned long elapsed = millis() - demoAt;
  if (demoStage < 3 && elapsed >= 380) {
    demoStage++;
    demoAt = millis();
    beep(80);
  }
  else if (demoStage == 3 && elapsed >= 380) {
    Serial.println(F("OPEN_SOURCE:DEMO"));
    openGate();
    demoStage = 4;
    demoAt = millis();
  }
  else if (demoStage == 4 && elapsed >= 1200) {
    if (safeCloseGate()) demoStage = 5;
  }
  else if (demoStage == 5 && !closing) {
    demoStage = 0;
    notice("DEMO COMPLETE", "SYSTEM READY");
  }
}

// LCD, LEDs and warning sounds
void render() {
  static unsigned long lastRender = 0;
  if (millis() - lastRender < 100) return;
  lastRender = millis();
  unsigned long interval = 0;
  bool safety = false;
  if (closing) {
    lights(true, false, false);
    show("GATE CLOSING", "PLEASE WAIT");
    safety = true;
  }
  else if (!systemOn || lockMode) {
    lights(systemOn, false, false);
    if (gateOpen) show("GATE NOT CLEAR", "PLEASE MOVE");
    else show(systemOn ? "LOCK MODE" : "SYSTEM OFF", systemOn ? "GATE LOCKED" : "PRESS 8 TO ON");
  } else if (gateOpen) {
    unsigned long elapsed = millis() - openedAt;
    lights(humidityAlert, false, !humidityAlert);
    if (closeRequested || (!demoStage && elapsed >= OPEN_TIME) || (demoStage == 4 && millis() - demoAt >= 1200)) {
      lights(humidityAlert, true, false);
      safety = true;
      interval = 700;
      if (!safeDistance()) show("CAR IN GATE", "PLEASE MOVE");
      else show("CHECKING GATE", "PLEASE WAIT");
    } else if (!demoStage && elapsed >= OPEN_TIME - COUNTDOWN_TIME) {
      char line[17];
      snprintf_P(line, 17, PSTR("%lu SECONDS"), (OPEN_TIME - elapsed + 999) / 1000);
      show("CLOSING IN", line);
      interval = 1000;
      safety = true;
    } else show("GATE OPEN", "PLEASE PROCEED");
  } else if (demoStage && demoStage <= 3) {
    lights(demoStage == 1, demoStage == 2, demoStage == 3);
    show("DEMO MODE", "OUTPUT TEST");
  } else if (humidityAlert) {
    lights(true, false, false);
    show("HIGH HUMIDITY!", "PRESS 0/BUTTON");
  }
  else if (!vehicleReady) {
    lights(false, false, true);
    show("GATE CLOSED", "WAIT NEXT CAR");
  }
  else if (distance == NO_ECHO || distance > detectCM) {
    lights(false, false, true);
    // Custom LCD text is shown only while waiting
    if (customLCD) show(customLine1, customLine2);
    else show(autoMode ? "AUTO MODE" : "MANUAL MODE", "SYSTEM READY");
  } else if (distance > warningCM) {
    lights(false, false, true);
    showDistance("CAR APPROACH");
  }
  else if (distance > dangerCM) {
    lights(false, true, false);
    showDistance("SLOW DOWN");
    interval = 900;
  }
  else if (distance > openCM) {
    lights(true, false, false);
    showDistance(autoMode ? "GET CLOSER" : "WAIT ACCESS");
    interval = 300;
  }
  else if (autoMode) {
    if (vehicleConfirmed()) {
      Serial.println(F("OPEN_SOURCE:AUTO"));
      openGate();
    }
    else {
      lights(true, false, false);
      show("CHECKING CAR", "PLEASE WAIT");
    }
  } else {
    lights(true, false, false);
    show("WAIT FOR ACCESS", "BUTTON OR KEY 1");
  }
  if (systemOn && !lockMode && !closing && !humidityAlert && !safety &&
  noticeDuration && millis() - noticeAt < noticeDuration) show(notice1, notice2);
  updateBuzzer(interval);
}

// Setup and main loop
// Each update function manages its own timing to avoid long blocking delays.
void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  gate.attach(SERVO_PIN);
  gate.write(CLOSED);
  IrReceiver.begin(IR_PIN, DISABLE_LED_FEEDBACK);
  lcd.begin(16, 2);
  Serial.begin(9600);
  dht.begin();
  sendStatus();
  beep(100, 2);
}
void loop() {
  checkDashboardCommands();
  checkRemote();
  checkButton();
  updateDistance();
  updateDHT();
  updateHumidityAlert();
  updateGate();
  updateDemo();
  render();
}
