// 5'li analog çizgi sensör dizisi: kalibrasyon, okuma, konum
#pragma once
#include <Arduino.h>
#include "Ayarlar.h"

class Sensorler {
public:
  uint16_t enAz[SENSOR_SAYISI];
  uint16_t enCok[SENSOR_SAYISI];
  uint16_t deger[SENSOR_SAYISI];    // Normalize (0-1000), 1000 = tam siyah
  bool cizgiVar = false;
  int  konum = KONUM_MERKEZ;

  void baslat();
  void kalibrasyonuSifirla();
  void kalibrasyonOrnegi();          // Kalibrasyon sırasında tekrar tekrar çağrılır
  bool kalibrasyonGecerli() const;
  int  oku();                        // Konumu (0..4000) döndürür
  bool isaretVar();                  // Sağ işaret sensörü beyaz işaret görüyor mu
private:
  uint16_t hamOku(uint8_t i);
};
