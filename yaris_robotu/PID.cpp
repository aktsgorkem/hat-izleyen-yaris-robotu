#include "PID.h"

PID::PID(float kp, float ki, float kd, float cikisLimiti)
  : _kp(kp), _ki(ki), _kd(kd), _limit(cikisLimiti),
    _integral(0), _oncekiHata(0), _ilk(true) {}

void PID::katsayilar(float kp, float ki, float kd) { _kp = kp; _ki = ki; _kd = kd; }

void PID::sifirla() { _integral = 0; _oncekiHata = 0; _ilk = true; }

float PID::hesapla(float hata, float dt)
{
  if (dt <= 0) dt = 0.001f;

  _integral += hata * dt;
  // Integral sargısı (windup) önleme: integral terimi çıkış limitini aşamaz
  if (_ki > 0) {
    float iMax = _limit / _ki;
    if (_integral >  iMax) _integral =  iMax;
    if (_integral < -iMax) _integral = -iMax;
  }

  float turev = _ilk ? 0 : (hata - _oncekiHata) / dt;
  _ilk = false;
  _oncekiHata = hata;

  float cikis = _kp * hata + _ki * _integral + _kd * turev;
  if (cikis >  _limit) cikis =  _limit;
  if (cikis < -_limit) cikis = -_limit;
  return cikis;
}
