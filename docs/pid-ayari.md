# PID Ayar Rehberi

## Hata nedir?
`hata = konum − 2000`. Çizgi tam ortadaysa 0, en soldaysa −2000, en sağdaysa +2000.

```
düzeltme = Kp·hata + Ki·Σhata·dt + Kd·Δhata/dt
sol motor = hız + düzeltme
sağ motor = hız − düzeltme
```

Hata 2000'e kadar çıktığı için Kp küçük sayılardır: `Kp = 0.08` → hata 1000'de düzeltme 80.

## Adımlar

1. `v=120`, `vmax=120` (hız profili kapalı gibi), `ki=0`, `kd=0`, `kp=0.04` ile başla.
2. Kp'yi 0.02'şer artır. Robot virajları alıyor ama düzde sallanıyorsa Kp yeterli.
3. `kd=0.3` ile başlayıp 0.2'şer artır. Sallanma azalır. Robot titremeye, motorlar vızlamaya başladıysa geri al.
4. Kp'yi biraz daha artırmayı dene; Kd sayesinde artık sallanmadan daha keskin döner.
5. `v`'yi 10'ar artır. Her hızda 2–4. adımları kısaca tekrar et.
6. Düzlükler uzunsa `vmax`'ı `v`'den 50–80 fazla ver.
7. Beğendiğin ayarda `kaydet` yaz.

## Ölçerek ayarla

`tel` komutuyla veri topla ve:
```bash
python araclar/telemetri_ciz.py kayit.txt
```
Program ortalama hatayı ve **sıfırdan geçiş oranını** yazar:
- Geçiş oranı %15'in üstündeyse robot zikzak çiziyor → Kd artır veya Kp azalt.
- Ortalama |hata| 600'ün üstündeyse robot virajlarda geç kalıyor → Kp artır veya hızı düşür.

## Deneme tablosu

| # | v | vmax | Kp | Kd | Tur süresi | Not |
|---|---|---|---|---|---|---|
| 1 | 120 | 120 | 0.04 | 0 | – | Virajda çıktı |
| 2 | 120 | 120 | 0.08 | 0 | 14.2 | Salınım |
| 3 | 120 | 120 | 0.08 | 0.9 | 13.6 | Düzgün |
| 4 | 150 | 230 | 0.10 | 1.2 | 10.1 | |
