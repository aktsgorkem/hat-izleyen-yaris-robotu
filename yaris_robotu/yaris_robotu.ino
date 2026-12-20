// =============================================================================
//  HAT İZLEYEN YARIŞ ROBOTU – Arduino Nano
//  5 analog sensör + PID + düzlükte hızlanan hız profili + tur zamanlayıcı
//
//  Kullanım:
//    Butona 1 sn basılı tut  -> otomatik kalibrasyon (robot yerinde sağa-sola döner)
//    Butona kısa bas          -> yarışı başlat / durdur (3 sn geri sayım)
//    Seri port (115200 baud)  -> parametre ayarı ve telemetri, "yardim" yaz
// =============================================================================
#include <EEPROM.h>
#include "Ayarlar.h"
#include "Hesap.h"
#include "Motorlar.h"
#include "Sensorler.h"
#include "PID.h"
#include "Parametreler.h"

const int EEPROM_PARAMETRE = 0;
const int EEPROM_KALIBRASYON = 64;
const uint16_t KALIBRASYON_IMZA = 0xCA1B;

enum Durum { BEKLE, KALIBRASYON, GERI_SAYIM, YARIS, BITTI };
const char* DURUM_ADI[] = { "BEKLE", "KALIBRASYON", "GERI SAYIM", "YARIS", "BITTI" };
Durum durum = BEKLE;

Motorlar motor;
Sensorler sensor;
Parametreler par;
PID pid(VARSAYILAN_KP, VARSAYILAN_KI, VARSAYILAN_KD, 400);
HizProfili hizProfili;
TurSayaci tur;

unsigned long durumZamani = 0;
unsigned long sonDongu = 0;
unsigned long sonTelemetri = 0;
bool telemetri = false;
bool isaretOnceki = false;
int  sonHiz = 0;

// Buton
bool butonOnceki = HIGH;
unsigned long butonBasma = 0;
bool uzunIslendi = false;

// Seri satır tamponu
char satir[24];
uint8_t satirUzunluk = 0;

// -----------------------------------------------------------------------------
void bip(int ms) { tone(PIN_BUZZER, 2500, ms); }

void durumDegistir(Durum d)
{
  durum = d;
  durumZamani = millis();
  Serial.print(F("Durum: ")); Serial.println(DURUM_ADI[d]);
}

// ---------------- EEPROM ----------------
void parametreleriYukle()
{
  EEPROM.get(EEPROM_PARAMETRE, par);
  if (par.imza != 0x5A17 || par.checksum != parametreChecksum(par)) {
    parametreVarsayilan(par);
    Serial.println(F("EEPROM bos/bozuk: varsayilan parametreler"));
  }
  pid.katsayilar(par.kp, par.ki, par.kd);
}

void parametreleriKaydet() { par.checksum = parametreChecksum(par); EEPROM.put(EEPROM_PARAMETRE, par); }

void kalibrasyonuKaydet()
{
  EEPROM.put(EEPROM_KALIBRASYON, KALIBRASYON_IMZA);
  EEPROM.put(EEPROM_KALIBRASYON + 2, sensor.enAz);
  EEPROM.put(EEPROM_KALIBRASYON + 2 + sizeof(sensor.enAz), sensor.enCok);
}

bool kalibrasyonuYukle()
{
  uint16_t imza = 0;
  EEPROM.get(EEPROM_KALIBRASYON, imza);
  if (imza != KALIBRASYON_IMZA) return false;
  EEPROM.get(EEPROM_KALIBRASYON + 2, sensor.enAz);
  EEPROM.get(EEPROM_KALIBRASYON + 2 + sizeof(sensor.enAz), sensor.enCok);
  return sensor.kalibrasyonGecerli();
}

void parametreleriGoster()
{
  Serial.print(F("kp=")); Serial.print(par.kp, 4);
  Serial.print(F(" ki=")); Serial.print(par.ki, 4);
  Serial.print(F(" kd=")); Serial.print(par.kd, 4);
  Serial.print(F(" v=")); Serial.print(par.tabanHiz);
  Serial.print(F(" vmax=")); Serial.print(par.maksHiz);
  Serial.print(F(" tur=")); Serial.println(par.turSayisi);
}

// ---------------- Kalibrasyon: robot yerinde sağa-sola döner ----------------
void kalibrasyonAdimi()
{
  unsigned long gecen = millis() - durumZamani;
  sensor.kalibrasyonOrnegi();
  // 0-0.5 s sağa, 0.5-1.5 s sola, 1.5-2.5 s sağa, 2.5-3 s sola (merkeze dönüş)
  int yon = (gecen < 500) ? 1 : (gecen < 1500) ? -1 : (gecen < 2500) ? 1 : -1;
  motor.sur(90 * yon, -90 * yon);
  if (gecen >= 3000) {
    motor.dur();
    if (sensor.kalibrasyonGecerli()) {
      kalibrasyonuKaydet();
      Serial.println(F("Kalibrasyon tamam ve kaydedildi"));
      bip(100);
    } else {
      Serial.println(F("Kalibrasyon BASARISIZ: sensorler hem siyah hem beyaz gormeli"));
      bip(800);
    }
    durumDegistir(BEKLE);
  }
}

// ---------------- Yarış döngüsü ----------------
void yarisAdimi()
{
  unsigned long simdi = millis();
  if (simdi - sonDongu < DONGU_MS) return;
  float dt = (simdi - sonDongu) / 1000.0f;
  sonDongu = simdi;

  int konum = sensor.oku();
  int hata = konum - KONUM_MERKEZ;            // -2000 (sol) ... +2000 (sağ)

  int hiz = hizProfili.guncelle(hata, simdi, par.tabanHiz, par.maksHiz,
                                DUZLUK_HATA_ESIK, DUZLUK_SURE_MS, HIZLANMA_ADIM);
  if (!sensor.cizgiVar) hiz = par.tabanHiz / 2;   // Çizgi kayıp: yavaşla, en sert dönüşle ara
  sonHiz = hiz;

  float duzeltme = pid.hesapla((float)hata, dt);
  // Hata pozitif (çizgi sağda) -> sağa dön: sol hızlanır, sağ yavaşlar
  motor.sur(hiz + (int)duzeltme, hiz - (int)duzeltme);

  // Tur sayımı (işaret sensörünün yükselen kenarı)
  bool isaret = sensor.isaretVar();
  if (isaret && !isaretOnceki) {
    unsigned long sure;
    if (tur.isaret(simdi, sure)) {
      Serial.print(F("TUR ")); Serial.print(tur.tamamlanan);
      Serial.print(F(": ")); Serial.print(sure / 1000.0f, 3);
      Serial.print(F(" s  (en iyi ")); Serial.print(tur.enIyiTur / 1000.0f, 3); Serial.println(F(" s)"));
      bip(60);
      if (par.turSayisi > 0 && tur.tamamlanan >= par.turSayisi) {
        motor.dur();
        durumDegistir(BITTI);
      }
    } else if (tur.basladi && tur.tamamlanan == 0) {
      Serial.println(F("Tur zamani basladi"));
    }
  }
  isaretOnceki = isaret;

  if (telemetri && simdi - sonTelemetri >= 50) {        // 20 Hz
    sonTelemetri = simdi;
    Serial.print(konum); Serial.print(',');
    Serial.print(hata); Serial.print(',');
    Serial.print(hiz); Serial.print(',');
    Serial.println((int)duzeltme);                      // Arduino Seri Çizici ile grafik
  }
}

void yarisiBaslat()
{
  pid.katsayilar(par.kp, par.ki, par.kd);
  pid.sifirla();
  hizProfili = HizProfili();
  tur = TurSayaci();
  isaretOnceki = sensor.isaretVar();
  durumDegistir(GERI_SAYIM);
}

// ---------------- Buton ----------------
void butonuOku()
{
  bool b = digitalRead(PIN_BUTON);
  unsigned long simdi = millis();
  if (b == LOW && butonOnceki == HIGH) { butonBasma = simdi; uzunIslendi = false; }
  if (b == LOW && !uzunIslendi && simdi - butonBasma > 1000) {      // Uzun basış
    uzunIslendi = true;
    if (durum == BEKLE || durum == BITTI) {
      sensor.kalibrasyonuSifirla();
      durumDegistir(KALIBRASYON);
    }
  }
  if (b == HIGH && butonOnceki == LOW && !uzunIslendi && simdi - butonBasma > 30) {  // Kısa basış
    if (durum == YARIS || durum == GERI_SAYIM) { motor.dur(); durumDegistir(BEKLE); }
    else if (durum == BEKLE || durum == BITTI) yarisiBaslat();
  }
  butonOnceki = b;
}

// ---------------- Seri komutlar ----------------
void komutIsle(const char* s)
{
  if (strcmp(s, "yardim") == 0) {
    Serial.println(F("kp= ki= kd= v= vmax= tur= | goster kaydet varsayilan kal basla dur tel sensor"));
  } else if (strcmp(s, "goster") == 0) {
    parametreleriGoster();
  } else if (strcmp(s, "kaydet") == 0) {
    parametreleriKaydet(); Serial.println(F("Kaydedildi"));
  } else if (strcmp(s, "varsayilan") == 0) {
    parametreVarsayilan(par); pid.katsayilar(par.kp, par.ki, par.kd); parametreleriGoster();
  } else if (strcmp(s, "kal") == 0) {
    sensor.kalibrasyonuSifirla(); durumDegistir(KALIBRASYON);
  } else if (strcmp(s, "basla") == 0) {
    yarisiBaslat();
  } else if (strcmp(s, "dur") == 0) {
    motor.dur(); durumDegistir(BEKLE);
  } else if (strcmp(s, "tel") == 0) {
    telemetri = !telemetri;
    Serial.println(telemetri ? F("Telemetri acik: konum,hata,hiz,duzeltme") : F("Telemetri kapali"));
  } else if (strcmp(s, "sensor") == 0) {
    sensor.oku();
    for (uint8_t i = 0; i < SENSOR_SAYISI; i++) { Serial.print(sensor.deger[i]); Serial.print(' '); }
    Serial.print(F(" konum=")); Serial.println(sensor.konum);
  } else if (parametreKomutu(par, s)) {
    pid.katsayilar(par.kp, par.ki, par.kd);
    parametreleriGoster();
  } else {
    Serial.print(F("Bilinmeyen komut: ")); Serial.println(s);
  }
}

void seriOku()
{
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (satirUzunluk > 0) { satir[satirUzunluk] = 0; komutIsle(satir); satirUzunluk = 0; }
    } else if (satirUzunluk < sizeof(satir) - 1) {
      satir[satirUzunluk++] = c;
    }
  }
}

// -----------------------------------------------------------------------------
void setup()
{
  Serial.begin(SERI_HIZ);
  pinMode(PIN_BUTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  motor.baslat();
  sensor.baslat();
  parametreleriYukle();
  if (kalibrasyonuYukle()) Serial.println(F("Kalibrasyon EEPROM'dan yuklendi"));
  else Serial.println(F("Kalibrasyon yok: butona 1 sn basili tut"));
  parametreleriGoster();
  Serial.println(F("Hazir. 'yardim' yaz."));
}

void loop()
{
  seriOku();
  butonuOku();

  switch (durum) {
    case BEKLE:
      digitalWrite(PIN_LED, (millis() / 500) % 2);
      break;
    case KALIBRASYON:
      digitalWrite(PIN_LED, (millis() / 100) % 2);
      kalibrasyonAdimi();
      break;
    case GERI_SAYIM: {
      unsigned long gecen = millis() - durumZamani;
      digitalWrite(PIN_LED, HIGH);
      if (gecen / 1000 != (gecen - 2) / 1000 && gecen < 3000) bip(80);   // Her saniye bip
      if (gecen >= 3000) { bip(300); sonDongu = millis(); durumDegistir(YARIS); }
      break;
    }
    case YARIS:
      yarisAdimi();
      break;
    case BITTI:
      digitalWrite(PIN_LED, HIGH);
      break;
  }
}
