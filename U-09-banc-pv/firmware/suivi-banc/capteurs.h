/*
  LES CAPTEURS I2C, lus directement (aucune bibliothèque à installer pour eux) :
    INA219 (tension et courant), BME280 (air), DS3231 (horloge gardée par une pile).
  Un capteur muet rend NAN : le reste du banc continue.
*/
#pragma once
#include <Wire.h>
#include <math.h>
#include <time.h>

inline bool ecrireRegistre(TwoWire& bus, uint8_t adresse, uint8_t reg, const uint8_t* v, size_t n) {
  bus.beginTransmission(adresse);
  bus.write(reg);
  bus.write(v, n);
  return bus.endTransmission() == 0;
}
inline bool lireRegistre(TwoWire& bus, uint8_t adresse, uint8_t reg, uint8_t* v, size_t n) {
  bus.beginTransmission(adresse);
  bus.write(reg);
  if (bus.endTransmission(false) != 0 || bus.requestFrom((int)adresse, (int)n) != (int)n) return false;
  for (size_t i = 0; i < n; i++) v[i] = bus.read();
  return true;
}

// ------------------------------------------------------------------ INA219
class Ina219 {
 public:
  Ina219(TwoWire& b, uint8_t a) : bus(b), adresse(a) {}
  /** 32 V, ±320 mV, moyenne de 16 mesures (≈ 17 ms), mesure en continu. */
  bool regler() {
    const uint8_t c[2] = {0x3E, 0x67};
    return ecrireRegistre(bus, adresse, 0x00, c, 2);
  }
  /** u : tension du côté de la source (V) ; i : courant (A). */
  bool lire(double& u, double& i, double shunt) {
    uint8_t s[2], b[2], c[2];
    u = i = NAN;
    if (!lireRegistre(bus, adresse, 0x00, c, 2)) return false;
    if (c[0] != 0x3E || c[1] != 0x67) { regler(); return false; }     // le module a redémarré : réglage perdu
    if (!lireRegistre(bus, adresse, 0x01, s, 2) || !lireRegistre(bus, adresse, 0x02, b, 2)) return false;
    const double vShunt = (int16_t)(s[0] << 8 | s[1]) * 10e-6;
    u = ((b[0] << 8 | b[1]) >> 3) * 0.004 + vShunt;
    i = vShunt / shunt;
    return true;
  }

 private:
  TwoWire& bus;
  uint8_t adresse;
};

// ------------------------------------------------------------------ BME280 (formules de la fiche technique Bosch)
class Bme280 {
 public:
  bool commencer(TwoWire& b) {
    bus = &b;
    uint8_t id = 0, c[26], h[7];
    pret = lireRegistre(b, 0x76, 0xD0, &id, 1) && id == 0x60 && lireRegistre(b, 0x76, 0x88, c, 26) && lireRegistre(b, 0x76, 0xE1, h, 7);
    if (!pret) return false;                                          // 0x58 = BMP280 : il ne mesure pas l'humidité
    t1 = c[0] | c[1] << 8;
    t2 = (int16_t)(c[2] | c[3] << 8);
    t3 = (int16_t)(c[4] | c[5] << 8);
    h1 = c[25];
    h2 = (int16_t)(h[0] | h[1] << 8);
    h3 = h[2];
    h4 = (int16_t)((int8_t)h[3] * 16 | (h[4] & 0x0F));
    h5 = (int16_t)((int8_t)h[5] * 16 | h[4] >> 4);
    h6 = (int8_t)h[6];
    return demander();
  }
  /** Lit la mesure demandée la fois d'avant, puis en demande une autre : aucune attente. */
  void lire(double& temperature, double& humidite) {
    temperature = humidite = NAN;
    if (!pret) { if (bus) commencer(*bus); return; }
    uint8_t d[5];
    if (!lireRegistre(*bus, 0x76, 0xFA, d, 5)) { pret = false; return; }
    const int32_t brutT = (int32_t)d[0] << 12 | d[1] << 4 | d[2] >> 4, brutH = d[3] << 8 | d[4];
    demander();
    if (brutT == 0x80000) return;                                     // pas encore de mesure
    const double a = (brutT / 16384.0 - t1 / 1024.0) * t2, b = brutT / 131072.0 - t1 / 8192.0;
    const double fin = a + b * b * t3;
    temperature = fin / 5120.0;
    double h = fin - 76800.0;
    h = (brutH - (h4 * 64.0 + h5 / 16384.0 * h)) * (h2 / 65536.0 * (1 + h6 / 67108864.0 * h * (1 + h3 / 67108864.0 * h)));
    h *= 1 - h1 * h / 524288.0;
    humidite = fmin(100, fmax(0, h));
  }

 private:
  TwoWire* bus = nullptr;
  bool pret = false;
  int32_t t1 = 0, t2 = 0, t3 = 0, h1 = 0, h2 = 0, h3 = 0, h4 = 0, h5 = 0, h6 = 0;
  /** Une seule mesure, puis le capteur se rendort : il ne se chauffe pas lui-même. */
  bool demander() {
    const uint8_t hum = 1, mesure = 1 << 5 | 1;
    return ecrireRegistre(*bus, 0x76, 0xF2, &hum, 1) && ecrireRegistre(*bus, 0x76, 0xF4, &mesure, 1);
  }
};

// ------------------------------------------------------------------ DS3231 (en heure universelle)
inline uint8_t deBcd(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }
inline uint8_t enBcd(uint8_t v) { return v / 10 << 4 | v % 10; }

/** Secondes depuis 1970, ou 0 si l'horloge est absente ou si sa pile a été coupée. */
inline time_t lireHorloge(TwoWire& bus) {
  uint8_t d[7], statut;
  if (!lireRegistre(bus, 0x68, 0x0F, &statut, 1) || (statut & 0x80) || !lireRegistre(bus, 0x68, 0x00, d, 7)) return 0;
  const int mois = deBcd(d[5] & 0x1F), an = 2000 + deBcd(d[6]);
  // Jours depuis le 1er janvier 1970 (l'année commence en mars : le 29 février tombe à la fin).
  const int a = mois <= 2 ? an - 1 : an, m = (mois + 9) % 12;
  const long jours = 365L * a + a / 4 - a / 100 + a / 400 + (m * 306 + 5) / 10 + deBcd(d[4]) - 1 - 719468L;
  const time_t t = (time_t)jours * 86400 + deBcd(d[2] & 0x3F) * 3600 + deBcd(d[1]) * 60 + deBcd(d[0]);
  return t > 1767225600 ? t : 0;                                      // avant 2026 : absurde
}
inline bool reglerHorloge(TwoWire& bus, time_t t) {
  struct tm h;
  gmtime_r(&t, &h);
  const uint8_t d[7] = {enBcd(h.tm_sec), enBcd(h.tm_min), enBcd(h.tm_hour), (uint8_t)(h.tm_wday + 1), enBcd(h.tm_mday), enBcd(h.tm_mon + 1), enBcd(h.tm_year - 100)};
  const uint8_t statut = 0;                                           // efface « l'horloge s'est arrêtée »
  return ecrireRegistre(bus, 0x68, 0x00, d, 7) && ecrireRegistre(bus, 0x68, 0x0F, &statut, 1);
}
