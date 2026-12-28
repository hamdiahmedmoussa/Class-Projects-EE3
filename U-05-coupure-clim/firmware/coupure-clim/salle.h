/*
  LES FONCTIONS DE LA SALLE DE CLASSE (sans rien qui dépende de l'ESP32 : tests/test_salle.cpp)
    - arrêt à heure fixe, avec un préavis et la possibilité de prolonger ;
    - temps de clim évité, sans exagérer ;
    - cumul par mois : heures, kWh, francs.
*/
#pragma once
#include <stdint.h>

// ================== ARRÊT À HEURE FIXE ==================
struct ReglagesArret {
  int heureMin = -1;                           // minutes depuis minuit (18 h = 1080) ; -1 = pas d'arrêt programmé
  int preavisMin = 10;
  int prolongeMin = 30;
};
struct Arret {
  int jour = -1;                               // numéro du jour en cours
  int report = 0;                              // minutes ajoutées aujourd'hui par « prolonger »
  bool fait = false;                           // déjà passé aujourd'hui
  bool preavis = false;
  float preavisS = 0;                          // depuis combien de temps on prévient
};
enum class EvenementArret : uint8_t { Rien, DebutPreavis, Eteindre };

/**
 * À appeler chaque seconde. heureMin : -1 si l'heure est inconnue (alors, jamais d'arrêt programmé).
 * Le préavis dure TOUJOURS sa durée entière, même si le boîtier démarre après l'heure prévue.
 * Une clim rallumée après l'arrêt n'est plus coupée à heure fixe ce jour-là : quelqu'un en a besoin.
 */
constexpr EvenementArret etapeArret(Arret& a, const ReglagesArret& r, int jour, int heureMin, bool climAllumee, float dureeS) {
  if (r.heureMin < 0 || heureMin < 0) {
    a.preavis = false;
    return EvenementArret::Rien;
  }
  if (jour != a.jour) {
    a = Arret{};
    a.jour = jour;
  }
  const int echeance = r.heureMin + a.report;
  if (!climAllumee) {
    a.preavis = false;
    if (heureMin >= echeance) a.fait = true;   // déjà éteinte à l'heure prévue
    return EvenementArret::Rien;
  }
  if (a.fait || heureMin < echeance - r.preavisMin) {
    a.preavis = false;
    return EvenementArret::Rien;
  }
  if (!a.preavis) {
    a.preavis = true;
    a.preavisS = 0;
    return EvenementArret::DebutPreavis;
  }
  a.preavisS += dureeS;
  if (heureMin < echeance || a.preavisS < r.preavisMin * 60.0f) return EvenementArret::Rien;
  a.preavis = false;
  a.fait = true;
  return EvenementArret::Eteindre;
}
/** Minutes avant l'arrêt pendant le préavis ; -1 hors préavis. */
constexpr int minutesAvantArret(const Arret& a, const ReglagesArret& r, int heureMin) {
  if (!a.preavis) return -1;
  const int parHeure = r.heureMin + a.report - heureMin, parPreavis = r.preavisMin - (int)(a.preavisS / 60);
  const int m = parHeure > parPreavis ? parHeure : parPreavis;
  return m < 0 ? 0 : m;
}
/** Pendant le préavis seulement. L'arrêt est repoussé de 30 min APRÈS maintenant ou l'heure prévue. Jamais après minuit. */
constexpr bool prolongerArret(Arret& a, const ReglagesArret& r, int heureMin) {
  if (!a.preavis) return false;
  const int echeance = r.heureMin + a.report, base = heureMin > echeance ? heureMin : echeance;
  if (base + r.prolongeMin > 1439) return false;
  a.report = base + r.prolongeMin - r.heureMin;
  a.preavis = false;                           // un nouveau préavis viendra avant la nouvelle heure
  return true;
}

// ================== TEMPS ÉVITÉ ==================
/** Personne ne sait quand la clim aurait été éteinte : on compte 3 h au plus par extinction. */
constexpr uint32_t EVITE_MAX_S = 3 * 3600;
struct Evite {
  bool actif = false;
  uint32_t s = 0;                              // déjà compté pour cette extinction
};
constexpr uint32_t compterEvite(Evite& e, uint32_t dureeS) {
  if (!e.actif) return 0;
  const uint32_t reste = EVITE_MAX_S - e.s, ajoute = dureeS < reste ? dureeS : reste;
  e.s += ajoute;
  if (e.s >= EVITE_MAX_S) e.actif = false;
  return ajoute;
}

// ================== CUMUL PAR MOIS ==================
struct Mois {
  int16_t annee = 0, mois = 0;                 // 0 = place vide
  uint32_t allumeeS = 0, videS = 0, eviteS = 0;   // clim allumée ; allumée dans une salle vide ; évitée
  uint16_t extinctions = 0, arrets = 0, prolongations = 0;
};
constexpr int NB_MOIS = 12;
struct Cumuls {
  Mois liste[NB_MOIS];                         // le mois en cours d'abord
};
/** Vrai si un nouveau mois commence. Une horloge mal réglée (mois passé) ne décale pas la liste. */
constexpr bool suivreMois(Cumuls& c, int annee, int mois) {
  Mois& m = c.liste[0];
  const int avant = m.annee * 12 + m.mois, ici = annee * 12 + mois;
  if (ici <= avant) return false;
  if (m.annee) for (int i = NB_MOIS - 1; i > 0; i--) c.liste[i] = c.liste[i - 1];
  c.liste[0] = Mois{};
  c.liste[0].annee = (int16_t)annee;
  c.liste[0].mois = (int16_t)mois;
  return true;
}
constexpr void ajouterTemps(Mois& m, bool climAllumee, bool presence, uint32_t eviteS, uint32_t dureeS) {
  if (climAllumee) {
    m.allumeeS += dureeS;
    if (!presence) m.videS += dureeS;
  }
  m.eviteS += eviteS;
}
/** taux : part du temps où le compresseur tourne quand la clim est allumée (docs/calculs.md : 0,8). */
constexpr double kwhClim(uint32_t secondes, double watts, double taux) { return secondes / 3600.0 * watts * taux / 1000; }

/** Nom de la salle sans les caractères qui casseraient la page ; coupé proprement avant une lettre accentuée. */
constexpr int TAILLE_SALLE = 32;
constexpr void nettoyerSalle(const char* source, char* nom) {
  int n = 0;
  for (; *source && n < TAILLE_SALLE - 1; source++) {
    const unsigned char c = (unsigned char)*source;
    if (c >= 32 && c != 127 && c != '"' && c != '\\' && c != '<' && c != '>' && c != '&' && c != ';') nom[n++] = *source;
  }
  if (((unsigned char)*source & 0xC0) == 0x80) {
    while (n && ((unsigned char)nom[n - 1] & 0xC0) == 0x80) n--;
    if (n) n--;
  }
  for (int i = n; i < TAILLE_SALLE; i++) nom[i] = '\0';
}
