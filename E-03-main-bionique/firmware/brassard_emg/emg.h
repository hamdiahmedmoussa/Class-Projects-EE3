/*
  TRAITEMENT DU SIGNAL DES MUSCLES (logique pure, testée dans tests/test_emg.cpp ; calculs.md § 4)
  Les MÊMES fonctions servent pour l'apprentissage et pour l'usage : le PC ne recalcule rien.
*/
#pragma once
#include <stdint.h>

constexpr int FS = 2000, FENETRE = 400, PAS = 100;         // 200 ms, une décision toutes les 50 ms
constexpr int NB_CANAUX = 3, NB_CARAC = 4 * NB_CANAUX;
enum Geste : uint8_t { REPOS, OUVRIR, FERMER, PINCE, POINTER, NB_GESTES };
constexpr const char* NOM_GESTE[NB_GESTES] = {"repos", "ouvrir", "fermer", "pince", "pointer"};

constexpr double PI_ = 3.14159265358979;

// ================== FILTRES ==================
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
  float z1 = 0, z2 = 0;
};
constexpr float filtrer(Biquad& f, float x) {
  const float y = f.b0 * x + f.z1;
  f.z1 = f.b1 * x - f.a1 * y + f.z2;
  f.z2 = f.b2 * x - f.a2 * y;
  return y;
}
/** Formules « Audio EQ Cookbook ». */
constexpr Biquad passeHaut(double f0, double q) {
  const double w = 2 * PI_ * f0 / FS, c = __builtin_cos(w), a = __builtin_sin(w) / (2 * q), a0 = 1 + a;
  Biquad f;
  f.b0 = f.b2 = (float)((1 + c) / 2 / a0);
  f.b1 = (float)(-(1 + c) / a0);
  f.a1 = (float)(-2 * c / a0);
  f.a2 = (float)((1 - a) / a0);
  return f;
}
constexpr Biquad coupeBande(double f0, double q) {
  const double w = 2 * PI_ * f0 / FS, c = __builtin_cos(w), a = __builtin_sin(w) / (2 * q), a0 = 1 + a;
  Biquad f;
  f.b0 = f.b2 = (float)(1 / a0);
  f.b1 = f.a1 = (float)(-2 * c / a0);
  f.a2 = (float)((1 - a) / a0);
  return f;
}

// ================== UN CANAL ==================
struct Canal {
  Biquad haut = passeHaut(20, 0.7071), secteur = coupeBande(50, 30);
  float x[FENETRE] = {};               // après le coupe-bande : caractéristiques
  float avant50[FENETRE] = {};         // avant le coupe-bande : contrôle du contact
  bool sature[FENETRE] = {};
  int i = 0;
  float rapide = 0;                    // énergie lissée sur ≈ 10 ms, pour le début de contraction (E11)
};

/** Un échantillon en millivolts à l'entrée de l'ESP32. */
constexpr void ajouter(Canal& c, float mv) {
  const float h = filtrer(c.haut, mv);
  const float y = filtrer(c.secteur, h);
  c.avant50[c.i] = h;
  c.x[c.i] = y;
  c.sature[c.i] = mv < 50 || mv > 3050;
  c.i = (c.i + 1) % FENETRE;
  c.rapide += (y * y - c.rapide) / 20;
}

struct Caracteristiques {
  float mav = 0, wl = 0, zc = 0, ssc = 0;
  float rms = 0;
  float part50 = 0;                    // part de la puissance à 50 Hz, avant le coupe-bande
  float partSature = 0;
};

/** seuil : ≈ 3 fois l'écart-type au repos ; il évite de compter le bruit. */
constexpr Caracteristiques calculer(const Canal& c, float seuil) {
  Caracteristiques r;
  double carres = 0, carres50 = 0;
  int satures = 0;
  // Goertzel : 400 mesures à 2 000 Hz = exactement 10 périodes de 50 Hz.
  const float coef = (float)(2 * __builtin_cos(2 * PI_ * 50 / FS));
  float s1 = 0, s2 = 0, precedent = 0, avantPrecedent = 0;
  for (int k = 0; k < FENETRE; k++) {
    const int i = (c.i + k) % FENETRE;
    const float x = c.x[i], absolu = x < 0 ? -x : x;
    r.mav += absolu;
    carres += (double)x * x;
    if (k >= 1) {
      const float d = x - precedent, da = d < 0 ? -d : d;
      r.wl += da;
      if (x * precedent < 0 && da >= seuil) r.zc++;
    }
    // Près d'un sommet, deux mesures voisines (0,5 ms) diffèrent très peu : le seuil entier effacerait tous les sommets.
    if (k >= 2 && (precedent - avantPrecedent) * (precedent - x) >= 0.09f * seuil * seuil) r.ssc++;
    avantPrecedent = precedent;
    precedent = x;
    const float s = c.avant50[i] + coef * s1 - s2;
    s2 = s1;
    s1 = s;
    carres50 += (double)c.avant50[i] * c.avant50[i];
    satures += c.sature[i];
  }
  r.mav /= FENETRE;
  r.rms = (float)__builtin_sqrt(carres / FENETRE);
  const double p50 = (double)s1 * s1 + (double)s2 * s2 - (double)coef * s1 * s2;
  if (carres50 > 0) r.part50 = (float)(2 * p50 / FENETRE / carres50);
  r.partSature = (float)satures / FENETRE;
  return r;
}

// ================== CALIBRATION ET CONTACT ==================
struct Calibration {
  bool faite = false;
  float mavRepos[NB_CANAUX] = {}, rmsRepos[NB_CANAUX] = {}, mavMax[NB_CANAUX] = {};
};
constexpr float seuilBruit(const Calibration& k, int canal) { return k.faite ? 3 * k.rmsRepos[canal] : 5; }

/** 0 au repos, 1 à la contraction maximale de la calibration. */
constexpr float intensite(const Calibration& k, int canal, float mav) {
  const float plage = k.mavMax[canal] - k.mavRepos[canal];
  if (!k.faite || plage <= 0) return 0;
  const float i = (mav - k.mavRepos[canal]) / plage;
  return i < 0 ? 0 : i > 1 ? 1 : i;
}

/** Un bit par canal douteux (1, 2, 4), et 8 en cas de saturation. */
constexpr uint8_t controlerContact(const Caracteristiques (&c)[NB_CANAUX], int nbCanaux) {
  uint8_t q = 0;
  for (int i = 0; i < nbCanaux; i++) {
    if (c[i].partSature > 0.01f) q |= 1 << i | 8;
    if (c[i].part50 > 0.3f) q |= 1 << i;                   // 50 Hz du secteur : électrode mal collée
  }
  return q;
}

// ================== DÉCISION ==================
struct Modele {                        // écrit par logiciel/entrainer.py dans modele_lda.h
  bool entraine;
  uint8_t nbCanaux;
  float moyenne[NB_CARAC], ecart[NB_CARAC];
  float poids[NB_GESTES][NB_CARAC], biais[NB_GESTES];
  bool appris[NB_GESTES];              // gestes présents dans l'apprentissage
};

constexpr void vecteur(const Caracteristiques (&c)[NB_CANAUX], float (&v)[NB_CARAC]) {
  for (int i = 0; i < NB_CANAUX; i++) {
    v[4 * i] = c[i].mav;
    v[4 * i + 1] = c[i].wl;
    v[4 * i + 2] = c[i].zc;
    v[4 * i + 3] = c[i].ssc;
  }
}

constexpr Geste classerLda(const Modele& m, const float (&v)[NB_CARAC]) {
  Geste meilleur = REPOS;
  float scoreMax = -1e30f;
  for (int g = 0; g < NB_GESTES; g++) {
    if (!m.appris[g]) continue;
    float s = m.biais[g];
    for (int j = 0; j < 4 * m.nbCanaux; j++) s += m.poids[g][j] * (v[j] - m.moyenne[j]) / m.ecart[j];
    if (s > scoreMax) {
      scoreMax = s;
      meilleur = (Geste)g;
    }
  }
  return meilleur;
}

struct Decision { Geste geste = REPOS; float intensite = 0; };

/** Sans apprentissage : canal 1 (fléchisseurs) = fermer, canal 2 (extenseurs) = ouvrir. */
constexpr Decision deuxSites(float i1, float i2) {
  constexpr float SEUIL = 0.12f;
  const float ecart = i1 - i2;
  if (ecart > SEUIL) return {FERMER, ecart};
  if (ecart < -SEUIL) return {OUVRIR, -ecart};
  return {};
}

constexpr Decision decider(const Modele& m, const Calibration& k, const Caracteristiques (&c)[NB_CANAUX]) {
  const int n = m.entraine ? m.nbCanaux : 2;
  float total = 0, repos = 0, forte = 0;
  for (int i = 0; i < n; i++) {
    total += c[i].mav;
    repos += k.mavRepos[i];
    const float x = intensite(k, i, c[i].mav);
    if (x > forte) forte = x;
  }
  if (!k.faite || total < 2.5f * repos) return {};         // au repos : on ne consulte même pas le classifieur
  if (!m.entraine) return deuxSites(intensite(k, 0, c[0].mav), intensite(k, 1, c[1].mav));
  float v[NB_CARAC] = {};
  vecteur(c, v);
  const Geste g = classerLda(m, v);
  return {g, g == REPOS ? 0 : forte};
}

/** Vote : il faut 2 décisions identiques sur les 3 dernières ; sinon, on garde le geste d'avant. */
struct Vote {
  Geste dernieres[3] = {REPOS, REPOS, REPOS};
  int i = 0;
  Geste retenu = REPOS;
};
constexpr Geste voter(Vote& v, Geste g) {
  v.dernieres[v.i] = g;
  v.i = (v.i + 1) % 3;
  for (int a = 0; a < 3; a++) if (v.dernieres[a] == v.dernieres[(a + 1) % 3]) v.retenu = v.dernieres[a];
  return v.retenu;
}
