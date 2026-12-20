#include "Motorlar.h"
#include "Ayarlar.h"

void Motorlar::baslat()
{
  uint8_t pinler[] = { PIN_PWMA, PIN_AIN1, PIN_AIN2, PIN_PWMB, PIN_BIN1, PIN_BIN2, PIN_STBY };
  for (uint8_t p : pinler) pinMode(p, OUTPUT);
  uyut(false);
  dur();
}

void Motorlar::tek(uint8_t pwm, uint8_t in1, uint8_t in2, int hiz)
{
  hiz = constrain(hiz, -255, 255);
  digitalWrite(in1, hiz >= 0 ? HIGH : LOW);
  digitalWrite(in2, hiz >= 0 ? LOW : HIGH);
  analogWrite(pwm, abs(hiz));
}

void Motorlar::sur(int sol, int sag)
{
  tek(PIN_PWMA, PIN_AIN1, PIN_AIN2, sol);
  tek(PIN_PWMB, PIN_BIN1, PIN_BIN2, sag);
}

void Motorlar::dur()
{
  // TB6612'de IN1 = IN2 = HIGH -> kısa devre fren
  digitalWrite(PIN_AIN1, HIGH); digitalWrite(PIN_AIN2, HIGH);
  digitalWrite(PIN_BIN1, HIGH); digitalWrite(PIN_BIN2, HIGH);
  analogWrite(PIN_PWMA, 0); analogWrite(PIN_PWMB, 0);
}

void Motorlar::uyut(bool u) { digitalWrite(PIN_STBY, u ? LOW : HIGH); }
