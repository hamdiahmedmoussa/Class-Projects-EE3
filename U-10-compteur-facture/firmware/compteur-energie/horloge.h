/*
  L'HEURE. Horloge DS3231 (I²C, GPIO 21 / 22), lue directement : aucune bibliothèque.
  Elle se règle depuis la page web (heure du téléphone), ou par internet s'il y en a.
  Tout est à l'heure de Djibouti (UTC + 3, pas de changement d'heure).
*/
#pragma once
#include <Wire.h>
#include <sys/time.h>
#include "facture.h"

const int64_t FUSEAU_S = 3 * 3600;
const uint8_t DS3231 = 0x68;

uint8_t versDcb(int v) { return v / 10 << 4 | v % 10; }
int depuisDcb(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

bool lireDs3231(uint8_t registre, uint8_t* d, uint8_t n) {
  Wire.beginTransmission(DS3231);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(DS3231, n) != n) return false;
  for (int i = 0; i < n; i++) d[i] = Wire.read();
  return true;
}
/** 0 si le module est absent, ou s'il s'est arrêté (pile vide) et n'a pas été remis à l'heure. */
int64_t lireModule() {
  uint8_t etat, r[7];
  if (!lireDs3231(0x0F, &etat, 1) || (etat & 0x80) || !lireDs3231(0, r, 7)) return 0;
  const int mois = depuisDcb(r[5] & 0x1F), jour = depuisDcb(r[4] & 0x3F);
  if (mois < 1 || mois > 12 || jour < 1 || jour > 31) return 0;
  const int64_t t = joursDepuis1970(2000 + depuisDcb(r[6]), mois, jour) * 86400LL + depuisDcb(r[2] & 0x3F) * 3600 + depuisDcb(r[1]) * 60 + depuisDcb(r[0]);
  return t >= HEURE_PLAUSIBLE ? t : 0;
}
int64_t lireHeure() {
  const int64_t module = lireModule();
  if (module) return module;
  const int64_t t = (int64_t)time(nullptr) + FUSEAU_S;     // sans module : l'heure de l'ESP32, perdue à chaque coupure
  return t >= HEURE_PLAUSIBLE ? t : 0;
}
void reglerHeure(int64_t t) {
  const Date d = dateDepuisJours(jourDe(t));
  const int s = (int)(t % 86400);
  Wire.beginTransmission(DS3231);
  Wire.write(0x00);
  for (int x : {s % 60, s / 60 % 60, s / 3600, 1, d.jour, d.mois, d.annee % 100}) Wire.write(versDcb(x));
  Wire.endTransmission();
  Wire.beginTransmission(DS3231);
  Wire.write(0x0F);                                        // efface l'indicateur « horloge arrêtée »
  Wire.write(0x00);
  Wire.endTransmission();
  const timeval tv = {.tv_sec = (time_t)(t - FUSEAU_S), .tv_usec = 0};
  settimeofday(&tv, nullptr);
}
String texteDate(long jour) {
  const Date d = dateDepuisJours(jour);
  char x[12];
  snprintf(x, sizeof(x), "%04d-%02d-%02d", d.annee, d.mois, d.jour);
  return x;
}
String texteHeure(int64_t t) {
  char x[10];
  const int s = (int)(t % 86400);
  snprintf(x, sizeof(x), "%02d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
  return x;
}
