# Bağlantılar (Arduino Nano)

| Bileşen | Pin | Nano |
|---|---|---|
| Sensör 1 (en sol) … 5 (en sağ) | OUT | A0, A1, A2, A3, A6 |
| Sensör IR LED kontrol (QTR'de LEDON / CTRL) | | D12 |
| İşaret sensörü (sağ) | OUT | A7 |
| TB6612 PWMA / AIN1 / AIN2 (sol motor) | | D5 / D7 / D8 |
| TB6612 PWMB / BIN1 / BIN2 (sağ motor) | | D6 / D9 / D4 |
| TB6612 STBY | | D10 |
| TB6612 VM | | Pil + (7.4 V) |
| TB6612 VCC | | 5 V |
| Buton | | D2 ↔ GND |
| Buzzer | | D3 |
| Durum LED'i | | D13 (kart üstündeki) |

> A6 ve A7 Nano'da **sadece analog** girişlerdir (`digitalRead` çalışmaz), bu projede `analogRead` ile okunuyor.
> Uno kullanırsan A6/A7 yok: sensör 5'i A4'e, işaret sensörünü A5'e bağla ve `Ayarlar.h`'yi değiştir.

## Mekanik ipuçları

- Sensör dizisi zeminden **3–5 mm** yüksekte olmalı. Çok yüksekse siyah-beyaz farkı küçülür, kalibrasyon başarısız olur.
- Sensörler tekerlek ekseninin **önünde** olmalı (5–8 cm). Önde oldukça robot virajı erken görür ama salınım artar.
- Ağırlık merkezi tekerleklere yakın ve alçak olsun. Pil en alta.
- Sarhoş tekerlek (caster) yerine kayıcı (ball caster) kullan, sürtünmesi düşük olsun.
