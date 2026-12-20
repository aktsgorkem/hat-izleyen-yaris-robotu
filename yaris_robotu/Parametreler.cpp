#include "Parametreler.h"
#include "Ayarlar.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

void parametreVarsayilan(Parametreler& p)
{
  memset(&p, 0, sizeof(p));            // Dolgu (padding) baytları da sıfır olsun
  p.imza = 0x5A17;
  p.kp = VARSAYILAN_KP; p.ki = VARSAYILAN_KI; p.kd = VARSAYILAN_KD;
  p.tabanHiz = VARSAYILAN_TABAN_HIZ; p.maksHiz = VARSAYILAN_MAKS_HIZ;
  p.turSayisi = VARSAYILAN_TUR_SAYISI;
  p.checksum = parametreChecksum(p);
}

uint8_t parametreChecksum(const Parametreler& p)
{
  const uint8_t* b = (const uint8_t*)&p;
  uint8_t s = 0;
  for (unsigned i = 0; i < offsetof(Parametreler, checksum); i++) s ^= b[i];   // checksum alanından öncesi
  return s;
}

static int16_t sinirli(long v, long a, long b) { return (int16_t)(v < a ? a : (v > b ? b : v)); }

bool parametreKomutu(Parametreler& p, const char* satir)
{
  const char* esit = strchr(satir, '=');
  if (!esit) return false;
  size_t n = esit - satir;
  double v = atof(esit + 1);

  if      (n == 2 && strncmp(satir, "kp", 2) == 0) p.kp = (float)v;
  else if (n == 2 && strncmp(satir, "ki", 2) == 0) p.ki = (float)v;
  else if (n == 2 && strncmp(satir, "kd", 2) == 0) p.kd = (float)v;
  else if (n == 1 && satir[0] == 'v')               p.tabanHiz = sinirli((long)v, 0, 255);
  else if (n == 4 && strncmp(satir, "vmax", 4) == 0) p.maksHiz = sinirli((long)v, 0, 255);
  else if (n == 3 && strncmp(satir, "tur", 3) == 0)  p.turSayisi = sinirli((long)v, 0, 99);
  else return false;

  if (p.maksHiz < p.tabanHiz) p.maksHiz = p.tabanHiz;
  p.checksum = parametreChecksum(p);
  return true;
}
