/*
  LES CAPTEURS. INA228, INA226 et DS3231 sont lus directement : quelques octets chacun.
  Une lecture ratée renvoie ABSENT, jamais 0.
*/
#pragma once
#include <SPI.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "energie.h"

const int BROCHE_ANEMOMETRE = 27, BROCHE_GIROUETTE = 35, BROCHE_HALL = 34;
const int BROCHE_SONDES = 4, BROCHE_CS_SD = 5;
const int BROCHE_FREIN = 25;               // HIGH = desserré
const int BROCHE_PRIORITAIRE = 26, BROCHE_SECONDAIRE = 33;
const int BROCHE_BOUTON = 32, BROCHE_LED = 2;

// ---------- Impulsions : le nombre et l'instant exact de la dernière ----------
struct Impulsions {
  volatile uint32_t n = 0, dernierUs = 0;
};
Impulsions anemometre, hall;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;

/** minimumUs : deux impulsions plus proches sont des rebonds du contact. */
void IRAM_ATTR noterImpulsion(Impulsions& i, uint32_t minimumUs) {
  const uint32_t t = micros();
  portENTER_CRITICAL_ISR(&verrou);
  if (t - i.dernierUs > minimumUs) {
    i.n = i.n + 1;
    i.dernierUs = t;
  }
  portEXIT_CRITICAL_ISR(&verrou);
}
void IRAM_ATTR surAnemometre() { noterImpulsion(anemometre, 5000); }   // 200 Hz ≈ 130 m/s
void IRAM_ATTR surHall() { noterImpulsion(hall, 50000); }              // 1 aimant : 1 200 tr/min au plus

/** Fréquence depuis le dernier appel (Hz). */
float lireFrequence(Impulsions& i, Tachymetre& t) {
  portENTER_CRITICAL(&verrou);
  const uint32_t n = i.n, dernier = i.dernierUs;
  i.n = 0;
  portEXIT_CRITICAL(&verrou);
  suivreFrequence(t, n, dernier, micros());
  return t.hz;
}

float lireDirection() {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(BROCHE_GIROUETTE);
  return directionVent(mv / 16.0f);
}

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

/** INA228 (éolien, 85 V) : tension et courant moyennés sur 0,8 s, la puissance du vent change vite. */
MesureDC lireIna228() {
  MesureDC m;
  uint8_t s[3], b[3];
  if (!verifierReglage(0x40, 0x01, 0xFB6C) || !lireI2C(0x40, 0x04, s, 3) || !lireI2C(0x40, 0x05, b, 3)) return m;
  m.volts = decoderIna228(b[0], b[1], b[2]) * 195.3125e-6f;
  m.amperes = decoderIna228(s[0], s[1], s[2]) * 312.5e-9f / SHUNT_EOLIEN;
  m.watts = m.amperes > 0 ? m.volts * m.amperes : 0;
  return m;
}
/** INA226 : 0x41 solaire, 0x44 batterie (courant positif = elle se charge). */
MesureDC lireIna226(uint8_t adresse) {
  MesureDC m;
  uint8_t s[2], b[2];
  if (!verifierReglage(adresse, 0x00, 0x4727) || !lireI2C(adresse, 0x01, s, 2) || !lireI2C(adresse, 0x02, b, 2)) return m;
  m.volts = (b[0] << 8 | b[1]) * 1.25e-3f;
  m.amperes = (int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / SHUNT_20A;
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

// ---------- DS18B20 : position 1 = batterie, 2 = boîtier ----------
OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);
float lireSonde(const uint8_t* adresse) {
  if (adresse[0] == 0) return ABSENT;
  const float t = bus18b20.getTempC(adresse);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}

void preparerMateriel() {
  pinMode(BROCHE_ANEMOMETRE, INPUT_PULLUP);
  pinMode(BROCHE_HALL, INPUT);
  attachInterrupt(digitalPinToInterrupt(BROCHE_ANEMOMETRE), surAnemometre, FALLING);
  attachInterrupt(digitalPinToInterrupt(BROCHE_HALL), surHall, FALLING);
  pinMode(BROCHE_CS_SD, OUTPUT);
  digitalWrite(BROCHE_CS_SD, HIGH);
  SPI.begin(18, 19, 23);
  bus18b20.begin();
  bus18b20.setWaitForConversion(false);
}
