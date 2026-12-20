// TB6612FNG ile iki motor. Hız -255..+255.
#pragma once
#include <Arduino.h>

class Motorlar {
public:
  void baslat();
  void sur(int sol, int sag);
  void dur();
  void uyut(bool u);     // STBY pini: sürücüyü tamamen kapat
private:
  void tek(uint8_t pwm, uint8_t in1, uint8_t in2, int hiz);
};
