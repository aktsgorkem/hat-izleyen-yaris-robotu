// =============================================================================
//  PID.h – Genel amaçlı PID denetleyici
//  çıkış = Kp·e + Ki·∫e dt + Kd·de/dt
// =============================================================================
#pragma once

class PID {
public:
  PID(float kp, float ki, float kd, float cikisLimiti);
  float hesapla(float hata, float dt);   // dt: saniye
  void  sifirla();
  void  katsayilar(float kp, float ki, float kd);

private:
  float _kp, _ki, _kd, _limit;
  float _integral;
  float _oncekiHata;
  bool  _ilk;
};
