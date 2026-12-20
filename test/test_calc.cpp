// PC tests for the racer's calculations. Run with: ./run_tests.sh
#include <cstdio>
#include <cstring>
#include "Calc.h"
#include "Params.h"

int failures = 0;
#define CHECK(x, m) do { if(!(x)) { printf("FAIL: %s\n", m); failures++; } else printf("  ok: %s\n", m); } while(0)

int main()
{
  printf("Normalize\n");
  CHECK(normalize(100, 100, 900) == 0, "White (min) -> 0");
  CHECK(normalize(900, 100, 900) == 1000, "Black (max) -> 1000");
  CHECK(normalize(500, 100, 900) == 500, "Halfway -> 500");
  CHECK(normalize(50, 100, 900) == 0 && normalize(1000, 100, 900) == 1000, "Out of range is clamped");

  printf("Position\n");
  bool found;
  uint16_t middle[5] = {0, 0, 1000, 0, 0};
  CHECK(computePosition(middle, 5, 2000, 200, found) == 2000 && found, "Dead centre -> 2000");
  uint16_t between[5] = {0, 0, 500, 500, 0};
  CHECK(computePosition(between, 5, 2000, 200, found) == 2500, "Between sensors 2 and 3 -> 2500");
  uint16_t left[5] = {1000, 0, 0, 0, 0};
  CHECK(computePosition(left, 5, 2000, 200, found) == 0, "Far left -> 0");
  uint16_t none[5] = {10, 20, 0, 30, 0};
  CHECK(computePosition(none, 5, 3800, 200, found) == 4000 && !found, "Lost, last seen right -> 4000");
  CHECK(computePosition(none, 5, 300, 200, found) == 0 && !found, "Lost, last seen left -> 0");

  printf("Speed profile\n");
  SpeedProfile h;
  int v = h.update(800, 0, 150, 230, 250, 150, 4);
  CHECK(v == 150, "Base speed in a corner");
  for (unsigned long t = 2; t <= 140; t += 2) v = h.update(50, t, 150, 230, 250, 150, 4);
  CHECK(v == 150, "Just entered a straight: not faster yet");
  for (unsigned long t = 142; t <= 400; t += 2) v = h.update(50, t, 150, 230, 250, 150, 4);
  CHECK(v == 230, "Reached max speed after 150 ms on the straight");
  v = h.update(900, 402, 150, 230, 250, 150, 4);
  CHECK(v == 150, "Slowed down instantly when the corner started");

  printf("Lap counter\n");
  LapCounter t; unsigned long s = 0;
  CHECK(!t.marker(1000, s) && t.started, "First marker starts the lap");
  CHECK(!t.marker(1300, s), "A second marker within 1 s is ignored");
  CHECK(t.marker(13500, s) && s == 12500 && t.completed == 1, "Lap 1: 12.5 s");
  CHECK(t.marker(25500, s) && s == 12000 && t.bestLap == 12000, "Lap 2: 12.0 s, best lap updated");

  printf("Parameter commands\n");
  Params p; paramsDefault(p);
  CHECK(paramsCommand(p, "kp=0.12") && p.kp > 0.119f && p.kp < 0.121f, "kp=0.12");
  CHECK(paramsCommand(p, "vmax=300") && p.maxSpeed == 255, "vmax is clamped at 255");
  CHECK(paramsCommand(p, "v=200") && p.baseSpeed == 200, "v=200");
  paramsCommand(p, "vmax=100");
  CHECK(p.maxSpeed == 200, "vmax can't be lower than the base speed");
  CHECK(!paramsCommand(p, "xyz=3") && !paramsCommand(p, "kp"), "Unknown commands are rejected");
  CHECK(paramsCommand(p, "laps=3") && p.laps == 3, "laps=3");
  CHECK(p.checksum == paramsChecksum(p), "Checksum is up to date");

  printf(failures ? "\n%d TEST(S) FAILED\n" : "\nALL TESTS PASSED\n", failures);
  return failures != 0;
}
