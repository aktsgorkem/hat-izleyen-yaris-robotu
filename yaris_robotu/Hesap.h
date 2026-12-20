// =============================================================================
//  Hesap.h – Donanımdan bağımsız hesaplar (bilgisayarda test edilir)
// =============================================================================
#pragma once
#include <stdint.h>

// Ham değeri kalibrasyon min-max aralığına göre 0..1000'e ölçekler
uint16_t normalize(uint16_t ham, uint16_t enAz, uint16_t enCok);

// Ağırlıklı ortalama ile çizgi konumu: 0..(n-1)*1000.
// Hiçbir sensör çizgiyi görmüyorsa son konuma göre en uç değer döner ve cizgiVar=false olur.
int konumHesapla(const uint16_t* deger, uint8_t n, int sonKonum, int esik, bool& cizgiVar);

// Düzlük algılayan hız profili. Her döngüde çağrılır, yeni hedef hızı döndürür.
struct HizProfili {
  unsigned long duzlukBaslangic = 0;
  bool duzlukte = false;
  int mevcutHiz = 0;
  int guncelle(int hata, unsigned long simdi, int tabanHiz, int maksHiz,
               int esik, unsigned long gerekenSure, int adim);
};

// Tur zamanlayıcı: işaret sensörünün her yükselen kenarında çağrılır.
// İlk işaret turu başlatır, sonrakiler tur süresi verir.
struct TurSayaci {
  unsigned long baslangic = 0;
  unsigned long sonTur = 0;
  unsigned long enIyiTur = 0;
  int tamamlanan = 0;
  bool basladi = false;
  // Tur bittiyse true döner ve sure parametresine tur süresini yazar
  bool isaret(unsigned long simdi, unsigned long& sure);
};
