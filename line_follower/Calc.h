// =============================================================================
//  Calc.h – Hardware-independent calculations (tested on a PC)
// =============================================================================
#pragma once
#include <stdint.h>

// Scales a raw value to 0..1000 using the calibrated min-max range
uint16_t normalize(uint16_t raw, uint16_t minVal, uint16_t maxVal);

// Line position by weighted average: 0..(n-1)*1000.
// If no sensor sees the line, returns the extreme on the side it was last seen and sets lineFound=false.
int computePosition(const uint16_t* values, uint8_t n, int lastPosition, int threshold, bool& lineFound);

// Speed profile that detects straights. Called every loop, returns the new target speed.
struct SpeedProfile {
  unsigned long straightStart = 0;
  bool onStraight = false;
  int currentSpeed = 0;
  int update(int error, unsigned long now, int baseSpeed, int maxSpeed,
             int limit, unsigned long requiredTime, int step);
};

// Lap timer: called on each rising edge of the marker sensor.
// The first marker starts the lap, the following ones give lap times.
struct LapCounter {
  unsigned long start = 0;
  unsigned long lastLap = 0;
  unsigned long bestLap = 0;
  int completed = 0;
  bool started = false;
  // Returns true when a lap is finished and writes the lap time into lapTime
  bool marker(unsigned long now, unsigned long& lapTime);
};
