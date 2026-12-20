// Ayarlanabilir parametreler: seri porttan değiştirilir, EEPROM'da saklanır.
#pragma once
#include <stdint.h>

struct Parametreler {
  uint16_t imza;          // 0x5A17 ise geçerli kayıt
  float kp, ki, kd;
  int16_t tabanHiz, maksHiz;
  int16_t turSayisi;
  uint8_t checksum;
};

void parametreVarsayilan(Parametreler& p);
uint8_t parametreChecksum(const Parametreler& p);
// "kp=0.08" gibi bir satırı işler. Tanınırsa true döner.
bool parametreKomutu(Parametreler& p, const char* satir);
