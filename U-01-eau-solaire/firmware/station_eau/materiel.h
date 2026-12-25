/*
  LES CAPTEURS. SHT31, INA219, DS3231, MAX31855 et HX711 sont lus directement : quelques octets
  chacun, pas besoin de bibliothèque. Une lecture ratée renvoie ABSENT, jamais 0.
*/
#pragma once
#include <SPI.h>
#include <Wire.h>
#include <time.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "physique.h"

const int BROCHE_SONDES = 4;
const int BROCHE_CS_SD = 5, BROCHE_CS_THERMOCOUPLE = 13;
const int BROCHE_BALANCE_DOUT[2] = {26, 32}, BROCHE_BALANCE_SCK[2] = {27, 33};
const int BROCHE_TDS = 34, BROCHE_BATTERIE = 35;
const int BROCHE_VENTILATEUR = 25;
const int BROCHE_LED = 2;                 // LED bleue de la carte : clignote en cas d'alarme

// ---------- I²C ----------
bool lireI2C(TwoWire& bus, uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  bus.beginTransmission(adresse);
  bus.write(registre);
  if (bus.endTransmission(false) != 0 || bus.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = bus.read();
  return true;
}

/** SHT31 : température (°C) et humidité (%). */
void lireSht31(TwoWire& bus, uint8_t adresse, float& t, float& hr) {
  t = hr = ABSENT;
  bus.beginTransmission(adresse);
  bus.write(0x24);                        // une mesure, haute précision
  bus.write(0x00);
  if (bus.endTransmission() != 0) return;
  delay(16);
  if (bus.requestFrom(adresse, (uint8_t)6) != 6) return;
  uint8_t r[6];
  for (uint8_t& x : r) x = bus.read();
  if (crcSht31(r[0], r[1]) != r[2] || crcSht31(r[3], r[4]) != r[5]) return;
  t = -45 + 175.0f * (r[0] << 8 | r[1]) / 65535;
  hr = 100.0f * (r[3] << 8 | r[4]) / 65535;
}

/** INA219 (réglage d'usine, shunt 0,1 Ω : ± 3,2 A). */
bool lireIna219(uint8_t adresse, float& volts, float& amperes) {
  uint8_t s[2], b[2];
  if (!lireI2C(Wire, adresse, 0x01, s, 2) || !lireI2C(Wire, adresse, 0x02, b, 2)) return false;
  amperes = (int16_t)(s[0] << 8 | s[1]) * 10e-6f / 0.1f;
  volts = ((b[0] << 8 | b[1]) >> 3) * 0.004f;
  return true;
}

// ---------- Horloge DS3231, réglée à l'heure de Djibouti (pas de changement d'heure) ----------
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

/** Secondes depuis 1970, heure de Djibouti ; 0 si l'horloge est absente ou n'a jamais été réglée. */
long long lireHorloge() {
  uint8_t etat, r[7];
  if (!lireI2C(Wire, 0x68, 0x0F, &etat, 1) || (etat & 0x80) || !lireI2C(Wire, 0x68, 0x00, r, 7)) return 0;
  const long long t = versSecondes(2000 + depuisDcb(r[6]), depuisDcb(r[5] & 0x1F), depuisDcb(r[4] & 0x3F),
                                   depuisDcb(r[2] & 0x3F), depuisDcb(r[1]), depuisDcb(r[0]));
  return t > HEURE_PLAUSIBLE ? t : 0;
}

void reglerHorloge(int annee, int mois, int jour, int h, int m) {
  Wire.beginTransmission(0x68);
  Wire.write(0x00);
  const int v[7] = {0, m, h, 1, jour, mois, annee % 100};
  for (int x : v) Wire.write(dcb(x));
  Wire.endTransmission();
  Wire.beginTransmission(0x68);
  Wire.write(0x0F);                       // efface l'indicateur « horloge arrêtée »
  Wire.write(0x00);
  Wire.endTransmission();
}

// ---------- Thermocouple ----------
float lireThermocouple() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(BROCHE_CS_THERMOCOUPLE, LOW);
  const uint32_t trame = SPI.transfer32(0);
  digitalWrite(BROCHE_CS_THERMOCOUPLE, HIGH);
  SPI.endTransaction();
  return decoderThermocouple(trame);
}

// ---------- Balances HX711 : une valeur toutes les 100 ms, on garde les 15 dernières ----------
struct Balance {
  int32_t valeurs[15];
  int nb = 0, suivante = 0;
  unsigned long derniereMs = 0;
} balances[2];
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;

/** À appeler souvent : lit le HX711 seulement s'il a une valeur prête (moins de 0,1 ms). */
void suivreBalance(int i) {
  if (digitalRead(BROCHE_BALANCE_DOUT[i]) == HIGH) return;
  uint32_t brut = 0;
  portENTER_CRITICAL(&verrou);            // une pause de 60 µs pendant la lecture éteindrait le HX711
  for (int k = 0; k < 25; k++) {          // 24 bits, puis 1 impulsion : gain 128
    digitalWrite(BROCHE_BALANCE_SCK[i], HIGH);
    delayMicroseconds(1);
    if (k < 24) brut = brut << 1 | digitalRead(BROCHE_BALANCE_DOUT[i]);
    digitalWrite(BROCHE_BALANCE_SCK[i], LOW);
    delayMicroseconds(1);
  }
  portEXIT_CRITICAL(&verrou);
  // Butées : cellule débranchée ou surchargée. 0 ou -1 exactement : fil coupé.
  if (brut == 0x7FFFFF || brut == 0x800000 || brut == 0 || brut == 0xFFFFFF) return;
  Balance& b = balances[i];
  b.valeurs[b.suivante] = decoderBalance(brut);
  b.suivante = (b.suivante + 1) % 15;
  if (b.nb < 15) b.nb++;
  b.derniereMs = millis();
}

/** Médiane des 15 dernières valeurs brutes. Faux si la balance ne répond plus. */
bool lireBalance(int i, int32_t& brut) {
  Balance& b = balances[i];
  if (b.nb == 15 && millis() - b.derniereMs > 3000) b.nb = 0;
  if (b.nb < 15) return false;
  int32_t copie[15];
  memcpy(copie, b.valeurs, sizeof(copie));
  brut = mediane(copie, 15);
  return true;
}

// ---------- DS18B20 ----------
OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);

float lireSonde(const uint8_t* adresse) {
  if (adresse[0] == 0) return ABSENT;     // position pas encore attribuée
  const float t = bus18b20.getTempC(adresse);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;   // -127 : débranchée ; 85 : valeur d'allumage
}

// ---------- Entrées analogiques ----------
float lireVolts(int broche) {
  uint32_t somme = 0;
  for (int i = 0; i < 32; i++) somme += analogReadMilliVolts(broche);
  return somme / 32000.0f;
}
/** Pont 100 kΩ / 27 kΩ. Sous 5 V : pas de batterie (alimentation USB). */
float lireBatterie() {
  const float v = lireVolts(BROCHE_BATTERIE) * 127 / 27;
  return v > 5 ? v : ABSENT;
}

void preparerMateriel() {
  pinMode(BROCHE_CS_SD, OUTPUT);
  digitalWrite(BROCHE_CS_SD, HIGH);
  pinMode(BROCHE_CS_THERMOCOUPLE, OUTPUT);
  digitalWrite(BROCHE_CS_THERMOCOUPLE, HIGH);
  SPI.begin(18, 19, 23);
  Wire.begin(21, 22);
  Wire.setTimeOut(50);
  Wire1.begin(16, 17);
  Wire1.setTimeOut(50);
  for (int i = 0; i < 2; i++) {
    pinMode(BROCHE_BALANCE_DOUT[i], INPUT_PULLUP);   // sans module, la broche reste à 1 : « pas prêt »
    pinMode(BROCHE_BALANCE_SCK[i], OUTPUT);
    digitalWrite(BROCHE_BALANCE_SCK[i], LOW);
  }
  bus18b20.begin();
  bus18b20.setWaitForConversion(false);
}
