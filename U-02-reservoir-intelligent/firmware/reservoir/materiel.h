/*
  LES CAPTEURS : tout ce qui touche au matériel est ici.
  INA226 (courant, tension) et DS3231 (horloge) sont lus directement en I²C : quelques registres
  suffisent, pas besoin de bibliothèque. Adresses des registres : fiches techniques de TI et d'Analog Devices.
*/
#pragma once
#include <Wire.h>
#include <time.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "niveau.h"

const int BROCHE_TRIG = 26, BROCHE_ECHO = 27;
const int BROCHE_DEBIT_1 = 34, BROCHE_DEBIT_2 = 35;
const int BROCHE_NOEUD_A = 18, BROCHE_NOEUD_B = 19;
const int BROCHE_RELAIS = 23;
const int BROCHE_DS18B20 = 4;
const int BROCHE_BATTERIE = 36;
const int BROCHE_BUZZER = 13;
const int BROCHE_BOUTON = 16;

// ---------- Débitmètres ----------
volatile uint32_t impulsions1 = 0, impulsions2 = 0;
void IRAM_ATTR surImpulsion1() { impulsions1 = impulsions1 + 1; }
void IRAM_ATTR surImpulsion2() { impulsions2 = impulsions2 + 1; }

// ---------- INA226 (0x40) ----------
const uint8_t ADRESSE_INA = 0x40;

bool lireRegistre16(uint8_t adresse, uint8_t registre, uint16_t& valeur) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(adresse, (uint8_t)2) != 2) return false;
  valeur = Wire.read() << 8;
  valeur |= Wire.read();
  return true;
}

/** Moyenne de 64 mesures de 1,1 ms, en continu. À refaire si le module a été débranché. */
void configurerIna() {
  Wire.beginTransmission(ADRESSE_INA);
  Wire.write(0x00);
  Wire.write(0x47);
  Wire.write(0x27);
  Wire.endTransmission();
}

bool lireIna(float& tensionV, float& courantA) {
  uint16_t config, shunt, bus;
  if (!lireRegistre16(ADRESSE_INA, 0x00, config)) return false;
  if (config != 0x4727) configurerIna();
  if (!lireRegistre16(ADRESSE_INA, 0x01, shunt) || !lireRegistre16(ADRESSE_INA, 0x02, bus)) return false;
  tensionV = bus * 1.25e-3f;                        // 1,25 mV par unité
  courantA = (int16_t)shunt * 2.5e-6f / SHUNT_OHMS; // 2,5 µV par unité
  return true;
}

// ---------- Horloge DS3231 (0x68), gardée en temps universel ----------
const uint8_t ADRESSE_HORLOGE = 0x68;
const time_t HEURE_PLAUSIBLE = 1767225600;          // 1er janvier 2026 : avant, l'horloge n'est pas réglée

uint8_t dcb(int v) { return (v / 10) << 4 | (v % 10); }
int depuisDcb(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

/** Date universelle → secondes depuis 1970. */
constexpr time_t versEpoque(int annee, int mois, int jour, int h, int m, int s) {
  annee -= mois <= 2;
  const int siecle = annee / 400, an = annee - siecle * 400;
  const int jourAn = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
  const long jours = siecle * 146097L + an * 365 + an / 4 - an / 100 + jourAn - 719468;
  return (time_t)jours * 86400 + h * 3600 + m * 60 + s;
}
static_assert(versEpoque(2026, 1, 1, 0, 0, 0) == 1767225600);
static_assert(versEpoque(2028, 2, 29, 12, 0, 0) == 1835438400);

bool lireHorloge(time_t& t) {
  Wire.beginTransmission(ADRESSE_HORLOGE);
  Wire.write(0x0F);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(ADRESSE_HORLOGE, (uint8_t)1) != 1) return false;
  if (Wire.read() & 0x80) return false;             // l'horloge s'est arrêtée (pile vide) : heure fausse
  Wire.beginTransmission(ADRESSE_HORLOGE);
  Wire.write(0x00);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(ADRESSE_HORLOGE, (uint8_t)7) != 7) return false;
  uint8_t r[7];
  for (uint8_t& x : r) x = Wire.read();
  t = versEpoque(2000 + depuisDcb(r[6]), depuisDcb(r[5] & 0x1F), depuisDcb(r[4] & 0x3F),
                 depuisDcb(r[2] & 0x3F), depuisDcb(r[1]), depuisDcb(r[0]));
  return t > HEURE_PLAUSIBLE;
}

void ecrireHorloge(time_t t) {
  tm d;
  gmtime_r(&t, &d);
  Wire.beginTransmission(ADRESSE_HORLOGE);
  Wire.write(0x00);
  Wire.write(dcb(d.tm_sec));
  Wire.write(dcb(d.tm_min));
  Wire.write(dcb(d.tm_hour));
  Wire.write(d.tm_wday + 1);
  Wire.write(dcb(d.tm_mday));
  Wire.write(dcb(d.tm_mon + 1));
  Wire.write(dcb(d.tm_year % 100));
  Wire.endTransmission();
  Wire.beginTransmission(ADRESSE_HORLOGE);          // efface l'indicateur « horloge arrêtée »
  Wire.write(0x0F);
  Wire.write(0x00);
  Wire.endTransmission();
}

// ---------- Température de l'air (DS18B20) ----------
OneWire fil(BROCHE_DS18B20);
DallasTemperature sondes(&fil);
float temperatureC = 30;                            // valeur de repli si la sonde est absente
bool temperatureValide = false;

/** Lit la conversion lancée 10 s plus tôt, puis lance la suivante (aucune attente). */
void lireTemperature() {
  const float t = sondes.getTempCByIndex(0);
  temperatureValide = t > -20 && t < 84;            // -127 = absente, 85 = pas encore convertie
  if (temperatureValide) temperatureC = t;
  sondes.requestTemperatures();
}

// ---------- Niveau (JSN-SR04T) : 7 mesures espacées de 100 ms, puis la médiane ----------
const int NB_ECHOS = 7;
float echos[NB_ECHOS];
int tirs = 0, nbEchos = 0;
bool serieEnCours = false;
float derniereDistanceCm = 0;

void lancerSerieNiveau() {
  tirs = nbEchos = 0;
  serieEnCours = true;
}

/** Un tir. Vrai quand la série est finie ET bonne ; hauteurCm contient alors la hauteur d'eau. */
bool tirerEcho(float& hauteurCm) {
  digitalWrite(BROCHE_TRIG, LOW);
  delayMicroseconds(3);
  digitalWrite(BROCHE_TRIG, HIGH);
  delayMicroseconds(15);
  digitalWrite(BROCHE_TRIG, LOW);
  const unsigned long us = pulseIn(BROCHE_ECHO, HIGH, 30000);
  if (us) echos[nbEchos++] = us;
  if (++tirs < NB_ECHOS) return false;

  serieEnCours = false;
  if (nbEchos < 4) return false;                    // trop de tirs sans écho
  derniereDistanceCm = distanceCm(mediane(echos, nbEchos), temperatureC);
  if (derniereDistanceCm < 20 || derniereDistanceCm > HAUTEUR_CAPTEUR_CM + 5) return false;
  hauteurCm = HAUTEUR_CAPTEUR_CM - derniereDistanceCm;
  if (hauteurCm < 0) hauteurCm = 0;
  return true;
}

/** Pont 100 kΩ / 22 kΩ. */
float lireBatterie() { return analogReadMilliVolts(BROCHE_BATTERIE) / 1000.0f * (122.0f / 22.0f); }

void preparerMateriel() {
  pinMode(BROCHE_TRIG, OUTPUT);
  pinMode(BROCHE_ECHO, INPUT);
  pinMode(BROCHE_NOEUD_A, INPUT);
  pinMode(BROCHE_NOEUD_B, INPUT);
  pinMode(BROCHE_DEBIT_1, INPUT);
  pinMode(BROCHE_DEBIT_2, INPUT);
  attachInterrupt(digitalPinToInterrupt(BROCHE_DEBIT_1), surImpulsion1, RISING);
  attachInterrupt(digitalPinToInterrupt(BROCHE_DEBIT_2), surImpulsion2, RISING);
  configurerIna();
  sondes.begin();
  sondes.requestTemperatures();                     // la première fois : on attend le résultat
  sondes.setWaitForConversion(false);
  lireTemperature();
}
