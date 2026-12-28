/*
  QUAND NETTOYER ? (rien ici ne dépend de l'ESP32 ; testé dans tests/test_banc.cpp)

  1. Après un nettoyage, la première journée claire donne la RÉFÉRENCE : l'Isc normalisé de P1 propre.
  2. Chaque jour clair, à 14 h, on compare P1 à cette référence.
  3. Perte au-dessus du seuil deux jours clairs de suite : on nettoie dès que le soleil suffit, entre 10 h et 14 h.
     Un jour nuageux ne compte pas : il n'ajoute rien et n'efface rien.
  4. Jamais plus d'un nettoyage automatique par jour.
*/
#pragma once
#include "analyse.h"

enum class Avis { NETTOYER, ARRET_AUTO, ASSEZ_PROPRE, PAS_L_HEURE, PAS_DE_SOLEIL, DEJA_FAIT, BATTERIE_FAIBLE, BROSSE_INDISPONIBLE };

inline const char* texteAvis(Avis a) {
  switch (a) {
    case Avis::NETTOYER: return "Nettoyage en cours de lancement.";
    case Avis::ARRET_AUTO: return "Nettoyage automatique désactivé dans les réglages.";
    case Avis::ASSEZ_PROPRE: return "Panneaux assez propres : pas de nettoyage prévu.";
    case Avis::PAS_L_HEURE: return "Nettoyage prévu entre 10 h et 14 h.";
    case Avis::PAS_DE_SOLEIL: return "Nettoyage prévu dès que le soleil suffit pour mesurer son effet.";
    case Avis::DEJA_FAIT: return "Déjà nettoyé aujourd'hui.";
    case Avis::BATTERIE_FAIBLE: return "Nettoyage reporté : batterie faible.";
    case Avis::BROSSE_INDISPONIBLE: return "Nettoyage impossible : la brosse n'est pas rangée ou est en alarme.";
  }
  return "";
}

/** Gardé en mémoire permanente : doit survivre à une coupure de courant. */
struct Suivi {
  double reference = NAN;              // Isc normalisé de P1 propre (A)
  bool referenceAPrendre = true;       // le prochain jour clair donnera la référence
  double pertePct = NAN;               // perte de P1 au dernier jour clair
  int joursAuDessus = 0;               // jours clairs de suite au-dessus du seuil
  long jourBilan = -1;                 // dernier jour dont le bilan est fait
  long jourNettoyage = -1;             // dernier passage de brosse réussi
};

/** À 14 h (ou plus tard, une seule fois par jour). Vrai si le bilan vient d'être compté. */
inline bool finDeMidi(Suivi& s, const BilanJour& b, long jour, double seuilPct) {
  if (jour == s.jourBilan) return false;
  s.jourBilan = jour;
  if (!b.valable()) return true;
  if (s.referenceAPrendre || isnan(s.reference)) {
    s.reference = b.i1;
    s.referenceAPrendre = false;
    s.pertePct = 0;
    s.joursAuDessus = 0;
    return true;
  }
  s.pertePct = (1 - b.i1 / s.reference) * 100;
  s.joursAuDessus = s.pertePct > seuilPct ? s.joursAuDessus + 1 : 0;
  return true;
}

/** Après un passage de brosse complet, ou un nettoyage à la main signalé sur la page. */
inline void apresNettoyage(Suivi& s, long jour) {
  s.referenceAPrendre = true;
  s.joursAuDessus = 0;
  s.pertePct = NAN;
  s.jourNettoyage = jour;
}

inline Avis decider(const Suivi& s, bool automatique, long jour, int minute, double g, bool batterieOk, bool brosseOk) {
  if (!automatique) return Avis::ARRET_AUTO;
  if (jour == s.jourNettoyage) return Avis::DEJA_FAIT;
  if (s.joursAuDessus < 2) return Avis::ASSEZ_PROPRE;
  if (!brosseOk) return Avis::BROSSE_INDISPONIBLE;
  if (!batterieOk) return Avis::BATTERIE_FAIBLE;
  if (minute < DEBUT_MIDI || minute >= FIN_MIDI) return Avis::PAS_L_HEURE;
  if (!(g > G_CLAIR)) return Avis::PAS_DE_SOLEIL;
  return Avis::NETTOYER;
}

/** Batterie LiFePO4 12,8 V : la décision change seulement après 10 minutes, et avec deux seuils, pour ne pas osciller. */
class Batterie {
 public:
  bool economie = false;               // Wi-Fi coupé, pas de brosse
  void minute(double u) {              // une fois par minute
    if (isnan(u) || u < 5) { depuis = 0; return; }          // capteur muet : on ne change rien
    const bool veutChanger = economie ? u > 13.1 : u < 12.8;
    depuis = veutChanger ? depuis + 1 : 0;
    if (depuis >= 10) { economie = !economie; depuis = 0; }
  }

 private:
  int depuis = 0;
};
