#include "Sensors.h"
#include "Calc.h"

void Sensors::begin()
{
  pinMode(PIN_SENSOR_LED, OUTPUT);
  digitalWrite(PIN_SENSOR_LED, HIGH);
  resetCalibration();
}

void Sensors::resetCalibration()
{
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) { minVal[i] = 1023; maxVal[i] = 0; }
}

// Removes ambient light: measure with the LED on, measure with it off, take the difference.
// This cancels most of the effect of sunlight or hall lighting.
uint16_t Sensors::readRaw(uint8_t i)
{
  digitalWrite(PIN_SENSOR_LED, HIGH);
  delayMicroseconds(100);
  int on = analogRead(SENSOR_PINS[i]);
  digitalWrite(PIN_SENSOR_LED, LOW);
  delayMicroseconds(100);
  int off = analogRead(SENSOR_PINS[i]);
  digitalWrite(PIN_SENSOR_LED, HIGH);
  // A black surface reflects little IR -> high value on TCRT5000 modules
  int diff = on - off;
  return (uint16_t)(diff < 0 ? 0 : diff);
}

void Sensors::calibrationSample()
{
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    uint16_t r = readRaw(i);
    if (r < minVal[i]) minVal[i] = r;
    if (r > maxVal[i]) maxVal[i] = r;
  }
}

bool Sensors::calibrationValid() const
{
  // Every sensor must have seen both black and white (range wide enough)
  for (uint8_t i = 0; i < SENSOR_COUNT; i++)
    if (maxVal[i] < minVal[i] || maxVal[i] - minVal[i] < 100) return false;
  return true;
}

int Sensors::read()
{
  for (uint8_t i = 0; i < SENSOR_COUNT; i++)
    value[i] = normalize(readRaw(i), minVal[i], maxVal[i]);
  position = computePosition(value, SENSOR_COUNT, position, LINE_THRESHOLD, lineFound);
  return position;
}

bool Sensors::markerSeen()
{
  // A white marker reflects a lot -> low value
  return analogRead(PIN_MARKER_RIGHT) < 300;
}
