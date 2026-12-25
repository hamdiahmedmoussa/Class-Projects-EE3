/*
  LE VENTILATEUR ET LES ALARMES (logique pure, testée dans tests/test_station.cpp)
*/
#pragma once
#include "physique.h"

// ---------- Nuit : volets ouverts de 19 h à 7 h (essai B2) ----------
/** heure = -1 si l'horloge n'est pas réglée : on se fie alors à la lumière seule. */
constexpr bool faitNuit(int heure, float eclairement) {
  if (present(eclairement) && eclairement >= 20) return false;
  if (heure < 0) return present(eclairement);
  return heure >= 19 || heure < 7;
}

// ---------- Ventilateur du volet B ----------
enum ModeVentilateur : uint8_t { VENTILATEUR_ARRET, VENTILATEUR_NUIT, VENTILATEUR_UNE_NUIT_SUR_DEUX };
constexpr float BATTERIE_BASSE_V = 12.4f, BATTERIE_REPRISE_V = 12.8f;

/** t : secondes depuis 1970, heure de Djibouti. Le mode « une nuit sur deux » fait l'essai B3 tout seul. */
constexpr bool ventilateurVoulu(bool enMarche, ModeVentilateur mode, bool nuit, float batterie, long long t) {
  if (mode == VENTILATEUR_ARRET || !nuit || !present(batterie)) return false;
  if (batterie < (enMarche ? BATTERIE_BASSE_V : BATTERIE_REPRISE_V)) return false;
  // On compte les nuits de midi à midi, pour ne pas changer d'avis à minuit.
  return mode == VENTILATEUR_NUIT || ((t - 12 * 3600) / 86400) % 2 == 0;
}

// ---------- Alarmes ----------
enum Alarme : uint16_t {
  MECHES_SECHES = 1, BOITIER_CHAUD = 2, BATTERIE_FAIBLE = 4, DISTILLAT_SALE = 8,
  BOUTEILLE_PLEINE = 16, CAPTEUR_PERDU = 32, CARTE_SD = 64, HEURE_INCONNUE = 128
};
const int NB_ALARMES = 8;
constexpr const char* NOM_ALARME[NB_ALARMES] = {
  "absorbeur trop chaud, meches seches ?", "boitier trop chaud", "batterie faible", "distillat sale, fuite d'eau de mer ?",
  "bouteille pleine, a vider", "un capteur ne repond plus", "carte SD absente ou pleine", "horloge pas reglee"};

/** Un bit par capteur qui répond. */
constexpr uint32_t capteursPresents(const Mesures& m) {
  uint32_t p = 0;
  const float v[] = {m.tAir, m.tCaisson, m.tSortie, m.tAbsorbeur, m.masse[0], m.masse[1], m.tds, m.eclairement, m.puissance, m.batterie};
  int bit = 0;
  for (float x : v) p |= (uint32_t)present(x) << bit++;
  for (float x : m.sondes) p |= (uint32_t)present(x) << bit++;
  return p;
}

/**
 * vus : capteurs qui ont répondu au moins une fois depuis l'allumage. Un capteur jamais branché
 * (le volet B au début du projet) ne déclenche donc rien ; un capteur qui disparaît, si.
 */
constexpr uint16_t chercherAlarmes(const Mesures& m, uint32_t& vus, float bouteillePleineG) {
  uint16_t a = 0;
  if (m.tAbsorbeur > 110) a |= MECHES_SECHES;     // une comparaison avec ABSENT est toujours fausse
  if (m.sondes[BOITIER] > 50) a |= BOITIER_CHAUD;
  if (m.batterie < BATTERIE_BASSE_V) a |= BATTERIE_FAIBLE;
  if (m.tds > 50 && m.masse[0] > 50) a |= DISTILLAT_SALE;
  if (m.masse[0] > bouteillePleineG || m.masse[1] > bouteillePleineG) a |= BOUTEILLE_PLEINE;
  const uint32_t la = capteursPresents(m);
  if (vus & ~la) a |= CAPTEUR_PERDU;
  vus |= la;
  return a;
}
