/*
  RÉSERVE DE GLACE, AUTONOMIE ET BILAN DU JOUR (logique pure, testée dans tests/test_frigo.cpp)
*/
#pragma once
#include "froid.h"

// --- Valeurs ESTIMÉES de docs/calculs.md, à remplacer après les essais ---
constexpr float UA = 0.68f;                // W/K (E2)
constexpr float COP = 1.4f;                // (E6)
constexpr float GLACE_MAX_KG = 14.5f, FUSION_WH_KG = 92.8f;
constexpr float RESERVE_EAU_WH = 300;      // l'eau à 4 °C peut encore se réchauffer un peu
constexpr float MM_PAR_KG = 0.47f;         // jauge de niveau
constexpr float MARCHE_W = 20;             // au-dessus : le compresseur tourne

struct Glace { float kg = 0; };

constexpr float fuiteW(float tExt) { return UA * ((present(tExt) ? tExt : 35) - 2) + 0.4f; }

constexpr void estimerGlace(Glace& g, const Temperatures& t, float compresseurW, float secondes) {
  g.kg += (COP * compresseurW - fuiteW(t.exterieur)) * secondes / 3600 / FUSION_WH_KG;
  if (t.limite <= LIMITE_ARRET) g.kg = GLACE_MAX_KG;       // l'anneau a atteint la sonde : réserve pleine
  if (t.hautBain > 4.5f) g.kg = 0;                         // le haut du bain n'est plus froid : plus de glace
  if (g.kg > GLACE_MAX_KG) g.kg = GLACE_MAX_KG;
  if (g.kg < 0) g.kg = 0;
}
constexpr float partGlace(const Glace& g) { return g.kg / GLACE_MAX_KG; }
constexpr float autonomieH(const Glace& g, float tExt) {
  const float w = fuiteW(tExt);
  return w > 1 ? (g.kg * FUSION_WH_KG + RESERVE_EAU_WH) / w : ABSENT;
}

struct Bilan {
  uint32_t date = 0;                       // 20261225
  float mesureS = 0, trouMaxS = 0;         // exigence X7 : jamais plus de 15 min sans mesure
  float energieWh = 0, marcheS = 0;
  uint16_t demarrages = 0, ouvertures = 0, alarmesGraves = 0;
  float froidS = 0, chaudS = 0;            // temps sous 2 °C et au-dessus de 8 °C
  float produitMin = ABSENT, produitMax = ABSENT, extMax = ABSENT, boitierMax = ABSENT;
  float extSomme = 0;                      // °C·s
  float extS = 0;
  float autonomieMaxS = 0;
};

/** LA mesure promise : temps passé entre 2 et 8 °C depuis que le compresseur s'est arrêté. */
struct SansSoleil {
  float dureeS = 0;
  float marcheS = 0;
  bool finie = false;                      // sorti de la plage : le compteur s'arrête, sans revenir à zéro
};
constexpr void suivreSansSoleil(SansSoleil& s, bool compresseurTourne, float produit, float secondes) {
  s.marcheS = compresseurTourne ? s.marcheS + secondes : 0;
  if (s.marcheS >= 600) {                  // 10 min de marche : le froid est revenu
    s.dureeS = 0;
    s.finie = false;
    return;
  }
  if (compresseurTourne || !present(produit)) return;
  if (produit < 2 || produit > 8) s.finie = true;
  if (!s.finie) s.dureeS += secondes;
}

constexpr void ajouterMesure(Bilan& b, const Temperatures& t, const SansSoleil& s, float secondes) {
  b.mesureS += secondes < 900 ? secondes : 0;              // un trou de plus de 15 min n'est pas « mesuré »
  if (secondes > b.trouMaxS) b.trouMaxS = secondes;
  if (t.produit < 2) b.froidS += secondes;
  if (t.produit > 8) b.chaudS += secondes;
  if (t.produit < b.produitMin || !present(b.produitMin)) b.produitMin = t.produit;
  if (t.produit > b.produitMax || !present(b.produitMax)) b.produitMax = t.produit;
  if (t.boitier > b.boitierMax || !present(b.boitierMax)) b.boitierMax = t.boitier;
  if (present(t.exterieur)) {
    b.extSomme += t.exterieur * secondes;
    b.extS += secondes;
    if (!(b.extMax >= t.exterieur)) b.extMax = t.exterieur;
  }
  if (s.dureeS > b.autonomieMaxS) b.autonomieMaxS = s.dureeS;
}

// ---------- Jour ou nuit : selon la tension du panneau, avec hystérésis ----------
struct Regime {
  bool jour = false;
  float sombreS = 0;
};
constexpr void suivreRegime(Regime& r, float panneauV, float secondes) {
  if (panneauV > 12) {
    r.jour = true;
    r.sombreS = 0;
  } else if (!(panneauV >= 8)) {           // mesure absente : comme la nuit
    r.sombreS += secondes;
    if (r.sombreS >= 60) r.jour = false;
  } else {
    r.sombreS = 0;
  }
}
/** Durée du sommeil la nuit : plus courte si une alarme sonne. */
constexpr uint32_t sommeilS(const Alarmes& a) { return doitSonner(a) ? 60 : 300; }

// ---------- Décodage ----------
constexpr float decoderTmp117(uint16_t brut) { return brut == 0x8000 ? ABSENT : (int16_t)brut * 0.0078125f; }
constexpr int32_t decoderIna228(uint8_t a, uint8_t b, uint8_t c) {
  const int32_t v = (int32_t)(((uint32_t)a << 16 | b << 8 | c) >> 4);
  return v & 0x80000 ? v - 0x100000 : v;
}
