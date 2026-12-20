// Tunable parameters: changed over serial, kept in EEPROM.
#pragma once
#include <stdint.h>

struct Params {
  uint16_t signature;     // 0x5A17 means a valid record
  float kp, ki, kd;
  int16_t baseSpeed, maxSpeed;
  int16_t laps;
  uint8_t checksum;
};

void paramsDefault(Params& p);
uint8_t paramsChecksum(const Params& p);
// Handles a line like "kp=0.08". Returns true if it was recognised.
bool paramsCommand(Params& p, const char* line);
