/*
  TESTS : puissance réelle, sauts, appareils, dates, tarif, prévision, alertes, une journée simulée.
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_facture.cpp
    ou, avec un g++ d'ordinateur : g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_facture.cpp && ./test
*/
#include <cstdio>
#include "../firmware/compteur-energie/mesure.h"
#include "../firmware/compteur-energie/facture.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

// ---------- Puissance réelle ----------
/** 10 périodes, lectures alternées toutes les 100 µs : courant puis tension. dephasage en radians (courant en retard). */
struct Signal { float u[1000], i[1000]; };
constexpr Signal signal(double dephasage) {
  Signal s{};
  for (int k = 0; k < 1000; k++) {
    const double w = 2 * 3.14159265358979 * 50;
    s.i[k] = (float)(1.65 + 0.5 * __builtin_sin(w * (k * 200e-6) - dephasage));
    s.u[k] = (float)(1.60 + 0.7 * __builtin_sin(w * (k * 200e-6 + 100e-6)));
  }
  return s;
}
constexpr int testPuissance() {
  // Appareil résistif : P = U × I, facteur 1.
  Signal s = signal(0);
  const double u = valeurEfficace(s.u, 1000), i = valeurEfficace(s.i, 1000);
  VERIFIE(proche(u, 0.7 / 1.41421, 1e-4) && proche(i, 0.5 / 1.41421, 1e-4));
  VERIFIE(proche(puissanceActive(s.u, s.i, 1000) / (u * i), 1, 0.001));
  // Courant en retard de 60° : facteur 0,5 ; de 30° : 0,866.
  s = signal(1.047198);
  VERIFIE(proche(puissanceActive(s.u, s.i, 1000) / (u * i), 0.5, 0.002));
  VERIFIE(!proche(puissanceActive(s.u, s.i, 1000, 0) / (u * i), 0.5, 0.02));       // sans la correction, l'erreur se voit
  // Adaptateur qui décale de 300 µs : on se rattrape avec le retard (0,5 - 1,5 = -1).
  VERIFIE(proche(puissanceActive(s.u, s.i, 1000, -1) / (u * i), __builtin_cos(1.047198 + 2 * 3.14159265 * 50 * 300e-6), 0.002));
  VERIFIE(puissanceActive(s.u, s.i, 0) == 0);

  Secteur x = completer(220, 5, 880, true);
  VERIFIE(proche(x.facteur, 0.8, 1e-9) && proche(x.reactive, 660, 1e-6) && x.tensionMesuree && !x.pinceInversee);
  x = completer(220, 5, -880, true);                                               // pince à l'envers
  VERIFIE(x.active == 880 && x.pinceInversee);
  x = completer(220, 5, 1200, true);                                               // erreur de mesure : P ne dépasse pas S
  VERIFIE(x.active == 1100 && x.reactive == 0);
  x = completer(220, 0, 0, true);
  VERIFIE(x.active == 0 && x.facteur == 1);
  return 0;
}
static_assert(testPuissance() == 0);

// ---------- Sauts ----------
constexpr int testSauts() {
  Detecteur d;
  Saut s;
  for (int i = 0; i < 10; i++) VERIFIE(!suivre(d, 100, 20, 60, s));                 // l'allumage du boîtier n'est pas un saut
  VERIFIE(!suivre(d, 3700, 700, 60, s) && !suivre(d, 3700, 700, 60, s));            // pic de démarrage de 2 s
  VERIFIE(!suivre(d, 1300, 720, 60, s) && !suivre(d, 1305, 720, 60, s));
  VERIFIE(suivre(d, 1295, 720, 60, s) && proche(s.dp, 1200, 1) && proche(s.dq, 700, 1));
  VERIFIE(!suivre(d, 1300, 720, 60, s));                                            // un seul saut
  for (int i = 0; i < 300; i++) VERIFIE(!suivre(d, 1300 + i * 0.1f, 720, 60, s));    // dérive lente : pas de saut
  suivre(d, 130, 20, 60, s);
  suivre(d, 130, 20, 60, s);
  VERIFIE(suivre(d, 130, 20, 60, s) && proche(s.dp, -1199, 5));
  for (int i = 0; i < 20; i++) VERIFIE(!suivre(d, 130 + (i % 2) * 40, 20, 60, s));   // 40 W : trop petit
  for (int i = 0; i < 200; i++) VERIFIE(!suivre(d, 500 + (i % 3) * 200, 20, 60, s)); // toujours instable : on ne conclut rien
  return 0;
}
static_assert(testSauts() == 0);

// ---------- Appareils ----------
constexpr Appareils foyer() {
  Appareils l;
  ajouterAppareil(l, "Clim", CLIM_W, 700);
  ajouterAppareil(l, "Chauffe-eau", CHAUFFE_EAU_W, 0);
  ajouterAppareil(l, "Frigo", FRIGO_W, 90);
  return l;
}
constexpr int testAppareils() {
  Appareils l = foyer();
  VERIFIE(attribuer(l, {-1200, -700}, true) == -1);                                 // rien d'allumé : rien à éteindre
  VERIFIE(attribuer(l, {1250, 680}, true) == 0 && l.liste[0].allume);
  VERIFIE(attribuer(l, {1250, 680}, true) == -1);                                   // déjà allumée
  VERIFIE(attribuer(l, {1390, 0}, true) == 1);
  VERIFIE(attribuer(l, {700, 0}, true) == -1);                                      // fer à repasser inconnu
  VERIFIE(attribuer(l, {-1180, -710}, true) == 0 && !l.liste[0].allume);
  // Clim et réfrigérateur dans les mêmes 3 secondes : ensemble, puis l'un s'allume quand l'autre s'éteint.
  Appareils e = foyer();
  int second = -1;
  VERIFIE(attribuer(e, {1325, 795}, true, &second) == 0 && second == 2 && e.liste[0].allume && e.liste[2].allume && !e.liste[1].allume);
  VERIFIE(attribuer(e, {-1200, -700}, true, &second) == 0 && second == -1);
  VERIFIE(attribuer(e, {1080, 610}, true, &second) == 0 && e.liste[0].allume);      // clim seule, un peu faible : 10 % d'écart
  VERIFIE(attribuer(e, {300, -700}, true, &second) == 1 && second == 0 && e.liste[1].allume && !e.liste[0].allume);
  VERIFIE(attribuer(e, {500, 300}, true, &second) == -1 && second == -1);
  // Deux appareils de même puissance : seule la tension mesurée (ΔQ) les sépare.
  Appareils m;
  ajouterAppareil(m, "Fer", 1210, 0);
  ajouterAppareil(m, "Clim", 1200, 700);
  VERIFIE(attribuer(m, {1208, 690}, false) == 0);
  m = Appareils{};
  ajouterAppareil(m, "Fer", 1210, 0);
  ajouterAppareil(m, "Clim", 1200, 700);
  VERIFIE(attribuer(m, {1208, 690}, true) == 1);

  // Énergie : clim 1 h à 1200 W ; jamais plus que la mesure.
  l = foyer();
  attribuer(l, {1200, 700}, true);
  for (int i = 0; i < 3600; i++) compterAppareils(l, 1260, 1);
  VERIFIE(proche(l.liste[0].kwhJour, 1.2, 0.001) && l.liste[0].allumeS == 3600 && l.liste[1].kwhJour == 0);
  compterAppareils(l, 600, 3600);
  VERIFIE(proche(l.liste[0].kwhJour, 1.8, 0.001));
  // Extinction manquée : corrigée après 10 s, et c'est le bon appareil qu'on éteint.
  l = foyer();
  attribuer(l, {1200, 700}, true);
  attribuer(l, {1500, 0}, true);
  for (int i = 0; i < 9; i++) compterAppareils(l, 1560, 1);
  VERIFIE(l.liste[0].allume && l.liste[1].allume);
  compterAppareils(l, 1560, 1);
  VERIFIE(!l.liste[0].allume && l.liste[1].allume);

  // Apprentissage : 3 allumages semblables ; un intrus fait recommencer.
  Apprentissage a;
  VERIFIE(!apprendre(a, {1000, 0}));                                                // pas demandé
  nettoyerNom("Bouilloire", a.nom);
  VERIFIE(!apprendre(a, {2000, 5}) && !apprendre(a, {-2000, -5}) && !apprendre(a, {120, 90}));
  VERIFIE(!apprendre(a, {2000, 0}) && !apprendre(a, {2040, 6}) && apprendre(a, {1960, 0}));
  VERIFIE(proche(a.dp, 2000, 0.1) && proche(a.dq, 2, 0.1));
  Appareils p;
  const char* const noms[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"};
  for (const char* n : noms) VERIFIE(ajouterAppareil(p, n, 100, 0));
  VERIFIE(!ajouterAppareil(p, "k", 100, 0));                                        // 10 au maximum
  VERIFIE(ajouterAppareil(p, "c", 200, 0) && p.liste[2].dp == 200);                 // même nom : mis à jour
  VERIFIE(!ajouterAppareil(l, "", 100, 0));

  char nom[TAILLE_NOM] = {};
  nettoyerNom("Cli\"m;<b>\n", nom);
  VERIFIE(memeNom(nom, "Climb"));
  nettoyerNom("aaaaaaaaaaaaaaaaaaaaaaé", nom);                                      // 22 + « é » sur 2 octets : 24, trop long
  VERIFIE(memeNom(nom, "aaaaaaaaaaaaaaaaaaaaaa"));
  nettoyerNom("aaaaaaaaaaaaaaaaaaaaaé", nom);                                       // 21 + 2 = 23 : juste la place
  VERIFIE(memeNom(nom, "aaaaaaaaaaaaaaaaaaaaaé"));
  return 0;
}
static_assert(testAppareils() == 0);

// ---------- Dates et tarif ----------
constexpr int testDates() {
  VERIFIE(joursDepuis1970(1970, 1, 1) == 0 && joursDepuis1970(2026, 12, 26) == 20813);
  for (long j = 20000; j < 23000; j++) {
    const Date d = dateDepuisJours(j);
    VERIFIE(joursDepuis1970(d.annee, d.mois, d.jour) == j);
  }
  const long j = joursDepuis1970(2027, 1, 10);
  VERIFIE(debutCycle(j, 15) == joursDepuis1970(2026, 12, 15) && finCycle(j, 15) == joursDepuis1970(2027, 1, 15));
  VERIFIE(debutCycle(j, 10) == j && finCycle(j, 10) == joursDepuis1970(2027, 2, 10));
  VERIFIE(finCycle(joursDepuis1970(2028, 2, 28), 28) == joursDepuis1970(2028, 3, 28));
  VERIFIE(finCycle(joursDepuis1970(2027, 2, 1), 1) == joursDepuis1970(2027, 3, 1));
  return 0;
}
static_assert(testDates() == 0);

constexpr int testTarif() {
  Grille g;
  VERIFIE(grilleValide(g) && proche(montant(510, g), 25500, 0.01) && montant(0, g) == 0);
  // Tranches : 100 kWh à 30, les 200 suivants à 50, le reste à 60 ; abonnement 1000 ; taxe 10 %.
  g.jusqua[0] = 100;
  g.prix[0] = 30;
  g.jusqua[1] = 300;
  g.prix[1] = 50;
  g.prix[2] = 60;
  g.abonnement = 1000;
  g.taxePourcent = 10;
  VERIFIE(grilleValide(g));
  VERIFIE(proche(montant(50, g), 2750, 0.01) && proche(montant(100, g), 4400, 0.01));
  VERIFIE(proche(montant(300, g), 15400, 0.01) && proche(montant(400, g), 22000, 0.01));
  VERIFIE(proche(montant(0, g), 1100, 0.01));
  g.jusqua[1] = 90;                                                                 // limites qui descendent
  VERIFIE(!grilleValide(g));
  g = Grille{};
  g.jusqua[0] = 100;                                                                // 2e tranche sans prix
  VERIFIE(!grilleValide(g));
  g = Grille{};
  g.prix[0] = __builtin_nanf("");
  VERIFIE(!grilleValide(g));
  return 0;
}
static_assert(testTarif() == 0);

// ---------- Compteurs et prévision ----------
constexpr int testCompteurs() {
  Compteurs c;
  Grille g;
  const int64_t minuit = joursDepuis1970(2026, 12, 3) * 86400LL;
  VERIFIE(!suivreDate(c, 0, 1).jour && !prevoirFacture(c, 0, 1, g).ok);             // pas d'heure
  ajouterEnergie(c, 1, 600);
  VERIFIE(!suivreDate(c, minuit + 43200, 1).jour && c.dateJour == jourDe(minuit) && c.cycle == 1);
  VERIFIE(!prevoirFacture(c, minuit + 43200, 1, g).ok);                             // 10 min de mesures : trop peu
  ajouterEnergie(c, 5, 3000);
  Prevision p = prevoirFacture(c, minuit + 43200, 1, g);                            // 6 kWh en 1 h → 144 par jour, 28,5 jours
  VERIFIE(p.ok && p.provisoire && proche(p.joursRestants, 28.5, 1e-6) && proche(p.kwh, 6 + 144 * 28.5, 0.01));

  Fin f = suivreDate(c, minuit + 86400, 1);
  VERIFIE(f.jour && !f.cycle && f.kwhJour == 6 && f.date == jourDe(minuit) && c.nbJours == 0 && c.jour == 0 && c.cycle == 6);
  for (int i = 0; i < 9; i++) {                                                     // du 4 au 12 décembre, 10 + i kWh par jour
    ajouterEnergie(c, 10 + i, 86400);
    VERIFIE(suivreDate(c, minuit + (i + 2) * 86400LL, 1).jour);
  }
  VERIFIE(c.nbJours == 7 && c.jours[0] == 18 && c.jours[6] == 12 && proche(moyenneJours(c), 15, 1e-6));
  p = prevoirFacture(c, minuit + 10 * 86400LL, 1, g);                               // 13 décembre à 0 h : 19 jours restent
  VERIFIE(p.ok && !p.provisoire && proche(p.kwh, 6 + 126 + 15 * 19, 0.01) && proche(p.facture, p.kwh * 50, 0.01));

  // Exemple du dossier : 330 kWh au 20e jour, 126 kWh sur 7 jours, 10 jours restants → 510 kWh, 25 500 FDJ.
  Compteurs e;
  e.cycle = 330;
  e.nbJours = 7;
  for (float& x : e.jours) x = 18;
  p = prevoirFacture(e, joursDepuis1970(2027, 4, 21) * 86400LL, 1, g);
  VERIFIE(proche(p.kwh, 510, 0.01) && proche(p.facture, 25500, 0.5));

  // Horloge reculée : rien n'est effacé, la journée n'est plus « complète ».
  const double cycle = c.cycle;
  ajouterEnergie(c, 2, 100);
  f = suivreDate(c, minuit + 5 * 86400LL, 1);
  VERIFIE(!f.jour && !f.cycle && c.cycle == cycle + 2 && c.jour == 2 && !c.complet);
  // Débranché 3 jours : le jour de la reprise ne compte pas dans la moyenne.
  c.complet = true;
  f = suivreDate(c, minuit + 9 * 86400LL, 1);
  VERIFIE(f.jour && !c.complet);
  // Changement de cycle : les prévisions notées sont rendues, puis tout repart de zéro.
  noterPrevision(c, (c.dateCycle + 19) * 86400LL, {true, false, 500, 24000, 10});
  noterPrevision(c, (c.dateCycle + 19) * 86400LL + 60, {true, false, 500, 99999, 10});
  VERIFIE(c.prevu[0] == 0 && c.prevu[1] == 24000);
  f = suivreDate(c, joursDepuis1970(2027, 1, 1) * 86400LL, 1);
  VERIFIE(f.cycle && f.kwhCycle > 100 && c.cycle == 0 && f.prevu[1] == 24000 && c.prevu[1] == 0 && c.total > 100);
  VERIFIE(f.cycleDebut == joursDepuis1970(2026, 12, 1) && f.cycleFin == joursDepuis1970(2027, 1, 1));
  return 0;
}
static_assert(testCompteurs() == 0);

constexpr int testAlertes() {
  Surveillance s;
  Compteurs c;
  Appareils l = foyer();
  VERIFIE(verifierAlertes(s, c, l, 5000, 0, true, 1) == 0 && verifierAlertes(s, c, l, 100, 0, false, 1) == HORLOGE);
  for (int i = 0; i < 59; i++) VERIFIE(verifierAlertes(s, c, l, 5000, 4000, true, 1) == 0);
  VERIFIE(verifierAlertes(s, c, l, 5000, 4000, true, 1) == PUISSANCE);
  VERIFIE(verifierAlertes(s, c, l, 100, 4000, true, 1) == 0);
  l.liste[1].dureeMaxMin = 180;
  attribuer(l, {1500, 0}, true);
  for (int i = 0; i < 180; i++) compterAppareils(l, 1560, 60);
  VERIFIE(verifierAlertes(s, c, l, 100, 0, true, 1) == 0);
  compterAppareils(l, 1560, 60);
  VERIFIE(verifierAlertes(s, c, l, 100, 0, true, 1) == APPAREIL_LONG);
  attribuer(l, {-1500, 0}, true);
  c.nbJours = 3;
  c.jours[0] = c.jours[1] = c.jours[2] = 10;
  c.jour = 14.9;
  VERIFIE(verifierAlertes(s, c, l, 100, 0, true, 1) == 0);
  c.jour = 15.1;
  VERIFIE(verifierAlertes(s, c, l, 100, 0, true, 1) == JOUR_ANORMAL);
  return 0;
}
static_assert(testAlertes() == 0);

// ---------- De 5 h à 15 h, seconde par seconde ----------
constexpr int testJournee(bool avecQ) {
  Appareils l = foyer();
  Detecteur d;
  Compteurs c;
  double vrai[3] = {};
  int reels = 0, inconnus = 0, reconnus = 0;
  const int64_t depart = joursDepuis1970(2026, 7, 1) * 86400LL + 5 * 3600 + 300;
  Maison avant = simulerMaison(depart);
  for (int64_t t = depart; t < depart + 10 * 3600; t++) {
    const Maison m = simulerMaison(t);
    reels += (m.clim != avant.clim) + (m.chauffeEau != avant.chauffeEau) + (m.frigo != avant.frigo);
    avant = m;
    vrai[0] += m.clim ? CLIM_W / 3.6e6 : 0;
    vrai[1] += m.chauffeEau ? CHAUFFE_EAU_W / 3.6e6 : 0;
    vrai[2] += m.frigo ? FRIGO_W / 3.6e6 : 0;
    Saut s;
    if (suivre(d, m.p, avecQ ? m.q : 0, 60, s)) (attribuer(l, s, avecQ) >= 0 ? reconnus : inconnus)++;
    compterAppareils(l, m.p, 1);
    ajouterEnergie(c, energieKWh(m.p, 1), 1);
  }
  VERIFIE(reels > 30 && reconnus >= reels * 9 / 10 && inconnus <= 2);               // objectif du dossier : 80 %
  for (int i = 0; i < 3; i++) VERIFIE(proche(l.liste[i].kwhJour, vrai[i], vrai[i] * 0.05));
  VERIFIE(l.liste[0].kwhJour + l.liste[1].kwhJour + l.liste[2].kwhJour < c.jour);
  return 0;
}
static_assert(testJournee(true) == 0);
static_assert(testJournee(false) == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
