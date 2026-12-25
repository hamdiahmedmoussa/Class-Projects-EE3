/*
  LES CAPTEURS. TMP117, INA228 et DS3231 sont lus directement : quelques octets chacun.
  Une lecture ratée renvoie ABSENT, jamais 0.
*/
#pragma once
#include <Wire.h>
#include <time.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "bilan.h"

const int BROCHE_SONDES = 4, BROCHE_RELAIS = 26, BROCHE_BUZZER = 25;
const int BROCHE_ROUGE = 33, BROCHE_VERTE = 13, BROCHE_BOUTON = 32, BROCHE_COUVERCLE = 14, BROCHE_CELLULE = 35;

bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = Wire.read();
  return true;
}

float lireTmp117(uint8_t adresse) {
  uint8_t r[2];
  return lireI2C(adresse, 0x00, r, 2) ? decoderTmp117(r[0] << 8 | r[1]) : ABSENT;
}

/** INA228 sur le panneau : faux si le module ne répond pas. Tension et courant moyennés sur 0,8 s. */
bool lirePanneau(float& volts, float& watts) {
  uint8_t c[2], s[3], b[3];
  volts = watts = ABSENT;
  if (!lireI2C(0x40, 0x01, c, 2)) return false;
  if (c[0] != 0xFB || c[1] != 0x6C) {
    Wire.beginTransmission(0x40);
    for (uint8_t o : {0x01, 0xFB, 0x6C}) Wire.write(o);
    Wire.endTransmission();
    return false;
  }
  if (!lireI2C(0x40, 0x04, s, 3) || !lireI2C(0x40, 0x05, b, 3)) return false;
  volts = decoderIna228(b[0], b[1], b[2]) * 195.3125e-6f;
  const float amperes = decoderIna228(s[0], s[1], s[2]) * 312.5e-9f / SHUNT_OHMS;
  watts = amperes > 0 ? volts * amperes : 0;
  return true;
}

// ---------- DS18B20 ----------
const int NB_SONDES = 7;
const char* const NOM_SONDE[NB_SONDES] = {"PRODUIT", "LIMITE", "FOND", "HAUT", "COFFRE", "EXT", "BOITIER"};
OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);

float lireSonde(const uint8_t* adresse) {
  if (adresse[0] == 0) return ABSENT;          // position pas encore attribuée
  const float t = bus18b20.getTempC(adresse);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}

/** Toutes les températures. Attend 0,75 s la conversion des DS18B20. */
Temperatures lireTemperatures(const uint8_t (&adresses)[NB_SONDES][8]) {
  static const float C_TMP[2] = CORRECTION_TMP, C_SONDES[NB_SONDES] = CORRECTION_SONDES;
  Temperatures t;
  bus18b20.requestTemperatures();
  t.haut = lireTmp117(0x48) + C_TMP[0];
  t.bas = lireTmp117(0x49) + C_TMP[1];
  float* const ou[NB_SONDES] = {&t.produit, &t.limite, &t.fond, &t.hautBain, &t.coffre, &t.exterieur, &t.boitier};
  for (int i = 0; i < NB_SONDES; i++) *ou[i] = lireSonde(adresses[i]) + C_SONDES[i];
  return t;
}

/** Pont 100 kΩ / 100 kΩ. */
float lireCellule() {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(BROCHE_CELLULE);
  return mv / 16 * 2 / 1000.0f;
}
/** Aimant loin du contact : couvercle ouvert. */
bool couvercleOuvert() { return digitalRead(BROCHE_COUVERCLE) == HIGH; }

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
