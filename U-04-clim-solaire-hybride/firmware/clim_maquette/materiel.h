/*
  LES CAPTEURS. INA226, SHT31, DS3231 et PZEM-004T sont lus directement : quelques octets chacun,
  pas besoin de bibliothèque. Une lecture ratée renvoie ABSENT, jamais 0.
*/
#pragma once
#include <Wire.h>
#include <time.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "energie.h"

const int BROCHE_SONDES = 4;
const int BROCHE_PZEM_RX = 16, BROCHE_PZEM_TX = 17;
const int BROCHE_COMPRESSEUR = 25, BROCHE_RESEAU_INTERDIT = 26;
const int BROCHE_POMPE = 27, BROCHE_VENTILATEUR = 14, BROCHE_RESISTANCE = 33;
const int BROCHE_BOUTON = 32, BROCHE_BUZZER = 23;

bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = Wire.read();
  return true;
}

// ---------- INA226 : 0x40 solaire, 0x41 réseau, 0x42 charges ----------
struct MesureDC {
  float volts = ABSENT, amperes = ABSENT, watts = ABSENT;
};

MesureDC lireIna226(uint8_t adresse) {
  MesureDC m;
  uint8_t c[2], s[2], b[2];
  if (!lireI2C(adresse, 0x00, c, 2)) return m;
  if (c[0] != 0x47 || c[1] != 0x27) {          // moyenne de 64 mesures, en continu ; première lecture ensuite
    Wire.beginTransmission(adresse);
    Wire.write(0x00);
    Wire.write(0x47);
    Wire.write(0x27);
    Wire.endTransmission();
    return m;
  }
  if (!lireI2C(adresse, 0x01, s, 2) || !lireI2C(adresse, 0x02, b, 2)) return m;
  m.volts = (b[0] << 8 | b[1]) * 1.25e-3f;
  m.amperes = (int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / SHUNT_OHMS;
  m.watts = m.amperes > 0 ? m.volts * m.amperes : 0;
  return m;
}

// ---------- SHT31 : 0x44 pièce, 0x45 extérieur ----------
uint8_t crcSht31(uint8_t a, uint8_t b) {
  uint8_t crc = 0xFF;
  for (uint8_t o : {a, b}) {
    crc ^= o;
    for (int i = 0; i < 8; i++) crc = crc & 0x80 ? crc << 1 ^ 0x31 : crc << 1;
  }
  return crc;
}

void lireSht31(uint8_t adresse, float& t, float& hr) {
  t = hr = ABSENT;
  Wire.beginTransmission(adresse);
  Wire.write(0x24);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return;
  delay(16);
  if (Wire.requestFrom(adresse, (uint8_t)6) != 6) return;
  uint8_t r[6];
  for (uint8_t& x : r) x = Wire.read();
  if (crcSht31(r[0], r[1]) != r[2] || crcSht31(r[3], r[4]) != r[5]) return;
  t = -45 + 175.0f * (r[0] << 8 | r[1]) / 65535;
  hr = 100.0f * (r[3] << 8 | r[4]) / 65535;
}

// ---------- DS18B20 ----------
const int NB_SONDES = 5;
enum Sonde { BAC, ALLER, RETOUR, BATTERIE, BOITIER };
const char* const NOM_SONDE[NB_SONDES] = {"bac", "aller", "retour", "batterie", "boitier"};
OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);

float lireSonde(const uint8_t* adresse) {
  if (adresse[0] == 0) return ABSENT;          // position pas encore attribuée
  const float t = bus18b20.getTempC(adresse);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}

// ---------- PZEM-004T : on demande, et on lit la réponse à la seconde suivante ----------
MesurePzem pzem;
unsigned long pzemMs = 0;

bool pzemPresent() { return pzemMs && millis() - pzemMs < 10000; }

void suivrePzem() {
  uint8_t r[32];
  size_t n = 0;
  while (Serial2.available()) {
    const uint8_t o = Serial2.read();
    if (n < sizeof(r)) r[n++] = o;
  }
  const MesurePzem m = decoderPzem(r, n);
  if (m.ok) {
    pzem = m;
    pzemMs = millis();
  }
  static const uint8_t DEMANDE[8] = {0xF8, 0x04, 0x00, 0x00, 0x00, 0x0A, 0x64, 0x64};   // adresse générale, registres 0 à 9
  Serial2.write(DEMANDE, sizeof(DEMANDE));
}

// ---------- Horloge DS3231, à l'heure universelle ----------
const time_t HEURE_PLAUSIBLE = 1767225600;     // 1er janvier 2026

uint8_t dcb(int v) { return (v / 10) << 4 | (v % 10); }
int depuisDcb(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

constexpr time_t versEpoque(int annee, int mois, int jour, int h, int m, int s) {
  annee -= mois <= 2;
  const int siecle = annee / 400, an = annee - siecle * 400;
  const int jourAn = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
  const long jours = siecle * 146097L + an * 365 + an / 4 - an / 100 + jourAn - 719468;
  return (time_t)jours * 86400 + h * 3600 + m * 60 + s;
}
static_assert(versEpoque(2026, 1, 1, 0, 0, 0) == HEURE_PLAUSIBLE);

bool lireHorloge(time_t& t) {
  uint8_t etat, r[7];
  if (!lireI2C(0x68, 0x0F, &etat, 1) || (etat & 0x80) || !lireI2C(0x68, 0x00, r, 7)) return false;
  t = versEpoque(2000 + depuisDcb(r[6]), depuisDcb(r[5] & 0x1F), depuisDcb(r[4] & 0x3F),
                 depuisDcb(r[2] & 0x3F), depuisDcb(r[1]), depuisDcb(r[0]));
  return t > HEURE_PLAUSIBLE;
}

void ecrireHorloge(time_t t) {
  tm d;
  gmtime_r(&t, &d);
  Wire.beginTransmission(0x68);
  Wire.write(0x00);
  for (int x : {d.tm_sec, d.tm_min, d.tm_hour, d.tm_wday + 1, d.tm_mday, d.tm_mon + 1, d.tm_year % 100}) Wire.write(dcb(x));
  Wire.endTransmission();
  Wire.beginTransmission(0x68);
  Wire.write(0x0F);                            // efface l'indicateur « horloge arrêtée »
  Wire.write(0x00);
  Wire.endTransmission();
}
