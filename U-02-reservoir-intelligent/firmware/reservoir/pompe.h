/*
  LA MACHINE À ÉTATS DE LA POMPE (logique pure, testée dans tests/test_reservoir.cpp)

  etapePompe() est appelée une fois par seconde. Elle ne touche à aucune broche : elle répond
  seulement « relais fermé » ou « relais ouvert ». Les flotteurs coupent AUSSI le relais par le
  câblage, même si ce programme est bloqué.

    ARRET_NUIT ──(panneau à vide assez haut)──► ESSAI_DEMARRAGE ──(15 s, puissance et débit bons)──► POMPAGE
        ▲                                            │ échec                                            │
        └──────────── PAUSE (10 min) ◄───────────────┴──────────(plein, soleil faible, débit nul)◄──────┘
    DEFAUT : flotteur bas, capteur absent ou 3 échecs de suite. Attend un acquittement.

  Un démarrage raté par MANQUE DE SOLEIL ne compte pas comme un échec : sinon la pompe se
  mettrait en défaut chaque matin. On reconnaît ce cas parce que la tension du panneau s'écroule
  dès que la pompe tire du courant.
*/
#pragma once
#include <stdint.h>

enum class Etat : uint8_t { ArretNuit, EssaiDemarrage, Pompage, Pause, Defaut };
enum class Cause : uint8_t {
  Aucune, MiseEnRoute, Plein, FlotteurHaut, SoleilFaible, DebitNul, PompeNeTirePas,
  ArretForce, FlotteurBas, CapteurNiveau, CapteurEnergie, TroisEchecs
};

struct ReglagesPompe {
  float tensionDemarrageV;     // panneau à vide : en dessous, pas la peine d'essayer
  float puissanceMinW;         // en dessous, la pompe ne monte pas d'eau
  float debitMinLmin;          // en dessous, on considère le débit comme nul
  float niveauArretPct;        // 90 %
  float niveauReprisePct;      // 80 %
  uint32_t dureeEssaiS;        // 15 s
  uint32_t dureeMauvaisS;      // 10 s de débit nul ou de puissance trop faible → arrêt
  uint32_t antiCycleS;         // 600 s entre un arrêt et le démarrage suivant
  int echecsMax;               // 3
};

struct EntreesPompe {
  bool niveauValide;
  float niveauPct;
  bool noeudA;                 // vrai = flotteur haut fermé (réservoir pas plein)
  bool noeudB;                 // vrai = flotteurs haut ET bas fermés (ils sont en série)
  bool energieValide;
  float tensionV;
  float puissanceW;
  float debitLmin;             // débitmètre n°1
  bool arretForce;             // demandé sur la page
};

struct Pompe {
  Etat etat = Etat::Pause;     // au démarrage de l'ESP32 : on attend l'anti-cycle, comme après un arrêt
  Cause cause = Cause::MiseEnRoute;
  uint32_t dansEtatS = 0;
  uint32_t mauvaisS = 0;
  int echecs = 0;
  bool plein = false;          // hystérésis : vrai de 90 % jusqu'au retour sous 80 %
};

constexpr bool relaisFerme(const Pompe& p) { return p.etat == Etat::EssaiDemarrage || p.etat == Etat::Pompage; }

constexpr void changerEtat(Pompe& p, Etat e, Cause c) {
  p.etat = e;
  p.cause = c;
  p.dansEtatS = 0;
  p.mauvaisS = 0;
}

/** Cause qui interdit de pomper et demande un acquittement (Aucune si tout va bien). */
constexpr Cause causeDefaut(const EntreesPompe& e) {
  // Si le flotteur haut est ouvert, le nœud B est à 0 lui aussi : on ne peut rien dire du flotteur bas.
  if (e.noeudA && !e.noeudB) return Cause::FlotteurBas;
  if (!e.niveauValide) return Cause::CapteurNiveau;
  if (!e.energieValide) return Cause::CapteurEnergie;
  return Cause::Aucune;
}

/** Une seconde de plus. */
constexpr void etapePompe(Pompe& p, const EntreesPompe& e, const ReglagesPompe& r) {
  p.dansEtatS++;

  if (!e.noeudA || (e.niveauValide && e.niveauPct >= r.niveauArretPct)) p.plein = true;
  else if (e.niveauValide && e.niveauPct < r.niveauReprisePct) p.plein = false;

  if (p.etat == Etat::Defaut) return;            // seul acquitter() en sort

  const Cause defaut = causeDefaut(e);
  if (defaut != Cause::Aucune) return changerEtat(p, Etat::Defaut, defaut);

  if (relaisFerme(p)) {
    if (e.arretForce) return changerEtat(p, Etat::Pause, Cause::ArretForce);
    if (p.plein) return changerEtat(p, Etat::Pause, e.noeudA ? Cause::Plein : Cause::FlotteurHaut);

    const bool puissanceOk = e.puissanceW >= r.puissanceMinW;
    const bool debitOk = e.debitLmin >= r.debitMinLmin;
    p.mauvaisS = (puissanceOk && debitOk) ? 0 : p.mauvaisS + 1;

    if (p.mauvaisS >= r.dureeMauvaisS) {
      // Panneau encore haut alors que la pompe est branchée : elle ne tire rien (à sec, fil coupé, relais collé ouvert).
      const bool soleilFaible = !puissanceOk && e.tensionV < r.tensionDemarrageV;
      if (soleilFaible) return changerEtat(p, Etat::Pause, Cause::SoleilFaible);
      if (++p.echecs >= r.echecsMax) return changerEtat(p, Etat::Defaut, Cause::TroisEchecs);
      return changerEtat(p, Etat::Pause, puissanceOk ? Cause::DebitNul : Cause::PompeNeTirePas);
    }
    if (p.etat == Etat::EssaiDemarrage && p.dansEtatS >= r.dureeEssaiS && p.mauvaisS == 0) {
      p.echecs = 0;
      changerEtat(p, Etat::Pompage, Cause::Aucune);
    }
    return;
  }

  if (p.etat == Etat::Pause) {
    if (p.dansEtatS >= r.antiCycleS && !p.plein && !e.arretForce) changerEtat(p, Etat::ArretNuit, Cause::Aucune);
    return;
  }

  // ArretNuit : le relais est ouvert, la tension lue est donc celle du panneau à vide.
  if (p.plein) return changerEtat(p, Etat::Pause, e.noeudA ? Cause::Plein : Cause::FlotteurHaut);
  if (e.arretForce) return changerEtat(p, Etat::Pause, Cause::ArretForce);
  if (e.tensionV >= r.tensionDemarrageV) changerEtat(p, Etat::EssaiDemarrage, Cause::Aucune);
}

/** Acquitter un défaut : on repart en pause (anti-cycle complet). Refusé tant que la cause est présente. */
constexpr bool acquitter(Pompe& p, const EntreesPompe& e) {
  if (p.etat != Etat::Defaut) return true;
  if (causeDefaut(e) != Cause::Aucune) return false;
  p.echecs = 0;
  changerEtat(p, Etat::Pause, Cause::MiseEnRoute);
  return true;
}

/**
 * Vrai si une minuterie simple (8 h - 16 h, sans capteur) ferait tourner la pompe en ce moment
 * alors que nous l'avons arrêtée : réservoir plein ou cuve basse vide. heure = -1 si inconnue.
 */
constexpr bool marcheAVideEvitee(const Pompe& p, const EntreesPompe& e, int heure) {
  if (heure < 8 || heure >= 16 || relaisFerme(p)) return false;
  return p.plein || (e.noeudA && !e.noeudB);
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::ArretNuit: return "En attente de soleil";
    case Etat::EssaiDemarrage: return "Essai de démarrage";
    case Etat::Pompage: return "La pompe remplit le réservoir";
    case Etat::Pause: return "Pompe en pause";
    case Etat::Defaut: return "Défaut : pompe arrêtée";
  }
  return "?";
}
constexpr const char* nomCause(Cause c) {
  switch (c) {
    case Cause::Aucune: return "";
    case Cause::MiseEnRoute: return "mise en route, attente de 10 min";
    case Cause::Plein: return "réservoir plein";
    case Cause::FlotteurHaut: return "flotteur haut déclenché";
    case Cause::SoleilFaible: return "pas assez de soleil";
    case Cause::DebitNul: return "la pompe tourne mais aucun débit";
    case Cause::PompeNeTirePas: return "la pompe ne consomme rien";
    case Cause::ArretForce: return "arrêt demandé sur la page";
    case Cause::FlotteurBas: return "cuve basse vide";
    case Cause::CapteurNiveau: return "capteur de niveau absent";
    case Cause::CapteurEnergie: return "mesure électrique absente";
    case Cause::TroisEchecs: return "3 démarrages ratés de suite";
  }
  return "?";
}
