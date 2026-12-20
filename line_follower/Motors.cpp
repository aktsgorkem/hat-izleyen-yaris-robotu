#include "Motors.h"
#include "Config.h"

void Motors::begin()
{
  uint8_t pins[] = { PIN_PWMA, PIN_AIN1, PIN_AIN2, PIN_PWMB, PIN_BIN1, PIN_BIN2, PIN_STBY };
  for (uint8_t p : pins) pinMode(p, OUTPUT);
  standby(false);
  brake();
}

void Motors::single(uint8_t pwm, uint8_t in1, uint8_t in2, int speed)
{
  speed = constrain(speed, -255, 255);
  digitalWrite(in1, speed >= 0 ? HIGH : LOW);
  digitalWrite(in2, speed >= 0 ? LOW : HIGH);
  analogWrite(pwm, abs(speed));
}

void Motors::drive(int left, int right)
{
  single(PIN_PWMA, PIN_AIN1, PIN_AIN2, left);
  single(PIN_PWMB, PIN_BIN1, PIN_BIN2, right);
}

void Motors::brake()
{
  // On the TB6612, IN1 = IN2 = HIGH -> short brake
  digitalWrite(PIN_AIN1, HIGH); digitalWrite(PIN_AIN2, HIGH);
  digitalWrite(PIN_BIN1, HIGH); digitalWrite(PIN_BIN2, HIGH);
  analogWrite(PIN_PWMA, 0); analogWrite(PIN_PWMB, 0);
}

void Motors::standby(bool on) { digitalWrite(PIN_STBY, on ? LOW : HIGH); }
