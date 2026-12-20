#include "Calc.h"

uint16_t normalize(uint16_t raw, uint16_t minVal, uint16_t maxVal)
{
  if (maxVal <= minVal) return 0;
  if (raw <= minVal) return 0;
  if (raw >= maxVal) return 1000;
  return (uint16_t)(((uint32_t)(raw - minVal) * 1000UL) / (maxVal - minVal));
}

int computePosition(const uint16_t* values, uint8_t n, int lastPosition, int threshold, bool& lineFound)
{
  uint32_t weighted = 0;
  uint32_t total = 0;
  lineFound = false;
  for (uint8_t i = 0; i < n; i++) {
    uint16_t v = values[i];
    if (v > (uint16_t)threshold) lineFound = true;
    if (v > 50) {                       // Ignore noise
      weighted += (uint32_t)v * (i * 1000UL);
      total += v;
    }
  }
  int rightmost = (n - 1) * 1000;
  if (!lineFound) {
    // Line lost: go to whichever end it was last seen on
    return (lastPosition < rightmost / 2) ? 0 : rightmost;
  }
  return (int)(weighted / total);
}

int SpeedProfile::update(int error, unsigned long now, int baseSpeed, int maxSpeed,
                         int limit, unsigned long requiredTime, int step)
{
  int absError = error < 0 ? -error : error;
  if (absError < limit) {
    if (!onStraight) { onStraight = true; straightStart = now; }
  } else {
    onStraight = false;
  }

  int target = (onStraight && now - straightStart >= requiredTime) ? maxSpeed : baseSpeed;

  if (currentSpeed < baseSpeed) currentSpeed = baseSpeed;   // Jump straight to base speed
  if (currentSpeed < target) {                              // Accelerate smoothly on straights
    currentSpeed += step;
    if (currentSpeed > target) currentSpeed = target;
  } else {
    currentSpeed = target;                                  // Slow down instantly in corners
  }
  return currentSpeed;
}

bool LapCounter::marker(unsigned long now, unsigned long& lapTime)
{
  if (!started) {
    started = true;
    start = now;
    return false;
  }
  if (now - start < 1000) return false;    // Don't count the same marker twice (1 s lockout)
  lapTime = now - start;
  lastLap = lapTime;
  if (bestLap == 0 || lapTime < bestLap) bestLap = lapTime;
  completed++;
  start = now;
  return true;
}
