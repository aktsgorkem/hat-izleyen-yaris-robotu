#include "Params.h"
#include "Config.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

void paramsDefault(Params& p)
{
  memset(&p, 0, sizeof(p));            // Zero the padding bytes too
  p.signature = 0x5A17;
  p.kp = DEFAULT_KP; p.ki = DEFAULT_KI; p.kd = DEFAULT_KD;
  p.baseSpeed = DEFAULT_BASE_SPEED; p.maxSpeed = DEFAULT_MAX_SPEED;
  p.laps = DEFAULT_LAP_COUNT;
  p.checksum = paramsChecksum(p);
}

uint8_t paramsChecksum(const Params& p)
{
  const uint8_t* b = (const uint8_t*)&p;
  uint8_t s = 0;
  for (unsigned i = 0; i < offsetof(Params, checksum); i++) s ^= b[i];   // everything before the checksum field
  return s;
}

static int16_t clampTo(long v, long a, long b) { return (int16_t)(v < a ? a : (v > b ? b : v)); }

bool paramsCommand(Params& p, const char* line)
{
  const char* eq = strchr(line, '=');
  if (!eq) return false;
  size_t n = eq - line;
  double v = atof(eq + 1);

  if      (n == 2 && strncmp(line, "kp", 2) == 0)   p.kp = (float)v;
  else if (n == 2 && strncmp(line, "ki", 2) == 0)   p.ki = (float)v;
  else if (n == 2 && strncmp(line, "kd", 2) == 0)   p.kd = (float)v;
  else if (n == 1 && line[0] == 'v')                 p.baseSpeed = clampTo((long)v, 0, 255);
  else if (n == 4 && strncmp(line, "vmax", 4) == 0) p.maxSpeed = clampTo((long)v, 0, 255);
  else if (n == 4 && strncmp(line, "laps", 4) == 0) p.laps = clampTo((long)v, 0, 99);
  else return false;

  if (p.maxSpeed < p.baseSpeed) p.maxSpeed = p.baseSpeed;
  p.checksum = paramsChecksum(p);
  return true;
}
