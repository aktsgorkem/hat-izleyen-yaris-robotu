// Two motors on a TB6612FNG. Speed -255..+255.
#pragma once
#include <Arduino.h>

class Motors {
public:
  void begin();
  void drive(int left, int right);
  void brake();
  void standby(bool on);     // STBY pin: switch the driver off completely
private:
  void single(uint8_t pwm, uint8_t in1, uint8_t in2, int speed);
};
