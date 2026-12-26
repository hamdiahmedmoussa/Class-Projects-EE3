/*
  TESTS DE LA BATTERIE DE SABLE (états, sécurités, régulation, énergie, wattmètre)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_sable.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_sable.cpp && ./test
*/
#include <cstdio>
#include "../firmware/batterie_sable/sable.h"
#include "../firmware/batterie_sable/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }
constexpr float C = 18350;

constexpr Entrees lire(const SableSimule& s) {
  Entrees e;
  for (int i = 0; i < 4; i++) e.t[i] = s.sable;
  e.t[4] = s.fil;
  e.t[5] = s.sortie;
  e.courantA = s.puissanceW / 29;
  return e;
}
/** Fait avancer le banc simulé, par pas de 10 s, jusqu'à l'état « fin » ou « max » heures. Renvoie les heures. */
constexpr float jusque(Banc& b, SableSimule& s, Etat fin, float max, float& filMax) {
  float h = 0;
  while (h < max && b.etat != fin) {
    avancer(s, b.chauffe, b.soufflante, 10, C);
    if (s.fil > filMax) filMax = s.fil;
    suivre(b, lire(s), 10);
    h += 10 / 3600.0f;
  }
  return h;
}

constexpr int testCycle() {
  Banc b;
  SableSimule s;
  float fil = 0;
  VERIFIE(charger(b, lire(s), 300, 300) == nullptr && b.etat == Etat::Charge);
  const float charge = jusque(b, s, Etat::Maintien, 12, fil);
  VERIFIE(b.etat == Etat::Maintien && proche(charge, 6.3, 0.7));      // docs/calculs.md : ≈ 6,3 h avec un circuit
  VERIFIE(fil <= FIL_PLAFOND + 1);
  VERIFIE(proche(stockeeWh(s.sable, 35, C), 1350, 20));               // ≈ 1,35 kWh
  jusque(b, s, Etat::Defaut, 1, fil);
  VERIFIE(b.etat == Etat::Maintien && proche(s.sable, 300, 5));
  couper(b, Etat::Refroidissement);
  jusque(b, s, Etat::Defaut, 12, fil);
  VERIFIE(b.etat == Etat::Refroidissement && proche(s.sable, 127, 4) && b.chauffe == 0);     // ≈ 127 °C après 12 h
  VERIFIE(restituer(b, lire(s), 90, 0) == nullptr);
  const float rendu = jusque(b, s, Etat::Attente, 20, fil);
  VERIFIE(b.etat == Etat::Attente && b.soufflante == 0 && rendu > 0.5f && s.sable < 110);
  return 0;
}
static_assert(testCycle() == 0);

constexpr int testDefauts() {
  for (int cas = 0; cas < 8; cas++) {
    Banc b;
    Entrees e;
    for (float& t : e.t) t = 200;
    e.courantA = 9;
    VERIFIE(charger(b, e, 250, 300) == nullptr);
    suivre(b, e, 1);
    VERIFIE(b.chauffe == 1);
    Raison attendue = Raison::Aucune;
    int fois = 1;
    if (cas == 0) { e.t[4] = 701; attendue = Raison::Fil; }
    if (cas == 1) { e.t[2] = 301; attendue = Raison::Sable; }
    if (cas == 2) { e.paroi = 71; attendue = Raison::Paroi; }
    if (cas == 3) { e.t[3] = ABSENT; attendue = Raison::Lecture; fois = 5; }
    if (cas == 4) { attendue = Raison::SansMontee; fois = 1800; }
    if (cas == 5) { e.t[0] = 260; attendue = Raison::RelaisColle; fois = 21; }              // consigne atteinte, mais 9 A passent encore
    if (cas == 6) { e.t[0] = ABSENT; attendue = Raison::Lecture; fois = 5; }
    if (cas == 7) { e.t[5] = ABSENT; attendue = Raison::Lecture; fois = 5; }
    for (int i = 0; i < fois - 1; i++) {
      suivre(b, e, 1);
      VERIFIE(b.etat != Etat::Defaut || cas == 4);
      if (cas == 6) VERIFIE(b.chauffe == 0);                          // jamais de chauffe à l'aveugle, même pendant 5 s
    }
    if (cas == 4) VERIFIE(b.etat == Etat::Defaut || b.chauffeS > 1700);
    suivre(b, e, 1);
    VERIFIE(b.etat == Etat::Defaut && b.raison == attendue && b.chauffe == 0 && !chauffeEnCours(b));
    VERIFIE(charger(b, e, 100, 300) != nullptr && restituer(b, e, 0, 50) != nullptr);
    if (cas != 4) VERIFIE(!reinitialiser(b, e));                      // la cause est encore là
    Entrees bon;
    VERIFIE(reinitialiser(b, bon) && b.etat == Etat::Attente && b.raison == Raison::Aucune);
  }
  // Fil trop chaud : la soufflante refroidit jusqu'à 600 °C, puis s'arrête.
  Banc b;
  Entrees e;
  e.t[4] = 720;
  suivre(b, e, 1);
  VERIFIE(b.etat == Etat::Defaut && b.soufflante == 40);
  e.t[4] = 650;
  suivre(b, e, 1);
  VERIFIE(b.soufflante == 40 && !reinitialiser(b, e));
  e.t[4] = 590;
  suivre(b, e, 1);
  VERIFIE(b.soufflante == 0 && reinitialiser(b, e));
  return 0;
}
static_assert(testDefauts() == 0);

constexpr int testAlertes() {
  Banc b;
  Entrees e;
  VERIFIE(charger(b, e, 100, 150) == nullptr);
  for (int i = 0; i < 12; i++) suivre(b, e, 1);                       // wattmètre muet : alarme, mais la chauffe continue
  VERIFIE(b.alerte == Alerte::WattmetreMuet && b.chauffe == 1);
  e.courantA = 0;
  for (int i = 0; i < 61; i++) suivre(b, e, 1);
  VERIFIE(b.alerte == Alerte::SansCourant && b.etat == Etat::Charge);
  // Pendant le refroidissement, un thermocouple perdu n'arrête pas l'enregistrement.
  couper(b, Etat::Refroidissement);
  e.t[1] = ABSENT;
  for (int i = 0; i < 10; i++) suivre(b, e, 1);
  VERIFIE(b.etat == Etat::Refroidissement && b.alerte == Alerte::Lecture);
  return 0;
}
static_assert(testAlertes() == 0);

constexpr int testCommandes() {
  Banc b;
  Entrees e;
  VERIFIE(charger(b, e, 151, 150) != nullptr && charger(b, e, 20, 150) != nullptr && charger(b, e, ABSENT, 150) != nullptr);
  e.paroi = ABSENT;
  VERIFIE(charger(b, e, 100, 150) != nullptr);
  e = Entrees{};
  e.utile[4] = false;
  VERIFIE(charger(b, e, 100, 150) != nullptr);                        // pas de chauffe sans surveiller le fil
  e = Entrees{};
  e.utile[1] = e.utile[2] = e.utile[3] = e.utile[5] = false;          // petite maquette : T1 et T5
  e.t[1] = e.t[2] = e.t[3] = e.t[5] = ABSENT;
  VERIFIE(charger(b, e, 100, 150) == nullptr);
  for (int i = 0; i < 20; i++) suivre(b, e, 1);
  VERIFIE(b.etat == Etat::Charge && proche(temperatureMoyenne(e), 30, 0.001));
  VERIFIE(restituer(b, Entrees{}, 0, 10) != nullptr && restituer(b, Entrees{}, 350, 0) != nullptr);
  VERIFIE(relaisFerme(1, 9999) && !relaisFerme(0, 0) && relaisFerme(0.3f, 12999) && !relaisFerme(0.3f, 13001));
  return 0;
}
static_assert(testCommandes() == 0);

constexpr int testMesures() {
  Entrees e;
  e.t[0] = 300; e.t[1] = 280; e.t[2] = 250;
  VERIFIE(proche(temperatureMoyenne(e), 266.5, 0.01));
  e.t[1] = ABSENT;
  VERIFIE(!mesure(temperatureMoyenne(e)));
  constexpr float D[4] = {0.2f, 0.4f, 0.7f, 0.8f}, RIEN[4] = {};
  VERIFIE(proche(debitAir(50, D), 0.4, 1e-6) && proche(debitAir(62.5f, D), 0.55, 1e-6) && proche(debitAir(100, D), 0.8, 1e-6) && proche(debitAir(12.5f, D), 0.1, 1e-6) && !mesure(debitAir(50, RIEN)));
  VERIFIE(proche(puissanceAir(0.76f, 35, 285), 220, 1));
  VERIFIE(thermocouple(0x64001900u) == 1600 && !mesure(thermocouple(0x01910001u)));
  // PZEM-017 : 29,50 V, 9,49 A, 279,9 W
  uint8_t r[17] = {1, 4, 12, 0x0B, 0x86, 0x03, 0xB5, 0x0A, 0xEF, 0, 0, 0, 5, 0, 0, 0, 0};
  const uint16_t crc = crcModbus(r, 15);
  r[15] = crc & 0xFF;
  r[16] = crc >> 8;
  const MesurePzem m = decoderPzem017(r, 17);
  VERIFIE(proche(m.volts, 29.5, 0.001) && proche(m.amperes, 9.49, 0.001) && proche(m.watts, 279.9, 0.01));
  r[4] ^= 1;
  VERIFIE(!mesure(decoderPzem017(r, 17).volts) && !mesure(decoderPzem017(r, 5).volts));
  constexpr uint8_t DEMANDE[] = {0x01, 0x04, 0x00, 0x00, 0x00, 0x01};
  VERIFIE(crcModbus(DEMANDE, 6) == 0xCA31);                           // trame Modbus classique « 01 04 00 00 00 01 31 CA »
  return 0;
}
static_assert(testMesures() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
