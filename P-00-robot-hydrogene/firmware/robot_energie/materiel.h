/*
  LES CAPTEURS ET LES BROCHES (README, 8.4). Une lecture ratée renvoie ABSENT, jamais 0.
  Pilotes INA226 et DS18B20 : les mêmes que ceux de la station.
*/
#pragma once
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "bord.h"
#include "config.h"

const int BROCHE_MQ8 = 34, BROCHE_PRESSION = 35;           // ponts 10 kΩ / 20 kΩ (5 V → 3,3 V)
const int BROCHE_SONDES = 4;
// Sorties : 10 kΩ vers la masse sur CHACUNE. Carte éteinte ou en redémarrage = vanne fermée, tout coupé.
const int BROCHE_VANNE = 25, BROCHE_RELAIS = 26, BROCHE_HACHEUR = 27, BROCHE_VENTILATEUR = 32, BROCHE_BUZZER = 33, BROCHE_LED = 2;
const int BROCHE_ARRET_URGENCE = 19;                       // contact vers la masse, fermé quand tout va bien
const int BROCHE_BOUTON = 18;                              // vers la masse, à tenir 3 s

enum Voie { PILE, DCDC, BATTERIE, TRACTION, BRAS_G, BRAS_D, NB_VOIES };
const uint8_t ADRESSES[NB_VOIES] = {0x40, 0x41, 0x44, 0x45, 0x42, 0x43};     // 0x42 : A0 sur SDA ; 0x43 : A0 sur SCL
const float SHUNTS[NB_VOIES] = {SHUNT_MOYEN, SHUNT_MOYEN, SHUNT_FORT, SHUNT_FORT, SHUNT_MOYEN, SHUNT_MOYEN};
const char* const NOMS[NB_VOIES] = {"pile", "DC-DC", "batterie", "traction", "bras gauche", "bras droit"};

bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = Wire.read();
  return true;
}

struct MesureDC { float volts = ABSENT, amperes = ABSENT, watts = ABSENT; };

/** Batterie : une mesure toutes les 2,2 ms, pour le hacheur. Les autres : moyenne de 4. */
MesureDC lireIna226(Voie v) {
  const uint16_t reglage = v == BATTERIE ? 0x4127 : 0x4327;
  MesureDC m;
  uint8_t c[2], s[2], b[2];
  if (!lireI2C(ADRESSES[v], 0x00, c, 2)) return m;
  if ((c[0] << 8 | c[1]) != reglage) {                     // module neuf ou rebranché
    Wire.beginTransmission(ADRESSES[v]);
    Wire.write(0x00);
    Wire.write(reglage >> 8);
    Wire.write(reglage & 0xFF);
    Wire.endTransmission();
    return m;
  }
  if (!lireI2C(ADRESSES[v], 0x01, s, 2) || !lireI2C(ADRESSES[v], 0x02, b, 2)) return m;
  m.volts = (b[0] << 8 | b[1]) * 1.25e-3f;
  m.amperes = (int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / SHUNTS[v];
  m.watts = m.volts * m.amperes;
  return m;
}

/** Tension aux bornes du capteur, avant le pont. */
float lireCapteur5V(int broche) {
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(broche);
  return mv / 8 * 1.5f / 1000;
}
/** Capteur 0,5-4,5 V pour 0-5 bar. Hors de la plage : fil coupé ou court-circuit. */
float lirePression() {
  const float v = lireCapteur5V(BROCHE_PRESSION);
  return v < 0.3f || v > 4.7f ? ABSENT : (v - 0.5f) / 4 * 5;
}
float lireMq8() {
  const float v = lireCapteur5V(BROCHE_MQ8);
  return v < 0.05f ? ABSENT : v;                           // capteur débranché : le pont tire vers 0
}

OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);
float lireSonde(int n) {
  if (SONDES[n][0] == 0) return ABSENT;
  const float t = bus18b20.getTempC(SONDES[n]);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}
