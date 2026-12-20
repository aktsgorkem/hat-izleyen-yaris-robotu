// Yarış robotu hesaplarının bilgisayar testi. Çalıştırmak için: ./testleri_calistir.sh
#include <cstdio>
#include <cstring>
#include "Hesap.h"
#include "Parametreler.h"

int hata = 0;
#define KONTROL(x, m) do { if(!(x)) { printf("HATA: %s\n", m); hata++; } else printf("  ok: %s\n", m); } while(0)

int main()
{
  printf("Normalize\n");
  KONTROL(normalize(100, 100, 900) == 0, "Beyaz (min) -> 0");
  KONTROL(normalize(900, 100, 900) == 1000, "Siyah (max) -> 1000");
  KONTROL(normalize(500, 100, 900) == 500, "Yarı -> 500");
  KONTROL(normalize(50, 100, 900) == 0 && normalize(1000, 100, 900) == 1000, "Aralık dışı sınırlanır");

  printf("Konum\n");
  bool var;
  uint16_t orta[5] = {0, 0, 1000, 0, 0};
  KONTROL(konumHesapla(orta, 5, 2000, 200, var) == 2000 && var, "Tam ortada -> 2000");
  uint16_t arada[5] = {0, 0, 500, 500, 0};
  KONTROL(konumHesapla(arada, 5, 2000, 200, var) == 2500, "2. ve 3. sensör arası -> 2500");
  uint16_t sol[5] = {1000, 0, 0, 0, 0};
  KONTROL(konumHesapla(sol, 5, 2000, 200, var) == 0, "En solda -> 0");
  uint16_t yok[5] = {10, 20, 0, 30, 0};
  KONTROL(konumHesapla(yok, 5, 3800, 200, var) == 4000 && !var, "Kayıp, son sağda -> 4000");
  KONTROL(konumHesapla(yok, 5, 300, 200, var) == 0 && !var, "Kayıp, son solda -> 0");

  printf("Hız profili\n");
  HizProfili h;
  int v = h.guncelle(800, 0, 150, 230, 250, 150, 4);
  KONTROL(v == 150, "Virajda taban hız");
  for (unsigned long t = 2; t <= 140; t += 2) v = h.guncelle(50, t, 150, 230, 250, 150, 4);
  KONTROL(v == 150, "Düzlüğe yeni girdi: henüz hızlanmadı");
  for (unsigned long t = 142; t <= 400; t += 2) v = h.guncelle(50, t, 150, 230, 250, 150, 4);
  KONTROL(v == 230, "150 ms düzlükten sonra maksimum hıza çıktı");
  v = h.guncelle(900, 402, 150, 230, 250, 150, 4);
  KONTROL(v == 150, "Viraj başlayınca anında yavaşladı");

  printf("Tur sayacı\n");
  TurSayaci t; unsigned long s = 0;
  KONTROL(!t.isaret(1000, s) && t.basladi, "İlk işaret turu başlatır");
  KONTROL(!t.isaret(1300, s), "1 sn içinde ikinci işaret sayılmaz");
  KONTROL(t.isaret(13500, s) && s == 12500 && t.tamamlanan == 1, "1. tur 12.5 s");
  KONTROL(t.isaret(25500, s) && s == 12000 && t.enIyiTur == 12000, "2. tur 12.0 s, en iyi tur güncellendi");

  printf("Parametre komutları\n");
  Parametreler p; parametreVarsayilan(p);
  KONTROL(parametreKomutu(p, "kp=0.12") && p.kp > 0.119f && p.kp < 0.121f, "kp=0.12");
  KONTROL(parametreKomutu(p, "vmax=300") && p.maksHiz == 255, "vmax 255'te sınırlanır");
  KONTROL(parametreKomutu(p, "v=200") && p.tabanHiz == 200, "v=200");
  parametreKomutu(p, "vmax=100");
  KONTROL(p.maksHiz == 200, "vmax tabandan küçük olamaz");
  KONTROL(!parametreKomutu(p, "xyz=3") && !parametreKomutu(p, "kp"), "Bilinmeyen komut reddedilir");
  KONTROL(p.checksum == parametreChecksum(p), "Checksum güncel");

  printf(hata ? "\n%d TEST BASARISIZ\n" : "\nTUM TESTLER GECTI\n", hata);
  return hata != 0;
}
