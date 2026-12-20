// =============================================================================
//  LINE FOLLOWER RACER – Arduino Nano
//  5 analog sensors + PID + a speed profile that speeds up on straights + lap timer
//
//  Usage:
//    Hold the button for 1 s  -> automatic calibration (robot turns left and right on the spot)
//    Short press              -> start / stop the race (3 s countdown)
//    Serial (115200 baud)     -> parameter tuning and telemetry, type "help"
// =============================================================================
#include <EEPROM.h>
#include "Config.h"
#include "Calc.h"
#include "Motors.h"
#include "Sensors.h"
#include "PID.h"
#include "Params.h"

const int EEPROM_PARAMS = 0;
const int EEPROM_CALIBRATION = 64;
const uint16_t CALIBRATION_SIGNATURE = 0xCA1B;

enum State { IDLE, CALIBRATING, COUNTDOWN, RACING, FINISHED };
const char* STATE_NAME[] = { "IDLE", "CALIBRATING", "COUNTDOWN", "RACING", "FINISHED" };
State state = IDLE;

Motors motors;
Sensors sensors;
Params par;
PID pid(DEFAULT_KP, DEFAULT_KI, DEFAULT_KD, 400);
SpeedProfile speedProfile;
LapCounter laps;

unsigned long stateTime = 0;
unsigned long lastLoop = 0;
unsigned long lastTelemetry = 0;
bool telemetry = false;
bool markerPrev = false;
int  lastSpeed = 0;

// Button
bool buttonPrev = HIGH;
unsigned long buttonPressedAt = 0;
bool longHandled = false;

// Serial line buffer
char line[24];
uint8_t lineLength = 0;

// -----------------------------------------------------------------------------
void beep(int ms) { tone(PIN_BUZZER, 2500, ms); }

void setState(State s)
{
  state = s;
  stateTime = millis();
  Serial.print(F("State: ")); Serial.println(STATE_NAME[s]);
}

// ---------------- EEPROM ----------------
void loadParams()
{
  EEPROM.get(EEPROM_PARAMS, par);
  if (par.signature != 0x5A17 || par.checksum != paramsChecksum(par)) {
    paramsDefault(par);
    Serial.println(F("EEPROM empty/corrupt: using default parameters"));
  }
  pid.setGains(par.kp, par.ki, par.kd);
}

void saveParams() { par.checksum = paramsChecksum(par); EEPROM.put(EEPROM_PARAMS, par); }

void saveCalibration()
{
  EEPROM.put(EEPROM_CALIBRATION, CALIBRATION_SIGNATURE);
  EEPROM.put(EEPROM_CALIBRATION + 2, sensors.minVal);
  EEPROM.put(EEPROM_CALIBRATION + 2 + sizeof(sensors.minVal), sensors.maxVal);
}

bool loadCalibration()
{
  uint16_t signature = 0;
  EEPROM.get(EEPROM_CALIBRATION, signature);
  if (signature != CALIBRATION_SIGNATURE) return false;
  EEPROM.get(EEPROM_CALIBRATION + 2, sensors.minVal);
  EEPROM.get(EEPROM_CALIBRATION + 2 + sizeof(sensors.minVal), sensors.maxVal);
  return sensors.calibrationValid();
}

void showParams()
{
  Serial.print(F("kp=")); Serial.print(par.kp, 4);
  Serial.print(F(" ki=")); Serial.print(par.ki, 4);
  Serial.print(F(" kd=")); Serial.print(par.kd, 4);
  Serial.print(F(" v=")); Serial.print(par.baseSpeed);
  Serial.print(F(" vmax=")); Serial.print(par.maxSpeed);
  Serial.print(F(" laps=")); Serial.println(par.laps);
}

// ---------------- Calibration: the robot turns left and right on the spot ----------------
void calibrationStep()
{
  unsigned long elapsed = millis() - stateTime;
  sensors.calibrationSample();
  // 0-0.5 s right, 0.5-1.5 s left, 1.5-2.5 s right, 2.5-3 s left (back to centre)
  int dir = (elapsed < 500) ? 1 : (elapsed < 1500) ? -1 : (elapsed < 2500) ? 1 : -1;
  motors.drive(90 * dir, -90 * dir);
  if (elapsed >= 3000) {
    motors.brake();
    if (sensors.calibrationValid()) {
      saveCalibration();
      Serial.println(F("Calibration done and saved"));
      beep(100);
    } else {
      Serial.println(F("Calibration FAILED: every sensor must see both black and white"));
      beep(800);
    }
    setState(IDLE);
  }
}

// ---------------- Race loop ----------------
void raceStep()
{
  unsigned long now = millis();
  if (now - lastLoop < LOOP_MS) return;
  float dt = (now - lastLoop) / 1000.0f;
  lastLoop = now;

  int position = sensors.read();
  int error = position - POSITION_CENTER;     // -2000 (left) ... +2000 (right)

  int speed = speedProfile.update(error, now, par.baseSpeed, par.maxSpeed,
                                  STRAIGHT_ERROR_LIMIT, STRAIGHT_TIME_MS, ACCEL_STEP);
  if (!sensors.lineFound) speed = par.baseSpeed / 2;   // Line lost: slow down and search with the hardest turn
  lastSpeed = speed;

  float correction = pid.update((float)error, dt);
  // Positive error (line on the right) -> turn right: left wheel faster, right wheel slower
  motors.drive(speed + (int)correction, speed - (int)correction);

  // Lap counting (rising edge of the marker sensor)
  bool marker = sensors.markerSeen();
  if (marker && !markerPrev) {
    unsigned long lapTime;
    if (laps.marker(now, lapTime)) {
      Serial.print(F("LAP ")); Serial.print(laps.completed);
      Serial.print(F(": ")); Serial.print(lapTime / 1000.0f, 3);
      Serial.print(F(" s  (best ")); Serial.print(laps.bestLap / 1000.0f, 3); Serial.println(F(" s)"));
      beep(60);
      if (par.laps > 0 && laps.completed >= par.laps) {
        motors.brake();
        setState(FINISHED);
      }
    } else if (laps.started && laps.completed == 0) {
      Serial.println(F("Lap timer started"));
    }
  }
  markerPrev = marker;

  if (telemetry && now - lastTelemetry >= 50) {        // 20 Hz
    lastTelemetry = now;
    Serial.print(position); Serial.print(',');
    Serial.print(error); Serial.print(',');
    Serial.print(speed); Serial.print(',');
    Serial.println((int)correction);                    // Plots nicely in the Arduino Serial Plotter
  }
}

void startRace()
{
  pid.setGains(par.kp, par.ki, par.kd);
  pid.reset();
  speedProfile = SpeedProfile();
  laps = LapCounter();
  markerPrev = sensors.markerSeen();
  setState(COUNTDOWN);
}

// ---------------- Button ----------------
void readButton()
{
  bool b = digitalRead(PIN_BUTTON);
  unsigned long now = millis();
  if (b == LOW && buttonPrev == HIGH) { buttonPressedAt = now; longHandled = false; }
  if (b == LOW && !longHandled && now - buttonPressedAt > 1000) {      // Long press
    longHandled = true;
    if (state == IDLE || state == FINISHED) {
      sensors.resetCalibration();
      setState(CALIBRATING);
    }
  }
  if (b == HIGH && buttonPrev == LOW && !longHandled && now - buttonPressedAt > 30) {  // Short press
    if (state == RACING || state == COUNTDOWN) { motors.brake(); setState(IDLE); }
    else if (state == IDLE || state == FINISHED) startRace();
  }
  buttonPrev = b;
}

// ---------------- Serial commands ----------------
void handleCommand(const char* s)
{
  if (strcmp(s, "help") == 0) {
    Serial.println(F("kp= ki= kd= v= vmax= laps= | show save defaults cal start stop tel sensors"));
  } else if (strcmp(s, "show") == 0) {
    showParams();
  } else if (strcmp(s, "save") == 0) {
    saveParams(); Serial.println(F("Saved"));
  } else if (strcmp(s, "defaults") == 0) {
    paramsDefault(par); pid.setGains(par.kp, par.ki, par.kd); showParams();
  } else if (strcmp(s, "cal") == 0) {
    sensors.resetCalibration(); setState(CALIBRATING);
  } else if (strcmp(s, "start") == 0) {
    startRace();
  } else if (strcmp(s, "stop") == 0) {
    motors.brake(); setState(IDLE);
  } else if (strcmp(s, "tel") == 0) {
    telemetry = !telemetry;
    Serial.println(telemetry ? F("Telemetry on: position,error,speed,correction") : F("Telemetry off"));
  } else if (strcmp(s, "sensors") == 0) {
    sensors.read();
    for (uint8_t i = 0; i < SENSOR_COUNT; i++) { Serial.print(sensors.value[i]); Serial.print(' '); }
    Serial.print(F(" position=")); Serial.println(sensors.position);
  } else if (paramsCommand(par, s)) {
    pid.setGains(par.kp, par.ki, par.kd);
    showParams();
  } else {
    Serial.print(F("Unknown command: ")); Serial.println(s);
  }
}

void readSerial()
{
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (lineLength > 0) { line[lineLength] = 0; handleCommand(line); lineLength = 0; }
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = c;
    }
  }
}

// -----------------------------------------------------------------------------
void setup()
{
  Serial.begin(SERIAL_BAUD);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  motors.begin();
  sensors.begin();
  loadParams();
  if (loadCalibration()) Serial.println(F("Calibration loaded from EEPROM"));
  else Serial.println(F("No calibration: hold the button for 1 s"));
  showParams();
  Serial.println(F("Ready. Type 'help'."));
}

void loop()
{
  readSerial();
  readButton();

  switch (state) {
    case IDLE:
      digitalWrite(PIN_LED, (millis() / 500) % 2);
      break;
    case CALIBRATING:
      digitalWrite(PIN_LED, (millis() / 100) % 2);
      calibrationStep();
      break;
    case COUNTDOWN: {
      unsigned long elapsed = millis() - stateTime;
      digitalWrite(PIN_LED, HIGH);
      if (elapsed / 1000 != (elapsed - 2) / 1000 && elapsed < 3000) beep(80);   // Beep every second
      if (elapsed >= 3000) { beep(300); lastLoop = millis(); setState(RACING); }
      break;
    }
    case RACING:
      raceStep();
      break;
    case FINISHED:
      digitalWrite(PIN_LED, HIGH);
      break;
  }
}
