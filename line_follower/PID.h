// =============================================================================
//  PID.h – general-purpose PID controller
//  output = Kp·e + Ki·∫e dt + Kd·de/dt
// =============================================================================
#pragma once

class PID {
public:
  PID(float kp, float ki, float kd, float outputLimit);
  float update(float error, float dt);   // dt in seconds
  void  reset();
  void  setGains(float kp, float ki, float kd);

private:
  float _kp, _ki, _kd, _limit;
  float _integral;
  float _prevError;
  bool  _first;
};
