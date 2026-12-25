/*
  LES CAPTEURS ET LES BROCHES. INA226 et DS3231 sont lus directement : quelques octets chacun.
  Une lecture ratée renvoie ABSENT, jamais 0.
*/
#pragma once
#include <SPI.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"
#include "energie.h"

const int BROCHE_PRESSION[2] = {34, 35}, BROCHE_MQ8[2] = {36, 39};   // ponts 10 kΩ / 20 kΩ (5 V → 3,3 V)
const int BROCHE_SONDES = 4, BROCHE_CS_SD = 5, BROCHE_ANEMOMETRE = 27;
// Sorties : résistance de 10 kΩ vers la masse sur CHACUNE. Carte éteinte ou en redémarrage = tout coupé.
const int BROCHE_ELECTROLYSEUR = 25, BROCHE_VANNE = 26, BROCHE_VENTILATEUR = 32, BROCHE_BUZZER = 33, BROCHE_LED = 2;
// Contacts vers la masse, fermés quand tout va bien : un fil coupé est donc vu comme un danger.
const int BROCHE_ARRET_URGENCE = 16, BROCHE_DETECTEUR = 14, BROCHE_EAU = 13;
const int BROCHE_BOUTON = 17;

// ---------- I²C ----------
bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = Wire.read();
  return true;
}
void ecrireRegistre(uint8_t adresse, uint8_t registre, uint16_t valeur) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  Wire.write(valeur >> 8);
  Wire.write(valeur & 0xFF);
  Wire.endTransmission();
}
/** Vrai si le registre contient déjà la bonne valeur ; sinon l'écrit (module neuf ou rebranché). */
bool verifierReglage(uint8_t adresse, uint8_t registre, uint16_t voulu) {
  uint8_t r[2];
  if (!lireI2C(adresse, registre, r, 2)) return false;
  if ((r[0] << 8 | r[1]) == voulu) return true;
  ecrireRegistre(adresse, registre, voulu);
  return false;
}

struct MesureDC { float volts = ABSENT, amperes = ABSENT, watts = ABSENT; };

MesureDC lireIna226(uint8_t adresse, float shunt) {
  MesureDC m;
  uint8_t s[2], b[2];
  if (!verifierReglage(adresse, 0x00, 0x4727) || !lireI2C(adresse, 0x01, s, 2) || !lireI2C(adresse, 0x02, b, 2)) return m;
  m.volts = (b[0] << 8 | b[1]) * 1.25e-3f;
  m.amperes = (int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / shunt;
  m.watts = m.volts * m.amperes;
  return m;
}

// ---------- Horloge DS3231, réglée à l'heure de Djibouti ----------
const long long HEURE_PLAUSIBLE = 1767225600LL;   // 1er janvier 2026
uint8_t dcb(int v) { return (v / 10) << 4 | (v % 10); }
int depuisDcb(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

constexpr long long versSecondes(int annee, int mois, int jour, int h, int m, int s) {
  annee -= mois <= 2;
  const int siecle = annee / 400, an = annee - siecle * 400;
  const int jourAn = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
  const long jours = siecle * 146097L + an * 365 + an / 4 - an / 100 + jourAn - 719468;
  return jours * 86400LL + h * 3600L + m * 60 + s;
}
static_assert(versSecondes(2026, 1, 1, 0, 0, 0) == HEURE_PLAUSIBLE);

/** Secondes depuis 1970, heure de Djibouti ; 0 si l'horloge est absente ou pas réglée. */
long long lireHorloge() {
  uint8_t etat, r[7];
  if (!lireI2C(0x68, 0x0F, &etat, 1) || (etat & 0x80) || !lireI2C(0x68, 0x00, r, 7)) return 0;
  const long long t = versSecondes(2000 + depuisDcb(r[6]), depuisDcb(r[5] & 0x1F), depuisDcb(r[4] & 0x3F),
                                   depuisDcb(r[2] & 0x3F), depuisDcb(r[1]), depuisDcb(r[0]));
  return t > HEURE_PLAUSIBLE ? t : 0;
}
void reglerHorloge(int annee, int mois, int jour, int h, int m) {
  Wire.beginTransmission(0x68);
  Wire.write(0x00);
  for (int x : {0, m, h, 1, jour, mois, annee % 100}) Wire.write(dcb(x));
  Wire.endTransmission();
  Wire.beginTransmission(0x68);
  Wire.write(0x0F);                        // efface l'indicateur « horloge arrêtée »
  Wire.write(0x00);
  Wire.endTransmission();
}

// ---------- Entrées analogiques ----------
/** Tension aux bornes du capteur (avant le pont 10 kΩ / 20 kΩ). */
float lireCapteur5V(int broche) {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(broche);
  return mv / 16 * 1.5f / 1000;
}
bool contactFerme(int broche) { return digitalRead(broche) == LOW; }

// ---------- DS18B20 : positions 1 à 4 ----------
const int NB_SONDES = 4;
const char* const NOM_SONDE[NB_SONDES] = {"cartouche A", "cartouche B", "panneau", "bain"};
OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);
float lireSonde(const uint8_t* adresse) {
  if (adresse[0] == 0) return ABSENT;          // position pas encore attribuée
  const float t = bus18b20.getTempC(adresse);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}

// ---------- Anémomètre (contact, 0,667 m/s par Hz) ----------
volatile uint32_t impulsionsVent = 0, dernierVentUs = 0;
void IRAM_ATTR surVent() {
  const uint32_t t = micros();
  if (t - dernierVentUs < 5000) return;        // rebond
  dernierVentUs = t;
  impulsionsVent = impulsionsVent + 1;
}
