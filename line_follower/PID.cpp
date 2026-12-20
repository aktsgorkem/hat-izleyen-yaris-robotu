#include "PID.h"

PID::PID(float kp, float ki, float kd, float outputLimit)
  : _kp(kp), _ki(ki), _kd(kd), _limit(outputLimit),
    _integral(0), _prevError(0), _first(true) {}

void PID::setGains(float kp, float ki, float kd) { _kp = kp; _ki = ki; _kd = kd; }

void PID::reset() { _integral = 0; _prevError = 0; _first = true; }

float PID::update(float error, float dt)
{
  if (dt <= 0) dt = 0.001f;

  _integral += error * dt;
  // Anti-windup: the integral term can never exceed the output limit
  if (_ki > 0) {
    float iMax = _limit / _ki;
    if (_integral >  iMax) _integral =  iMax;
    if (_integral < -iMax) _integral = -iMax;
  }

  float derivative = _first ? 0 : (error - _prevError) / dt;
  _first = false;
  _prevError = error;

  float out = _kp * error + _ki * _integral + _kd * derivative;
  if (out >  _limit) out =  _limit;
  if (out < -_limit) out = -_limit;
  return out;
}
