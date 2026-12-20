// =============================================================================
//  HAT İZLEYEN YARIŞ ROBOTU – Ayarlar.h  (Arduino Nano / Uno)
// =============================================================================
#pragma once
#include <Arduino.h>

// ---------------- Sensör dizisi (QTR-5A / TCRT5000 x5, analog) ----------------
const uint8_t SENSOR_SAYISI = 5;
const uint8_t SENSOR_PINLERI[SENSOR_SAYISI] = { A0, A1, A2, A3, A6 };  // soldan sağa (Nano'da A6 analog)
const uint8_t PIN_SENSOR_LED   = 12;   // Sensör IR LED'lerini açıp kapatma (ortam ışığı ölçümü için)
const uint8_t PIN_ISARET_SAG   = A7;   // Sağdaki başlangıç/bitiş işaret sensörü (analog, Nano)

// ---------------- TB6612FNG motor sürücü ----------------
const uint8_t PIN_PWMA = 5,  PIN_AIN1 = 7, PIN_AIN2 = 8;   // Sol motor
const uint8_t PIN_PWMB = 6,  PIN_BIN1 = 9, PIN_BIN2 = 4;   // Sağ motor
const uint8_t PIN_STBY = 10;

// ---------------- Arayüz ----------------
const uint8_t PIN_BUTON = 2;          // Kısa basış: başla/dur, uzun basış (1 sn): kalibrasyon
const uint8_t PIN_LED   = 13;
const uint8_t PIN_BUZZER = 3;

// ---------------- Konum ----------------
// Konum 0 (çizgi en solda) ... 4000 (en sağda), merkez 2000
const int KONUM_MERKEZ = 2000;
const int CIZGI_ESIK   = 200;          // Normalize değer (0-1000) bunun altındaysa sensör çizgiyi görmüyor sayılır

// ---------------- Varsayılan parametreler (seri porttan değiştirilip EEPROM'a yazılır) ----------------
const float VARSAYILAN_KP = 0.08f;
const float VARSAYILAN_KI = 0.0f;
const float VARSAYILAN_KD = 0.9f;
const int   VARSAYILAN_TABAN_HIZ = 150;   // Virajda
const int   VARSAYILAN_MAKS_HIZ  = 230;   // Düzlükte
const int   VARSAYILAN_TUR_SAYISI = 2;    // Bu kadar tur sonra dur

// ---------------- Hız profili ----------------
const int  DUZLUK_HATA_ESIK = 250;         // |hata| bunun altındaysa robot düzlükte sayılır
const unsigned long DUZLUK_SURE_MS = 150;  // Bu kadar süre düzlükteyse hızlan
const int  HIZLANMA_ADIM = 4;              // Her döngüde hız artışı (yumuşak hızlanma)

const unsigned long DONGU_MS = 2;          // Kontrol döngüsü periyodu (500 Hz)
const long SERI_HIZ = 115200;
