# Hat İzleyen Yarış Robotu – Arduino

Okul ve **Teknofest** tarzı çizgi izleme yarışmaları için hızlı bir hat izleyen robot yazılımı.
Basit "sola dön / sağa dön" mantığı yerine yarışmacı robotlarda kullanılan teknikler var:

| Özellik | Açıklama |
|---|---|
| **5 analog sensör + ağırlıklı ortalama** | Çizginin konumunu 0–4000 arasında hassas ölçer (sadece "solda/sağda" değil, "ne kadar solda") |
| **Ortam ışığı iptali** | Sensör LED'i açıkken ve kapalıyken ölçüp farkını alır; salon ışığı sonucu bozmaz |
| **Otomatik kalibrasyon** | Butona 1 sn basınca robot yerinde döner, her sensörün siyah/beyaz değerini öğrenir, EEPROM'a yazar |
| **PID kontrol** | Integral sargı korumalı, gerçek `dt` ile hesaplanan PID |
| **Hız profili** | 150 ms düz gidince yavaş yavaş en yüksek hıza çıkar, virajı görünce anında yavaşlar |
| **Kayıp çizgi kurtarma** | Çizgi kaybolursa en son görüldüğü tarafa en sert dönüşle arar |
| **Tur zamanlayıcı** | Sağdaki işaret sensörü başlangıç/bitiş işaretini görür, tur süresini ve en iyi turu yazar, N turda durur |
| **Seri porttan ayar** | `kp=0.1`, `kd=1.2`, `v=160` gibi komutlarla kod yüklemeden ayar, `kaydet` ile EEPROM'a yazma |
| **Telemetri** | `tel` komutu ile konum, hata, hız verisi; Arduino Seri Çizici'de canlı grafik veya Python ile analiz |

## Malzemeler

| Parça | Not |
|---|---|
| Arduino Nano | Hafif ve küçük; Uno da olur (A6/A7 yerine başka analog pin seç) |
| QTR-5A veya 5 × TCRT5000 | Analog çıkışlı 5'li dizi |
| TB6612FNG motor sürücü | L298N'den çok daha verimli, yarış için tercih edilir |
| N20 mikro redüktörlü motor × 2 | 6 V, 600–1000 rpm |
| 2S LiPo (7.4 V) | Hafif ve yüksek akım |
| İşaret sensörü (TCRT5000) | Sağ tarafta, başlangıç/bitiş işareti için |
| Buton, buzzer, LED | |

Bağlantılar: [`docs/baglanti.md`](docs/baglanti.md)

## Dosyalar

```
yaris_robotu/
├── yaris_robotu.ino   → durum makinesi (BEKLE, KALİBRASYON, GERİ SAYIM, YARIŞ, BİTTİ), seri komutlar
├── Ayarlar.h          → pinler ve varsayılan değerler
├── Hesap.h / .cpp     → normalize, konum hesabı, hız profili, tur sayacı (donanımsız, test edilir)
├── Sensorler.h / .cpp → sensör okuma, ortam ışığı iptali, kalibrasyon
├── Motorlar.h / .cpp  → TB6612FNG sürücü
├── PID.h / .cpp       → PID sınıfı
└── Parametreler.h/.cpp→ EEPROM'da saklanan ayarlar ve "kp=..." komut çözücü
test/                  → 23 birim testi + bütün sketch'in bilgisayarda derlenmesi
araclar/telemetri_ciz.py → telemetri kaydını grafiğe döker, zikzak oranını hesaplar
docs/                  → bağlantı, PID ayar rehberi, yarış günü kontrol listesi
```

## Kullanım

1. `yaris_robotu/yaris_robotu.ino`'yu Arduino IDE'de aç, **Arduino Nano** seç, yükle.
2. Robotu çizginin üstüne koy, **butona 1 sn basılı tut**: robot 3 sn yerinde dönerek kalibre olur
   (1 kısa bip = başarılı, uzun bip = başarısız; sensör yüksekliğini kontrol et).
3. Butona **kısa bas**: 3 saniye geri sayım, sonra yarış başlar. Tekrar kısa basınca durur.

### Seri komutlar (115200 baud)

| Komut | Anlamı |
|---|---|
| `kp=0.08` `ki=0` `kd=0.9` | PID katsayıları |
| `v=150` | Virajdaki (taban) hız |
| `vmax=230` | Düzlükteki en yüksek hız |
| `tur=2` | Kaç tur sonra dursun (0 = durmasın) |
| `goster` | Parametreleri yaz |
| `kaydet` | EEPROM'a kaydet (elektrik gidince kaybolmaz) |
| `varsayilan` | Varsayılan değerlere dön |
| `kal` | Kalibrasyonu başlat |
| `sensor` | Sensör değerlerini ve konumu yaz (hata ayıklama) |
| `basla` / `dur` | Yarışı başlat / durdur |
| `tel` | Telemetriyi aç/kapa |

## Testler

```bash
cd test && ./testleri_calistir.sh
```

## PID nasıl ayarlanır?

Kısaca: önce sadece Kp ile virajları aldır, sonra Kd ile salınımı söndür, en son hızı artır.
Adım adım rehber ve ölçümle ayar: [`docs/pid-ayari.md`](docs/pid-ayari.md)
