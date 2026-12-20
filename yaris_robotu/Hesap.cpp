#include "Hesap.h"

uint16_t normalize(uint16_t ham, uint16_t enAz, uint16_t enCok)
{
  if (enCok <= enAz) return 0;
  if (ham <= enAz) return 0;
  if (ham >= enCok) return 1000;
  return (uint16_t)(((uint32_t)(ham - enAz) * 1000UL) / (enCok - enAz));
}

int konumHesapla(const uint16_t* deger, uint8_t n, int sonKonum, int esik, bool& cizgiVar)
{
  uint32_t toplamAgirlik = 0;
  uint32_t toplam = 0;
  cizgiVar = false;
  for (uint8_t i = 0; i < n; i++) {
    uint16_t d = deger[i];
    if (d > (uint16_t)esik) cizgiVar = true;
    if (d > 50) {                       // Gürültüyü hesaba katma
      toplamAgirlik += (uint32_t)d * (i * 1000UL);
      toplam += d;
    }
  }
  int enSag = (n - 1) * 1000;
  if (!cizgiVar) {
    // Çizgi kayboldu: en son hangi taraftaysa o uca git
    return (sonKonum < enSag / 2) ? 0 : enSag;
  }
  return (int)(toplamAgirlik / toplam);
}

int HizProfili::guncelle(int hata, unsigned long simdi, int tabanHiz, int maksHiz,
                         int esik, unsigned long gerekenSure, int adim)
{
  int mutlak = hata < 0 ? -hata : hata;
  if (mutlak < esik) {
    if (!duzlukte) { duzlukte = true; duzlukBaslangic = simdi; }
  } else {
    duzlukte = false;
  }

  int hedef = (duzlukte && simdi - duzlukBaslangic >= gerekenSure) ? maksHiz : tabanHiz;

  if (mevcutHiz < tabanHiz) mevcutHiz = tabanHiz;   // Taban hıza hemen çık
  if (mevcutHiz < hedef) {                       // Düzlükte yumuşak hızlan
    mevcutHiz += adim;
    if (mevcutHiz > hedef) mevcutHiz = hedef;
  } else {
    mevcutHiz = hedef;                           // Virajda anında yavaşla
  }
  return mevcutHiz;
}

bool TurSayaci::isaret(unsigned long simdi, unsigned long& sure)
{
  if (!basladi) {
    basladi = true;
    baslangic = simdi;
    return false;
  }
  if (simdi - baslangic < 1000) return false;    // Aynı işareti iki kez sayma (1 sn kilit)
  sure = simdi - baslangic;
  sonTur = sure;
  if (enIyiTur == 0 || sure < enIyiTur) enIyiTur = sure;
  tamamlanan++;
  baslangic = simdi;
  return true;
}
