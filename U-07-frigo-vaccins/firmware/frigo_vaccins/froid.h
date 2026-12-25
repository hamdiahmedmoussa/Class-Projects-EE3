/*
  AUTORISATION DU COMPRESSEUR ET ALARMES (logique pure, testée dans tests/test_frigo.cpp)
  Les fonctions reçoivent la durée écoulée : 10 s le jour, 5 min la nuit (l'ESP32 dort).
  Le thermostat mécanique reste EN SÉRIE avec le relais : ce programme ne le remplace pas.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

struct Temperatures {
  float haut = ABSENT, bas = ABSENT;                       // air du compartiment (TMP117)
  float produit = ABSENT, limite = ABSENT, fond = ABSENT, hautBain = ABSENT, coffre = ABSENT, exterieur = ABSENT, boitier = ABSENT;
};

/** Sans ces sondes, on ne sait pas si les vaccins sont en danger : compresseur interdit et alarme. */
constexpr bool sondesVitales(const Temperatures& t) {
  return present(t.produit) && present(t.limite) && present(t.fond) && (present(t.haut) || present(t.bas));
}

// ================== COMPRESSEUR ==================
enum class Raison : uint8_t { Autorise, Capteur, LimiteGlace, FondFroid, ProduitFroid, AntiCycle };

constexpr float LIMITE_ARRET = -0.5f, LIMITE_REPRISE = 1.0f, FOND_MIN = 2.5f, PRODUIT_MIN = 3.0f;
constexpr float ARRET_MIN_S = 300;

struct Compresseur {
  bool autorise = false;
  bool glacePleine = false;                                // hystérésis de la sonde LIMITE
  float arretS = 0;                                        // 0 à l'allumage : on attend 5 min, par prudence
  Raison raison = Raison::AntiCycle;
};

constexpr void etapeCompresseur(Compresseur& c, const Temperatures& t, float secondes) {
  if (!c.autorise) c.arretS += secondes;
  if (t.limite <= LIMITE_ARRET) c.glacePleine = true;
  else if (t.limite > LIMITE_REPRISE) c.glacePleine = false;

  Raison r = Raison::Autorise;
  if (!sondesVitales(t)) r = Raison::Capteur;
  else if (c.glacePleine) r = Raison::LimiteGlace;
  else if (t.fond <= FOND_MIN) r = Raison::FondFroid;
  else if (t.produit <= PRODUIT_MIN || t.haut < 1 || t.bas < 1) r = Raison::ProduitFroid;
  else if (!c.autorise && c.arretS < ARRET_MIN_S) r = Raison::AntiCycle;

  const bool avant = c.autorise;
  c.autorise = r == Raison::Autorise;
  c.raison = r;
  if (avant && !c.autorise) c.arretS = 0;
}

// ================== ALARMES ==================
enum Alarme : uint16_t {
  GEL = 1, CHAUD = 2, CAPTEUR = 4, FOND_FROID = 8, COUVERCLE = 16, CELLULE = 32, PRE_ALERTE = 64, PEU_DE_GLACE = 128, HORLOGE = 256
};
const int NB_ALARMES = 9;
constexpr uint16_t GRAVES = GEL | CHAUD | CAPTEUR | FOND_FROID;   // buzzer et LED rouge fixe
constexpr const char* NOM_ALARME[NB_ALARMES] = {
  "GEL : produit sous 2 °C", "CHAUD : produit au-dessus de 8 °C", "sonde absente, compresseur interdit", "fond du bain trop froid",
  "couvercle ouvert", "pile de surveillance faible", "produit proche des limites", "moins de 25 % de glace", "horloge pas réglée"};

constexpr float GEL_S = 300, CHAUD_S = 1800, COUVERCLE_S = 120;

struct Alarmes {
  float gelS = 0, chaudS = 0, couvercleS = 0;
  uint16_t actives = 0;
  uint16_t acquittees = 0;                                 // le bouton coupe le son, pas l'alarme
};

/*
  On ajoute la durée ÉCOULÉE dès la première mesure hors limite. La nuit, l'ESP32 mesure toutes les
  5 min : une seule mesure sous 2 °C suffit donc. Mieux vaut une fausse alarme qu'un vaccin gelé.
*/
constexpr void etapeAlarmes(Alarmes& a, const Temperatures& t, bool couvercleOuvert, float celluleV, float partGlace, bool heureOk, float secondes) {
  a.gelS = t.produit < 2 ? a.gelS + secondes : 0;
  a.chaudS = t.produit > 8 ? a.chaudS + secondes : 0;
  a.couvercleS = couvercleOuvert ? a.couvercleS + secondes : 0;
  uint16_t n = 0;
  if (a.gelS >= GEL_S || t.haut < 1 || t.bas < 1) n |= GEL;
  if (a.chaudS >= CHAUD_S) n |= CHAUD;
  if (!sondesVitales(t)) n |= CAPTEUR;
  if (t.fond <= FOND_MIN) n |= FOND_FROID;
  if (a.couvercleS >= COUVERCLE_S) n |= COUVERCLE;
  if (celluleV < 3.0f) n |= CELLULE;
  if (t.produit < 3 || t.produit > 7) n |= PRE_ALERTE;
  if (partGlace < 0.25f) n |= PEU_DE_GLACE;
  if (!heureOk) n |= HORLOGE;
  a.acquittees &= n;                                       // une alarme qui revient sonne de nouveau
  a.actives = n;
}
constexpr void acquitter(Alarmes& a) { a.acquittees = a.actives; }
constexpr bool doitSonner(const Alarmes& a) { return a.actives & ~a.acquittees & (GRAVES | COUVERCLE); }

constexpr const char* nomRaison(Raison r) {
  switch (r) {
    case Raison::Autorise: return "autorisé";
    case Raison::Capteur: return "interdit : sonde absente";
    case Raison::LimiteGlace: return "arrêté : réserve de glace pleine";
    case Raison::FondFroid: return "interdit : fond du bain trop froid";
    case Raison::ProduitFroid: return "arrêté : produit assez froid";
    case Raison::AntiCycle: return "attente de 5 min";
  }
  return "?";
}
