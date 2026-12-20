# Çizgi İzleyen Yarış Robotu

*[English](README.md)*

Okul ve Teknofest tarzı çizgi izleme yarışları için hızlı bir robotun yazılımı. Gördüğüm çoğu çizgi izleyen
"sol sensör siyahı görürse sola dön" mantığıyla çalışıyordu. Hızlı robotların farklı ne yaptığını merak ettim;
bu robot çizginin tam olarak nerede olduğunu ölçüyor, bunu bir PID döngüsüne veriyor ve düzlüklerde hızlanıyor.

## Ne yapıyor?

- **Çizgiden ne kadar saptığını biliyor.** Beş analog sensör ve ağırlıklı ortalama, sadece "sol" ya da "sağ"
  değil, 0 ile 4000 arasında bir konum veriyor.
- **Salon ışığından etkilenmiyor.** Her sensör bir kez IR LED'i açıkken, bir kez kapalıyken okunuyor ve sadece
  aradaki fark kullanılıyor. Böylece güneş ışığı ya da parlak bir salon onu şaşırtmıyor.
- **Kendini kalibre ediyor.** Butona bir saniye basılı tutunca robot yerinde sağa sola dönüyor, her sensörün
  siyah ve beyaz değerini öğrenip EEPROM'a kaydediyor.
- **Gidebildiği yerde hızlanıyor.** Düzlükte 150 ms geçince yavaş yavaş en yüksek hıza çıkıyor, hata büyüdüğü
  anda viraj hızına geri dönüyor.
- **Çizgiyi tekrar buluyor.** Çizgi kaybolursa en son gördüğü tarafa sert dönerek arıyor.
- **Tur süresini tutuyor.** Sağdaki işaret sensörü başlangıç/bitiş işaretini görüyor, her turu ve en iyi turu
  yazıyor, belirlenen tur sayısında duruyor.
- **Kod yüklemeden ayarlanabiliyor.** Seri porttan `kp=0.1` ya da `v=160` gibi komutlar, kalıcı olması için `save`.

## Malzemeler

Arduino Nano, QTR-5A (ya da beş TCRT5000), TB6612FNG motor sürücü (L298N'den çok daha verimli), iki N20
mikro redüktörlü motor, 2S LiPo, tur işareti için bir TCRT5000 daha, buton, buzzer ve LED. Bağlantılar ve
birkaç mekanik ipucu [docs/wiring.md](docs/wiring.md) dosyasında.

## Çalıştırma

1. `line_follower/line_follower.ino` dosyasını Arduino IDE'de aç, **Arduino Nano** seç ve yükle.
2. Robotu çizginin üstüne koy ve **butona 1 saniye basılı tut**. Kalibrasyon için 3 saniye yerinde dönüyor.
   Kısa bir bip başarılı demek; uzun bip, bir sensörün iki rengi de göremediği anlamına geliyor. Bunun sebebi
   genelde sensör dizisinin fazla yüksek takılması.
3. Butona **kısa bas**: 3 saniyelik geri sayımdan sonra yarış başlıyor. Tekrar kısa basınca duruyor.

Seri komutlar (115200 baud):

| Komut | Anlamı |
|---|---|
| `kp=0.08` `ki=0` `kd=0.9` | PID katsayıları |
| `v=150` / `vmax=230` | Viraj hızı / düzlükteki en yüksek hız |
| `laps=2` | Kaç tur sonra dursun (0 = durmasın) |
| `show` `save` `defaults` | Parametreleri yaz, EEPROM'a kaydet, varsayılana dön |
| `cal` `start` `stop` | Kalibrasyon, başlat, durdur |
| `sensors` | Sensör değerlerini ve konumu yaz |
| `tel` | Telemetriyi aç/kapa (konum, hata, hız, düzeltme) |

## Zorlandığım kısımlar

- **Virajı düzlükten ayırmak.** Hata küçülür küçülmez hızlanmak, S virajlarında hızın sürekli zıplamasına yol
  açar. Hızlanmadan önce 150 ms boyunca hatanın küçük kalmasını beklemek ve her döngüde biraz hızlanmak
  bunu sakinleştiriyor.
- **Ayarları güvenli kaydetmek.** Parametreler EEPROM'a bir imza ve checksum ile yazılıyor. Struct'larda dolgu
  (padding) baytları olduğu için doldurmadan önce bütün struct'ı sıfırlıyorum; yoksa checksum bir açılıştan
  diğerine değişebilirdi.
- **PID ayarı.** Her zaman piste bağlı. Benim yöntemim [docs/pid-tuning.md](docs/pid-tuning.md) dosyasında:
  virajları alana kadar Kp, sallanma bitene kadar Kd, sonra hız. `tools/plot_telemetry.py` telemetri kaydını
  grafiğe döküyor ve robotun zikzak çizip çizmediğini söylüyor.

Bir de [yarış günü kontrol listesi](docs/race-day.md) var.

## Testler

Konum hesabı, hız profili, tur sayacı ve parametre komutları için bilgisayarda çalışan 24 test var; ayrıca
bütün sketch sahte bir Arduino kütüphanesiyle derlenip çalıştırılıyor:

```bash
cd test && ./run_tests.sh
```

Şimdiye kadar bu şekilde test edildi, kurulmuş bir robotta henüz denenmedi.

## Sırada ne var?

Virajın içinde değil öncesinde fren yapmak için pistteki viraj işaretlerini okumak ve ilk turun bir "haritasını"
kaydedip ikinci turda daha hızlı gitmek.

---
*Bu bir öğrenme projesi. Claude adlı yapay zekâ asistanıyla birlikte yazdım ve her parçanın nasıl çalıştığını
öğrenmek için kullanıyorum.*
