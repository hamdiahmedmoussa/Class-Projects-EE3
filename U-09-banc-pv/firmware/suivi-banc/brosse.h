/*
  LA BROSSE (rien ici ne dépend de l'ESP32 ; testé dans tests/test_banc.cpp)

     RANGÉE ──► ALLER ──► PAUSE ──► RETOUR ──► RANGÉE
                  └──────────┴─────────┴──► ALARME (moteur coupé, une personne doit venir voir)

  Fins de course à contact NORMALEMENT FERMÉ : le contact s'ouvre quand le chariot appuie. Un fil coupé donne donc
  « appuyé » et arrête le moteur, au lieu de le laisser forcer contre la butée.
*/
#pragma once
#include <stdint.h>

enum class EtatBrosse : uint8_t { INCONNUE, RANGEE, ALLER, PAUSE, RETOUR, ALARME };
enum class PanneBrosse : uint8_t { AUCUNE, BLOQUEE, NE_DEMARRE_PAS, TRAJET_TROP_COURT, DEUX_BUTEES, ARRET_DEMANDE };

inline const char* textePanne(PanneBrosse p) {
  switch (p) {
    case PanneBrosse::AUCUNE: return "";
    case PanneBrosse::BLOQUEE: return "Butée jamais atteinte : chariot bloqué, courroie cassée ou arrêt d'urgence enclenché.";
    case PanneBrosse::NE_DEMARRE_PAS: return "Le chariot n'a pas quitté sa butée : moteur, courroie ou arrêt d'urgence.";
    case PanneBrosse::TRAJET_TROP_COURT: return "Butée atteinte trop vite : fin de course débranché ou déréglé.";
    case PanneBrosse::DEUX_BUTEES: return "Les deux butées sont appuyées à la fois : fil coupé ou capteur débranché.";
    case PanneBrosse::ARRET_DEMANDE: return "Brosse arrêtée à la demande d'une personne.";
  }
  return "";
}

struct ReglagesBrosse {
  uint32_t delaiMax = 25000;           // course normale ≈ 17,5 s (docs/calculs.md, section 8)
  uint32_t trajetMin = 5000;           // plus court : un capteur ment
  uint32_t departMax = 3000;           // la butée de départ doit se libérer
  uint32_t pause = 500;                // arrêt avant d'inverser le moteur
};

class Brosse {
 public:
  explicit Brosse(ReglagesBrosse r = ReglagesBrosse()) : reglages(r) {}
  EtatBrosse etat = EtatBrosse::INCONNUE;
  PanneBrosse panne = PanneBrosse::AUCUNE;
  uint32_t passages = 0;               // allers-retours complets

  /** Sens du moteur : +1 vers la droite, -1 vers la gauche, 0 arrêté. */
  int moteur() const { return etat == EtatBrosse::ALLER ? 1 : etat == EtatBrosse::RETOUR ? -1 : 0; }
  bool enMouvement() const { return etat == EtatBrosse::ALLER || etat == EtatBrosse::PAUSE || etat == EtatBrosse::RETOUR; }

  /** Au démarrage : la brosse ne bouge jamais seule. Loin de sa butée, elle attend qu'une personne la range. */
  void demarrage(bool gauche, bool droite) { etat = gauche && !droite ? EtatBrosse::RANGEE : EtatBrosse::INCONNUE; }

  bool lancer(bool gauche, bool droite, uint32_t ms) {
    if (etat != EtatBrosse::RANGEE || !gauche || droite) return false;
    rangement = false;
    passer(EtatBrosse::ALLER, ms);
    return true;
  }

  /** Demandé par une personne, qui a vérifié que la voie est libre. Efface aussi l'alarme. */
  void ranger(bool gauche, bool droite, uint32_t ms) {
    if (enMouvement()) return;
    panne = PanneBrosse::AUCUNE;
    if (gauche && droite) alarme(PanneBrosse::DEUX_BUTEES);
    else if (gauche) etat = EtatBrosse::RANGEE;
    else { rangement = true; passer(EtatBrosse::RETOUR, ms); }
  }

  void arreter() { if (enMouvement()) alarme(PanneBrosse::ARRET_DEMANDE); }

  /** À appeler très souvent (100 fois par seconde). */
  void avancer(bool gauche, bool droite, uint32_t ms) {
    if (!enMouvement()) return;
    const uint32_t duree = ms - depuis;
    if (gauche && droite) return alarme(PanneBrosse::DEUX_BUTEES);
    if (etat == EtatBrosse::PAUSE) {
      if (duree >= reglages.pause) passer(EtatBrosse::RETOUR, ms);
      return;
    }
    const bool aller = etat == EtatBrosse::ALLER;
    const bool depart = aller ? gauche : droite, arrivee = aller ? droite : gauche;
    if (arrivee) {
      if (!rangement && duree < reglages.trajetMin) return alarme(PanneBrosse::TRAJET_TROP_COURT);
      if (aller) return passer(EtatBrosse::PAUSE, ms);
      if (!rangement) passages++;
      return passer(EtatBrosse::RANGEE, ms);
    }
    if (depart && duree > reglages.departMax) return alarme(PanneBrosse::NE_DEMARRE_PAS);
    if (duree > reglages.delaiMax) alarme(PanneBrosse::BLOQUEE);
  }

 private:
  ReglagesBrosse reglages;
  uint32_t depuis = 0;
  bool rangement = false;              // simple retour à la butée : ne compte pas comme un nettoyage
  void passer(EtatBrosse e, uint32_t ms) { etat = e; depuis = ms; }
  void alarme(PanneBrosse p) { etat = EtatBrosse::ALARME; panne = p; }
};
