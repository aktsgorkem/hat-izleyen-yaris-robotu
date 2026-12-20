// Array of 5 analog line sensors: calibration, reading, position
#pragma once
#include <Arduino.h>
#include "Config.h"

class Sensors {
public:
  uint16_t minVal[SENSOR_COUNT];
  uint16_t maxVal[SENSOR_COUNT];
  uint16_t value[SENSOR_COUNT];      // Normalised (0-1000), 1000 = full black
  bool lineFound = false;
  int  position = POSITION_CENTER;

  void begin();
  void resetCalibration();
  void calibrationSample();          // Called repeatedly during calibration
  bool calibrationValid() const;
  int  read();                       // Returns the position (0..4000)
  bool markerSeen();                 // Does the right marker sensor see a white marker?
private:
  uint16_t readRaw(uint8_t i);
};
