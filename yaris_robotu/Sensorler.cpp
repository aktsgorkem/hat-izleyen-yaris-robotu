#include "Sensorler.h"
#include "Hesap.h"

void Sensorler::baslat()
{
  pinMode(PIN_SENSOR_LED, OUTPUT);
  digitalWrite(PIN_SENSOR_LED, HIGH);
  kalibrasyonuSifirla();
}

void Sensorler::kalibrasyonuSifirla()
{
  for (uint8_t i = 0; i < SENSOR_SAYISI; i++) { enAz[i] = 1023; enCok[i] = 0; }
}

// Ortam ışığını çıkarmak için: LED açıkken ölç, kapalıyken ölç, farkı al.
// Güneş ışığı / salon lambası etkisi büyük ölçüde yok olur.
uint16_t Sensorler::hamOku(uint8_t i)
{
  digitalWrite(PIN_SENSOR_LED, HIGH);
  delayMicroseconds(100);
  int acik = analogRead(SENSOR_PINLERI[i]);
  digitalWrite(PIN_SENSOR_LED, LOW);
  delayMicroseconds(100);
  int kapali = analogRead(SENSOR_PINLERI[i]);
  digitalWrite(PIN_SENSOR_LED, HIGH);
  // Siyah zemin IR'yi az yansıtır -> TCRT5000 modüllerinde yüksek değer
  int fark = acik - kapali;
  return (uint16_t)(fark < 0 ? 0 : fark);
}

void Sensorler::kalibrasyonOrnegi()
{
  for (uint8_t i = 0; i < SENSOR_SAYISI; i++) {
    uint16_t h = hamOku(i);
    if (h < enAz[i])  enAz[i] = h;
    if (h > enCok[i]) enCok[i] = h;
  }
}

bool Sensorler::kalibrasyonGecerli() const
{
  // Her sensör hem siyahı hem beyazı görmüş olmalı (aralık yeterince geniş)
  for (uint8_t i = 0; i < SENSOR_SAYISI; i++)
    if (enCok[i] < enAz[i] || enCok[i] - enAz[i] < 100) return false;
  return true;
}

int Sensorler::oku()
{
  for (uint8_t i = 0; i < SENSOR_SAYISI; i++)
    deger[i] = normalize(hamOku(i), enAz[i], enCok[i]);
  konum = konumHesapla(deger, SENSOR_SAYISI, konum, CIZGI_ESIK, cizgiVar);
  return konum;
}

bool Sensorler::isaretVar()
{
  // Beyaz işaret çok yansıtır -> düşük değer
  return analogRead(PIN_ISARET_SAG) < 300;
}
