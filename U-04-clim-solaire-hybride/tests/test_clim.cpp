/*
  TESTS DE LA CLIM SOLAIRE (machine à états, batterie, glace, PZEM, bilan, deux journées simulées)
  Durée : une à deux minutes.
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=8000000000 tests/test_clim.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=8000000000 -o test tests/test_clim.cpp && ./test
*/
#include <cstdio>
#include "../firmware/clim_maquette/froid.h"
#include "../firmware/clim_maquette/energie.h"
#include "../firmware/clim_maquette/indicateurs.h"
#include "../firmware/clim_maquette/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr EntreesFroid normal(int heure, float pSolaire, float soc) {
  EntreesFroid e;
  e.heure = heure;
  e.tPiece = 25;
  e.tBac = 0;
  e.tBatterie = 35;
  e.tBoitier = 40;
  e.energieValide = true;
  e.pSolaire = pSolaire;
  e.soc = soc;
  e.tensionBus = 13.2f;
  return e;
}
constexpr void repeter(Froid& f, const EntreesFroid& e, int n) { for (int i = 0; i < n; i++) etapeFroid(f, e); }

constexpr int testJournee() {
  Froid f;
  repeter(f, normal(7, 100, 90), 1000);
  VERIFIE(f.mode == Mode::Nuit && !f.compresseur && !f.pompe && f.reseauAutorise);
  repeter(f, normal(8, 100, 70), 1);
  VERIFIE(f.mode == Mode::ChargeSolaire && f.compresseur && !f.reseauAutorise);
  repeter(f, normal(12, 120, 70), 1);
  VERIFIE(f.mode == Mode::PreRefroidissement);
  EntreesFroid e = normal(13, 120, 70);
  e.tPiece = 23.4f;
  repeter(f, e, 1);
  VERIFIE(f.pompe);                                                   // on vise 23 °C
  repeter(f, normal(15, 120, 70), 1);
  VERIFIE(f.mode == Mode::ChargeSolaire);
  repeter(f, normal(16, 100, 70), 1);
  VERIFIE(f.mode == Mode::Restitution);
  repeter(f, normal(17, 100, 70), 400);
  VERIFIE(f.compresseur && !f.reseauAutorise);                        // avec le soleil qui reste
  repeter(f, normal(18, 100, 70), 301);
  VERIFIE(!f.compresseur);                                            // jamais après 18 h
  e = normal(19, 0, 40);
  e.tPiece = 28.5f;
  e.tBac = 9;
  repeter(f, e, 1000);
  VERIFIE(f.mode == Mode::Restitution && f.pompe);                    // le bac est encore utile
  e.tBac = 10.5f;
  repeter(f, e, 60);
  VERIFIE(f.mode == Mode::AppointReseau && f.reseauAutorise);
  repeter(f, e, 1);
  VERIFIE(f.compresseur);
  e.tBac = 4;
  repeter(f, e, 301);
  VERIFIE(!f.compresseur);                                            // clim directe : jamais sous 4 °C, donc pas de glace
  repeter(f, normal(21, 0, 40), 1);
  VERIFIE(f.mode == Mode::Nuit);
  return 0;
}
static_assert(testJournee() == 0);

constexpr int testNuages() {
  Froid f;
  repeter(f, normal(10, 100, 55), 400);
  VERIFIE(f.mode == Mode::ChargeSolaire && f.compresseur);
  repeter(f, normal(10, 5, 45), 20 * 60);
  VERIFIE(f.mode == Mode::ChargeSolaire && f.compresseur);            // nuage de 20 min : on continue sur la batterie
  repeter(f, normal(10, 5, 40), 10 * 60);
  VERIFIE(f.mode == Mode::Restitution && !f.compresseur);
  repeter(f, normal(11, 100, 40), 300);
  VERIFIE(f.mode == Mode::ChargeSolaire);                             // le soleil est revenu
  // Journée sans soleil : on n'attend pas toute la journée en mode NUIT.
  Froid g;
  repeter(g, normal(9, 5, 40), 1000);
  VERIFIE(g.mode == Mode::Nuit);
  repeter(g, normal(10, 5, 40), 1);
  VERIFIE(g.mode == Mode::Restitution);
  return 0;
}
static_assert(testNuages() == 0);

constexpr int testDelestage() {
  Froid f;
  repeter(f, normal(9, 100, 70), 400);
  VERIFIE(f.compresseur && !f.reseauAutorise);
  repeter(f, normal(9, 30, 14), 1);
  VERIFIE(!f.compresseur && f.reseauAutorise);                        // compresseur arrêté tout de suite, puis réseau autorisé
  repeter(f, normal(9, 100, 25), 1000);
  VERIFIE(!f.compresseur);                                            // hystérésis : attendre 30 %
  repeter(f, normal(9, 100, 31), 1);
  VERIFIE(f.compresseur && !f.reseauAutorise);
  // Relais collé : le réseau fournit alors qu'il est interdit → plus de glace.
  EntreesFroid e = normal(9, 100, 70);
  e.iReseau = 0.5f;
  repeter(f, e, 29);
  VERIFIE(f.compresseur);
  repeter(f, e, 1);
  VERIFIE(!f.compresseur && reseauColle(f));
  return 0;
}
static_assert(testDelestage() == 0);

constexpr int testDefauts() {
  Froid f;
  repeter(f, normal(9, 100, 70), 400);
  EntreesFroid e = normal(9, 100, 70);
  e.tPiece = ABSENT;
  repeter(f, e, 1);
  VERIFIE(f.mode == Mode::Defaut && f.defaut == Defaut::CapteurPiece && !f.compresseur && !f.pompe && f.reseauAutorise);
  repeter(f, normal(9, 100, 70), 299);
  VERIFIE(f.mode == Mode::Defaut);
  repeter(f, normal(9, 100, 70), 2);
  VERIFIE(f.mode == Mode::ChargeSolaire);

  e = normal(9, 100, 70);
  e.tBatterie = 51;
  VERIFIE(chercherDefaut(e) == Defaut::BatterieChaude);
  e = normal(9, 100, 70);
  e.tBoitier = 61;
  VERIFIE(chercherDefaut(e) == Defaut::BoitierChaud);
  VERIFIE(chercherDefaut(normal(-1, 100, 70)) == Defaut::Horloge);

  e = normal(9, 100, 70);
  e.choix = Choix::Arret;
  repeter(f, e, 1);
  VERIFIE(f.mode == Mode::Arret && !f.compresseur && !f.pompe && f.reseauAutorise);
  return 0;
}
static_assert(testDefauts() == 0);

constexpr int testReference() {
  Froid f;
  EntreesFroid e = normal(8, 0, 50);
  e.choix = Choix::Reference;
  e.tBac = 7;
  repeter(f, e, 400);
  VERIFIE(f.mode == Mode::Reference && !f.compresseur);               // la référence commence à 9 h
  e.heure = 9;
  repeter(f, e, 1);
  VERIFIE(f.compresseur && f.reseauAutorise);
  e.tBac = 3.9f;
  repeter(f, e, 300);
  VERIFIE(!f.compresseur);
  return 0;
}
static_assert(testReference() == 0);

constexpr int testBatterie() {
  Batterie b;
  for (int i = 0; i < 3600; i++) compterCharge(b, 4, 13.4f, 1);       // 4 A pendant 1 h = 4 Ah = 20 %
  VERIFIE(proche(b.soc, 70, 0.1));
  for (int i = 0; i < 59; i++) compterCharge(b, 0.5f, 14.2f, 1);
  VERIFIE(b.soc < 71);
  compterCharge(b, 0.5f, 14.2f, 1);
  VERIFIE(b.soc == 100);
  compterCharge(b, -1, 12.3f, 1);                                     // tension très basse : le comptage s'était trompé
  VERIFIE(b.soc == 10);
  return 0;
}
static_assert(testBatterie() == 0);

constexpr int testPzem() {
  VERIFIE(crcModbus((const uint8_t[]){0xF8, 0x04, 0x00, 0x00, 0x00, 0x0A}, 6) == 0x6464);
  // 230,2 V ; 0,350 A ; 80,5 W ; 65 546 Wh (dépasse 16 bits exprès)
  uint8_t r[25] = {0xF8, 4, 20, 0x08, 0xFE, 0x01, 0x5E, 0, 0, 0x03, 0x25, 0, 0, 0x00, 0x0A, 0x00, 0x01, 0x01, 0xF4, 0x00, 0x63, 0, 0, 0, 0};
  const uint16_t crc = crcModbus(r, 23);
  r[23] = crc & 0xFF;
  r[24] = crc >> 8;
  const MesurePzem m = decoderPzem(r, 25);
  VERIFIE(m.ok && proche(m.volts, 230.2, 0.01) && proche(m.watts, 80.5, 0.01) && m.wh == 65546);
  r[4] ^= 1;
  VERIFIE(!decoderPzem(r, 25).ok);                                    // un octet abîmé est refusé
  VERIFIE(!decoderPzem(r, 7).ok);
  return 0;
}
static_assert(testPzem() == 0);

constexpr int testBilan() {
  Bilan b;
  VERIFIE(!present(partSolaire(b)) && !present(kwhParDegreHeure(b)) && !present(economieFdj(b, 0)));
  Instant i;
  i.heure = 13;
  i.pSolaire = 60;
  i.pReseau = 10;
  i.pCharges = 50;
  i.tPiece = 23;
  i.tExt = 38;
  i.soc = 80;
  for (int k = 0; k < 3600; k++) {
    if (k == 3599) i.soc = 78;
    ajouterInstant(b, i, 1);
  }
  VERIFIE(proche(partSolaire(b), 80, 0.01));
  VERIFIE(proche(partSolaireCorrigee(b), 80 - 100 * 5.12 / 50, 0.05));   // 2 % de batterie = 5,12 Wh pas remis
  VERIFIE(proche(b.degresHeures, 13, 0.01));
  VERIFIE(pourcent(b.confortS, b.confortPossibleS) == 100 && pourcent(b.preS, b.prePossibleS) == 100);
  b.acheteWh = 130;
  VERIFIE(proche(kwhParDegreHeure(b), 0.01, 0.0001));
  VERIFIE(proche(economieFdj(b, 0.03), 0.26 * 49.8, 0.1));
  return 0;
}
static_assert(testBilan() == 0);

struct Resultat {
  int erreur = 0;
  Bilan bilan;
  float glace16h = 0, glaceEstimee16h = 0;
  bool vuAppoint = false, vuPre = false;
  uint32_t soirFraisS = 0;             // de 18 h à 21 h, pièce ≤ 27 °C et compresseur arrêté
};

/** Une journée de 7 h à 21 h, seconde par seconde (la nuit, tout est arrêté). */
constexpr Resultat simuler(bool gris) {
  Resultat r;
  Simulation s;
  s.nuage = gris;
  Froid f;
  Glace g;
  uint32_t dernierArret = 0;
  for (uint32_t t = 7 * 3600; t < 21 * 3600; t++) {
    const float heure = t / 3600.0f;
    const bool avant = f.compresseur;
    etapeFroid(f, mesurerSimulation(s, heure, Choix::Automatique));
    avancerSimulation(s, f, heure, 1);
    estimerGlace(g, (float)s.tBac, (float)s.tExt, f.compresseur ? 50 : 0,
                 f.pompe ? 3 * (float)(s.tPiece - s.tBac) + 8 : 0, 1);

    // LES RÈGLES QUI NE DOIVENT JAMAIS ÊTRE VIOLÉES
    if (f.compresseur && s.tBac < 3 && s.pReseau > 0) r.erreur = 1;          // glace avec le réseau
    if (f.compresseur && modeSolaire(f.mode) && f.reseauAutorise) r.erreur = 2;
    if (f.compresseur && !avant && dernierArret && t - dernierArret < 300) r.erreur = 3;   // court-cycle
    if (!f.compresseur && avant) dernierArret = t;
    if (f.mode == Mode::Defaut) r.erreur = 4;

    Instant i;
    i.heure = (int)heure;
    i.pSolaire = s.pSolaire;
    i.pReseau = s.pReseau;
    i.pCharges = s.pCharges;
    i.tPiece = (float)s.tPiece;
    i.tExt = (float)s.tExt;
    i.soc = (float)s.soc;
    i.compresseur = f.compresseur;
    i.demarrage = f.compresseur && !avant;
    ajouterInstant(r.bilan, i, 1);
    if (t == 16 * 3600) {
      r.glace16h = (float)s.glaceKg;
      r.glaceEstimee16h = g.kg;
    }
    if (heure >= 18 && s.tPiece <= 27 && !f.compresseur) r.soirFraisS++;
    if (f.mode == Mode::AppointReseau) r.vuAppoint = true;
    if (f.mode == Mode::PreRefroidissement) r.vuPre = true;
  }
  return r;
}

constexpr int testJourneeSolaire() {
  const Resultat r = simuler(false);
  VERIFIE(r.erreur == 0);
  VERIFIE(r.vuPre && !r.vuAppoint);
  VERIFIE(r.glace16h > 1.0f);
  VERIFIE(proche(r.glace16h, r.glaceEstimee16h, 0.5));
  VERIFIE(partSolaire(r.bilan) > 95);
  VERIFIE(pourcent(r.bilan.confortS, r.bilan.confortPossibleS) > 90);
  VERIFIE(r.soirFraisS > 10000);                                      // presque 3 h
  return 0;
}
static_assert(testJourneeSolaire() == 0);

constexpr int testJourneeGrise() {
  const Resultat r = simuler(true);
  VERIFIE(r.erreur == 0);
  VERIFIE(r.vuAppoint && r.bilan.reseauWh > 100);                     // le réseau prend le relais
  VERIFIE(r.glace16h < 0.2f);
  VERIFIE(pourcent(r.bilan.confortS, r.bilan.confortPossibleS) > 60);
  return 0;
}
static_assert(testJourneeGrise() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
