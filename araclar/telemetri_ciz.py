"""Yarış robotunun telemetri kaydını grafiğe döker.

1. Robotu USB ile bağla, Seri Monitör'ü 115200 baud aç, `tel` yaz.
2. Robotu elinle pist üzerinde gezdir (ya da USB kablosu uzunsa sür).
3. Seri Monitör'deki satırları kopyalayıp `kayit.txt` olarak kaydet.
4. python araclar/telemetri_ciz.py kayit.txt

Satır biçimi: konum,hata,hiz,duzeltme  (diğer satırlar atlanır)
"""
import sys


def oku(dosya):
    konum, hata, hiz, duz = [], [], [], []
    with open(dosya, encoding="utf-8", errors="ignore") as f:
        for satir in f:
            parca = satir.strip().split(",")
            if len(parca) != 4:
                continue
            try:
                k, h, v, d = (int(x) for x in parca)
            except ValueError:
                continue
            konum.append(k); hata.append(h); hiz.append(v); duz.append(d)
    return konum, hata, hiz, duz


def ozet(hata):
    if not hata:
        return "Veri yok"
    mutlak = [abs(h) for h in hata]
    ort = sum(mutlak) / len(mutlak)
    rms = (sum(h * h for h in hata) / len(hata)) ** 0.5
    # İşaret değiştirme sayısı: çok fazlaysa robot zikzak çiziyor (Kp yüksek / Kd düşük)
    gecis = sum(1 for a, b in zip(hata, hata[1:]) if (a > 0) != (b > 0))
    return (f"Ornek: {len(hata)}  Ort |hata|: {ort:.0f}  RMS: {rms:.0f}  En buyuk: {max(mutlak)}\n"
            f"Sifirdan gecis: {gecis} ({gecis / len(hata) * 100:.1f}%)  "
            f"-> %15 ustu zikzak demek: Kd'yi artir veya Kp'yi azalt")


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    konum, hata, hiz, duz = oku(sys.argv[1])
    print(ozet(hata))
    if not hata:
        return 1
    import matplotlib.pyplot as plt
    t = [i * 0.05 for i in range(len(hata))]       # 20 Hz
    fig, ax = plt.subplots(3, 1, sharex=True, figsize=(10, 7))
    ax[0].plot(t, hata); ax[0].axhline(0, color="k", lw=0.5); ax[0].set_ylabel("Hata")
    ax[1].plot(t, duz, color="tab:orange"); ax[1].set_ylabel("PID duzeltme")
    ax[2].plot(t, hiz, color="tab:green"); ax[2].set_ylabel("Taban hiz"); ax[2].set_xlabel("Zaman (s)")
    for a in ax:
        a.grid(True)
    fig.suptitle("Hat izleyen robot telemetrisi")
    plt.tight_layout()
    plt.show()
    return 0


if __name__ == "__main__":
    sys.exit(main())
