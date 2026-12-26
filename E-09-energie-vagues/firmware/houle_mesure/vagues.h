/*
  VAGUES, PUISSANCE ET MOTEUR (logique pure, testée dans tests/test_houle.cpp)
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure manquante : jamais 0
constexpr bool mesure(float x) { return x == x; }
constexpr float mediane(float a, float b, float c) { return a > b ? (b > c ? b : a > c ? c : a) : (a > c ? a : b > c ? c : b); }

/** Écho du JSN-SR04T → distance (m). ABSENT hors de 0,22 à 4 m (zone aveugle, ou pas d'écho). */
constexpr float distanceEcho(uint32_t us, float airC) {
  const float d = us * 0.5e-6f * (331.3f + 0.606f * airC);
  return d < 0.22f || d > 4 ? ABSENT : d;
}

// ================== ANALYSE DES VAGUES (passages par zéro montants) ==================
constexpr int VAGUES_MAX = 200;
struct Vague { float hauteur = ABSENT, periode = ABSENT; };
struct Analyse {
  float a = ABSENT, b = ABSENT;                            // deux dernières mesures, pour écarter les faux échos
  float moyenne = ABSENT;                                  // niveau de repos (moyenne glissante)
  float duree = 0;                                         // secondes de mesure valable
  float h1 = ABSENT, h2 = ABSENT;                          // hauteurs précédentes, pour le sommet de la parabole
  float haut = 0, bas = 0;
  bool enBas = false;                                      // passé sous −seuil depuis la dernière montée
  float monteeS = -1, temps = 0;
  float hauteurs[VAGUES_MAX] = {};
  int n = 0, i = 0;
  double sommeT = 0;
  int nT = 0;
};
/** Sommet de la parabole par trois points réguliers : 10 mesures par vague ne tombent pas sur la crête. */
constexpr float sommet(float y0, float y1, float y2) {
  const float c = y0 - 2 * y1 + y2;
  return c > -1e-9f && c < 1e-9f ? y1 : y1 - (y2 - y0) * (y2 - y0) / (8 * c);
}
/**
  Une distance capteur → eau toutes les dt secondes. seuil : bruit ignoré (m) ; constante : durée de la moyenne (s).
  Renvoie true quand une vague vient de se terminer (dans « v »).
*/
constexpr bool ajouterDistance(Analyse& s, float distance, float dt, float seuil, float constante, Vague& v) {
  s.temps += dt;
  if (!mesure(distance)) return false;                     // écho perdu : on garde le fil
  if (!mesure(s.a)) s.a = s.b = distance;
  // Un écho isolé très différent de ses voisins est faux. Pas de médiane partout : elle raboterait les crêtes (jusqu'à 19 % à 1 s).
  const float milieu = mediane(s.a, s.b, distance), saut = s.b - milieu;
  const float d = saut > 10 * seuil || saut < -10 * seuil ? milieu : s.b;
  s.a = s.b;
  s.b = distance;
  if (!mesure(s.moyenne)) s.moyenne = d;
  s.duree += dt;
  const float tau = s.duree < constante ? s.duree : constante;                             // converge vite au début
  s.moyenne += (d - s.moyenne) * dt / (tau > dt ? tau : dt);
  const float h = s.moyenne - d;                           // l'eau monte = la distance baisse

  if (mesure(s.h1) && mesure(s.h2)) {                      // h2, h1, h : h1 est-il un extrême ?
    if (s.h1 >= s.h2 && s.h1 >= h) { const float x = sommet(s.h2, s.h1, h); if (x > s.haut) s.haut = x; }
    if (s.h1 <= s.h2 && s.h1 <= h) { const float x = sommet(s.h2, s.h1, h); if (x < s.bas) s.bas = x; }
  }
  bool finie = false;
  if (h < -seuil) s.enBas = true;
  if (s.enBas && h >= 0 && mesure(s.h1) && s.h1 < 0) {
    const float t = s.temps - dt * h / (h - s.h1);         // instant exact du passage par zéro
    if (s.monteeS >= 0 && s.duree > constante / 2) {
      v.hauteur = s.haut - s.bas;
      v.periode = t - s.monteeS;
      finie = v.hauteur > 2 * seuil;
      if (finie) {
        s.hauteurs[s.i] = v.hauteur;
        s.i = (s.i + 1) % VAGUES_MAX;
        if (s.n < VAGUES_MAX) s.n++;
        s.sommeT += v.periode;
        s.nT++;
      }
    }
    s.monteeS = t;
    s.haut = s.bas = 0;
    s.enBas = false;
  }
  s.h2 = s.h1;
  s.h1 = h;
  return finie;
}
struct ResumeVagues { int n; float moyenne, tiers, periode; };
/** Hauteur moyenne, H1/3 (moyenne du tiers le plus haut) et période moyenne, sur les 200 dernières vagues au plus. */
constexpr ResumeVagues resumer(const Analyse& s) {
  if (!s.n) return {0, ABSENT, ABSENT, ABSENT};
  float t[VAGUES_MAX] = {};
  double somme = 0, haut = 0;
  for (int i = 0; i < s.n; i++) {                          // tri par insertion, du plus grand au plus petit
    const float x = s.hauteurs[i];
    somme += x;
    int k = i;
    while (k > 0 && t[k - 1] < x) { t[k] = t[k - 1]; k--; }
    t[k] = x;
  }
  const int tiers = (s.n + 2) / 3;
  for (int i = 0; i < tiers; i++) haut += t[i];
  return {s.n, (float)(somme / s.n), (float)(haut / tiers), (float)(s.sommeT / s.nT)};
}

/** Puissance transportée par mètre de crête (W/m), eau profonde. */
constexpr float vagueReguliere(float h, float t) { return 1000 * 96.2f * h * h * t / 100.53f; }            // bassin
constexpr float vagueMer(float hs, float te) { return 490 * hs * hs * te; }                               // mer, 0,49 Hs² Te en kW/m

// ================== PUISSANCE ÉLECTRIQUE ==================
struct Energie {
  double joules = 0, secondes = 0, v2 = 0;
  float pMax = 0;
};
constexpr void ajouterPuissance(Energie& e, float v, float i, float dt) {
  if (!mesure(v) || !mesure(i)) return;                    // ces instants ne comptent pas dans la moyenne
  const float p = v * i;
  e.joules += p * dt;
  e.v2 += v * v * dt;
  e.secondes += dt;
  if (p > e.pMax) e.pMax = p;
}
constexpr float moyenneW(const Energie& e) { return e.secondes > 0 ? (float)(e.joules / e.secondes) : ABSENT; }
constexpr float tensionEfficace(const Energie& e) { return e.secondes > 0 ? (float)__builtin_sqrt(e.v2 / e.secondes) : ABSENT; }

/** Puissance moyenne par classe de hauteur : LA mesure promise. */
constexpr int NB_CLASSES = 10;
struct Classes {
  float largeur = 0.02f;                                   // m
  double joules[NB_CLASSES] = {}, secondes[NB_CLASSES] = {};
  int vagues[NB_CLASSES] = {};
};
constexpr void classer(Classes& c, float hauteur, double joules, double secondes) {
  if (!(secondes > 0) || !(hauteur >= 0)) return;
  int k = (int)(hauteur / c.largeur);
  if (k >= NB_CLASSES) k = NB_CLASSES - 1;
  c.joules[k] += joules;
  c.secondes[k] += secondes;
  c.vagues[k]++;
}

// ================== MOTEUR (banc ou batteur) ==================
constexpr float FREQUENCE_MIN = 0.2f, FREQUENCE_MAX = 1.0f;
constexpr float FORCE_MAX_N = 80;                          // cellule de 10 kg
constexpr uint32_t MOTEUR_MAX_MS = 1800000;                // 30 min : un moteur d'essuie-glace chauffe
enum class Arret : uint8_t { Aucun, Clavier, SansTour, Force, Duree, Trop };
struct Moteur {
  bool marche = false;
  Arret raison = Arret::Aucun;
  float cible = 0, pourcent = 0, correction = 0;
  float frequence = 0;                                     // mesurée ; 0 = pas encore un tour complet
  uint32_t departMs = 0, tourMs = 0;
  bool tourVu = false;
};
constexpr void arreter(Moteur& m, Arret r) {
  m.marche = false;
  m.pourcent = 0;
  m.raison = r;
}
constexpr bool demarrer(Moteur& m, float f, uint32_t ms) {
  if (!(f >= FREQUENCE_MIN && f <= FREQUENCE_MAX)) return false;
  if (!m.marche) {
    m = Moteur{};
    m.departMs = m.tourMs = ms;
  }
  m.marche = true;
  m.cible = f;
  return true;
}
constexpr void surTourMoteur(Moteur& m, uint32_t ms) {
  const uint32_t p = ms - m.tourMs;
  if (m.tourVu && p < 400) return;                         // 2,5 Hz : rebond
  if (m.tourVu) {
    m.frequence = 1000.0f / p;
    m.correction += (m.cible - m.frequence) * 20;          // un pas d'intégrale par tour
    m.correction = m.correction > 30 ? 30 : m.correction < -30 ? -30 : m.correction;
  }
  m.tourVu = true;
  m.tourMs = ms;
}
constexpr void suivreMoteur(Moteur& m, float forceN, float pleine, uint32_t ms, float dt) {
  if (!m.marche) return;
  if (mesure(forceN) && (forceN > FORCE_MAX_N || forceN < -FORCE_MAX_N)) return arreter(m, Arret::Force);
  if (ms - m.departMs >= MOTEUR_MAX_MS) return arreter(m, Arret::Duree);
  if (ms - m.tourMs > 3000 / m.cible + 2000) return arreter(m, Arret::SansTour);           // bloqué, ou capteur débranché
  if (m.frequence > FREQUENCE_MAX * 1.3f) return arreter(m, Arret::Trop);
  float but = m.cible / pleine * 100 + m.correction;
  but = but < 0 ? 0 : but > 100 ? 100 : but;
  const float pas = 15 * dt;                               // rampe : 15 % par seconde
  m.pourcent += but - m.pourcent > pas ? pas : but - m.pourcent < -pas ? -pas : but - m.pourcent;
}
constexpr const char* nomArret(Arret a) {
  switch (a) {
    case Arret::Aucun: return "";
    case Arret::Clavier: return "clavier";
    case Arret::SansTour: return "la manivelle ne tourne pas (ou capteur Hall muet)";
    case Arret::Force: return "force > 80 N";
    case Arret::Duree: return "30 minutes de marche";
    case Arret::Trop: return "trop rapide";
  }
  return "?";
}
