// =============================================================================
//  LINE FOLLOWER RACER – Config.h  (Arduino Nano / Uno)
// =============================================================================
#pragma once
#include <Arduino.h>

// ---------------- Sensor array (QTR-5A / 5x TCRT5000, analog) ----------------
const uint8_t SENSOR_COUNT = 5;
const uint8_t SENSOR_PINS[SENSOR_COUNT] = { A0, A1, A2, A3, A6 };  // left to right (A6 is analog-only on the Nano)
const uint8_t PIN_SENSOR_LED   = 12;   // Switches the sensor IR LEDs (for ambient light measurement)
const uint8_t PIN_MARKER_RIGHT = A7;   // Right-hand start/finish marker sensor (analog, Nano)

// ---------------- TB6612FNG motor driver ----------------
const uint8_t PIN_PWMA = 5,  PIN_AIN1 = 7, PIN_AIN2 = 8;   // Left motor
const uint8_t PIN_PWMB = 6,  PIN_BIN1 = 9, PIN_BIN2 = 4;   // Right motor
const uint8_t PIN_STBY = 10;

// ---------------- Interface ----------------
const uint8_t PIN_BUTTON = 2;          // Short press: start/stop, long press (1 s): calibration
const uint8_t PIN_LED    = 13;
const uint8_t PIN_BUZZER = 3;

// ---------------- Position ----------------
// Position 0 (line far left) ... 4000 (far right), centre 2000
const int POSITION_CENTER = 2000;
const int LINE_THRESHOLD  = 200;       // A sensor below this normalised value (0-1000) doesn't see the line

// ---------------- Default parameters (changed over serial and saved to EEPROM) ----------------
const float DEFAULT_KP = 0.08f;
const float DEFAULT_KI = 0.0f;
const float DEFAULT_KD = 0.9f;
const int   DEFAULT_BASE_SPEED = 150;  // In corners
const int   DEFAULT_MAX_SPEED  = 230;  // On straights
const int   DEFAULT_LAP_COUNT  = 2;    // Stop after this many laps

// ---------------- Speed profile ----------------
const int  STRAIGHT_ERROR_LIMIT = 250;         // |error| below this counts as being on a straight
const unsigned long STRAIGHT_TIME_MS = 150;    // Speed up after this long on a straight
const int  ACCEL_STEP = 4;                     // Speed increase per loop (smooth acceleration)

const unsigned long LOOP_MS = 2;               // Control loop period (500 Hz)
const long SERIAL_BAUD = 115200;
