/*
  LES KILOWATTHEURES, LA DATE ET LA FACTURE (sans rien qui dépende de l'ESP32 : tests/test_facture.cpp)
  Les dates sont en secondes depuis 1970, à l'heure de Djibouti. 0 = heure inconnue.
*/
#pragma once
#include <stdint.h>
#include "signatures.h"

// ================== DATES ==================
constexpr long joursDepuis1970(int annee, int mois, int jour) {
  annee -= mois <= 2;
  const int siecle = annee / 400, an = annee - siecle * 400;
  const int jourAn = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
  return siecle * 146097L + an * 365 + an / 4 - an / 100 + jourAn - 719468;
}
struct Date {
  int annee = 0, mois = 0, jour = 0;
};
constexpr Date dateDepuisJours(long z) {
  z += 719468;
  const long siecle = z / 146097, r = z - siecle * 146097;
  const long an = (r - r / 1460 + r / 36524 - r / 146096) / 365, j = r - (365 * an + an / 4 - an / 100), m = (5 * j + 2) / 153;
  Date d;
  d.jour = (int)(j - (153 * m + 2) / 5 + 1);
  d.mois = (int)(m < 10 ? m + 3 : m - 9);
  d.annee = (int)(an + siecle * 400 + (d.mois <= 2));
  return d;
}
constexpr int64_t HEURE_PLAUSIBLE = joursDepuis1970(2026, 1, 1) * 86400LL;
constexpr long jourDe(int64_t t) { return (long)(t / 86400); }

/** Premier jour du cycle de facturation en cours. jourReleve : 1 à 28. */
constexpr long debutCycle(long jour, int jourReleve) {
  Date d = dateDepuisJours(jour);
  if (d.jour < jourReleve && --d.mois == 0) {
    d.mois = 12;
    d.annee--;
  }
  return joursDepuis1970(d.annee, d.mois, jourReleve);
}
constexpr long finCycle(long jour, int jourReleve) { return debutCycle(debutCycle(jour, jourReleve) + 31, jourReleve); }

// ================== GRILLE TARIFAIRE ==================
/**
  ⚠️ LA VRAIE GRILLE D'EdD EST À RECOPIER D'UNE FACTURE. Par défaut : un prix unique de 50 FDJ/kWh (estimation).
  Chaque tranche a son prix, et seuls les kWh de la tranche sont payés à ce prix (à vérifier sur la facture).
*/
constexpr int NB_TRANCHES = 4;
struct Grille {
  float jusqua[NB_TRANCHES] = {};              // kWh ; 0 = sans limite (dernière tranche)
  float prix[NB_TRANCHES] = {50};              // FDJ par kWh
  float abonnement = 0;                        // FDJ par cycle
  float taxePourcent = 0;                      // sur le total
};
constexpr bool grilleValide(const Grille& g) {
  float avant = 0;
  for (int i = 0; i < NB_TRANCHES; i++) {
    if (!(g.prix[i] > 0 && g.prix[i] <= 1000)) return false;   // un prix oublié rendrait la tranche gratuite
    if (g.jusqua[i] == 0) return g.abonnement >= 0 && g.abonnement <= 1e6f && g.taxePourcent >= 0 && g.taxePourcent <= 100;
    if (!(g.jusqua[i] > avant)) return false;  // les limites doivent monter
    avant = g.jusqua[i];
  }
  return false;                                // la dernière tranche doit être sans limite
}
/** Montant de la facture (FDJ). */
constexpr double montant(double kwh, const Grille& g) {
  double total = g.abonnement, avant = 0;
  for (int i = 0; i < NB_TRANCHES && kwh > avant; i++) {
    const double fin = g.jusqua[i] == 0 || kwh < g.jusqua[i] ? kwh : g.jusqua[i];
    total += (fin - avant) * g.prix[i];
    if (g.jusqua[i] == 0) break;
    avant = fin;
  }
  return total * (1 + g.taxePourcent / 100);
}

// ================== COMPTEURS ==================
struct Compteurs {
  double total = 0, jour = 0, cycle = 0;       // kWh
  long dateJour = 0, dateCycle = 0;            // jours depuis 1970 ; 0 = heure encore inconnue
  uint32_t mesureS = 0;                        // secondes mesurées aujourd'hui
  bool complet = false;                        // mesuré depuis minuit
  float jours[7] = {};                         // kWh des derniers jours complets, le plus récent d'abord
  int nbJours = 0;
  float prevu[3] = {};                         // facture prévue aux 10e, 20e et 25e jours (essai T11)
};
/** Ce qui vient de se terminer, à écrire dans les fichiers. */
struct Fin {
  bool jour = false, cycle = false;
  long date = 0, cycleDebut = 0, cycleFin = 0;
  double kwhJour = 0, kwhCycle = 0;
  uint32_t mesureS = 0;
  float prevu[3] = {};
};
constexpr void ajouterEnergie(Compteurs& c, double kwh, float dureeS) {
  c.total += kwh;
  c.jour += kwh;
  c.cycle += kwh;
  c.mesureS += (uint32_t)(dureeS + 0.5f);
}
/** Change de jour et de cycle. Une horloge mal réglée ne doit pas effacer des kWh sans raison. */
constexpr Fin suivreDate(Compteurs& c, int64_t t, int jourReleve) {
  Fin f;
  if (t < HEURE_PLAUSIBLE) return f;
  const long jour = jourDe(t), debut = debutCycle(jour, jourReleve);
  if (c.dateJour && jour > c.dateJour) {
    f.jour = true;
    f.date = c.dateJour;
    f.kwhJour = c.jour;
    f.mesureS = c.mesureS;
    if (c.complet) {                           // le jour de l'installation ne compte pas dans la moyenne
      for (int i = 6; i > 0; i--) c.jours[i] = c.jours[i - 1];
      c.jours[0] = (float)c.jour;
      if (c.nbJours < 7) c.nbJours++;
    }
    c.complet = jour == c.dateJour + 1;        // boîtier débranché plusieurs jours : aujourd'hui est incomplet
    c.jour = 0;
    c.mesureS = 0;
  } else if (jour != c.dateJour) {
    c.complet = false;                         // première mise à l'heure, ou horloge reculée
  }
  c.dateJour = jour;
  if (c.dateCycle && debut > c.dateCycle) {
    f.cycle = true;
    f.cycleDebut = c.dateCycle;
    f.cycleFin = debut;
    f.kwhCycle = c.cycle;
    for (int i = 0; i < 3; i++) {
      f.prevu[i] = c.prevu[i];
      c.prevu[i] = 0;
    }
    c.cycle = 0;
  }
  c.dateCycle = debut;
  return f;
}
constexpr void nouveauJour(Appareils& l, bool nouveauCycle) {
  for (Appareil& a : l.liste) {
    a.kwhJour = 0;
    if (nouveauCycle) a.kwhCycle = 0;
  }
}

// ================== PRÉVISION ==================
/** Moyenne des derniers jours (kWh par jour), 0 si aucune. */
constexpr double moyenneJours(const Compteurs& c) {
  double s = 0;
  for (int i = 0; i < c.nbJours; i++) s += c.jours[i];
  return c.nbJours ? s / c.nbJours : 0;
}
struct Prevision {
  bool ok = false;                             // faux : pas d'heure, ou moins d'une heure de mesures
  bool provisoire = false;                     // aucun jour complet : calculée sur aujourd'hui seulement
  double kwh = 0, facture = 0, joursRestants = 0;
};
constexpr Prevision prevoirFacture(const Compteurs& c, int64_t t, int jourReleve, const Grille& g) {
  Prevision p;
  if (t < HEURE_PLAUSIBLE) return p;
  p.provisoire = c.nbJours == 0;
  if (p.provisoire && c.mesureS < 3600) return p;
  const double parJour = p.provisoire ? c.jour * 86400 / c.mesureS : moyenneJours(c);
  p.joursRestants = finCycle(jourDe(t), jourReleve) - t / 86400.0;
  p.kwh = c.cycle + parJour * p.joursRestants;
  p.facture = montant(p.kwh, g);
  p.ok = true;
  return p;
}
/** Garde la prévision des 10e, 20e et 25e jours du cycle, pour la comparer à la vraie facture. */
constexpr void noterPrevision(Compteurs& c, int64_t t, const Prevision& p) {
  if (!p.ok || !c.dateCycle) return;
  const long rang = jourDe(t) - c.dateCycle + 1;
  const int jours[3] = {10, 20, 25};
  for (int i = 0; i < 3; i++) if (rang == jours[i] && c.prevu[i] == 0) c.prevu[i] = (float)p.facture;
}

// ================== ALERTES ==================
enum Alerte : uint8_t { PUISSANCE = 1, APPAREIL_LONG = 2, JOUR_ANORMAL = 4, HORLOGE = 8 };
struct Surveillance {
  int fortS = 0;
};
constexpr uint8_t verifierAlertes(Surveillance& s, const Compteurs& c, const Appareils& l, float puissance, float puissanceMax, bool heureOk, float dureeS) {
  s.fortS = puissanceMax > 0 && puissance > puissanceMax ? s.fortS + (int)(dureeS + 0.5f) : 0;
  uint8_t a = 0;
  if (s.fortS >= 60) a |= PUISSANCE;
  for (const Appareil& x : l.liste) if (x.allume && x.dureeMaxMin && x.allumeS > x.dureeMaxMin * 60u) a |= APPAREIL_LONG;
  if (c.nbJours >= 3 && c.jour > 1.5 * moyenneJours(c) && c.jour > 0.5) a |= JOUR_ANORMAL;
  if (!heureOk) a |= HORLOGE;
  return a;
}

// ================== MAISON IMAGINAIRE ==================
/** Puissance d'une maison à l'instant t : clim, chauffe-eau, réfrigérateur, et 60 W de petits appareils. */
struct Maison {
  float p = 0, q = 0;
  bool clim = false, chauffeEau = false, frigo = false;
};
constexpr float CLIM_W = 1200, CHAUFFE_EAU_W = 1500, FRIGO_W = 120;
constexpr Maison simulerMaison(int64_t t) {
  const long s = (long)(t % 86400), m = s / 60;
  const bool chaud = (m >= 13 * 60 && m < 17 * 60) || m >= 20 * 60 || m < 5 * 60;
  Maison x;
  x.clim = chaud && m % 30 < 20;
  x.chauffeEau = m >= 367 && m < 367 + 80;     // 6 h 07 à 7 h 27
  x.frigo = (m + 3) % 41 < 15;
  const bool picClim = x.clim && s % 1800 < 2, picFrigo = x.frigo && (s + 180) % 2460 < 1;
  const float bruit = 1 + 0.004f * (float)((s * 7919) % 5 - 2);
  x.p = (60 + (x.clim ? CLIM_W : 0) + (x.chauffeEau ? CHAUFFE_EAU_W : 0) + (x.frigo ? FRIGO_W : 0)) * bruit + (picClim ? 2500 : 0) + (picFrigo ? 600 : 0);
  x.q = 20 + (x.clim ? 700 : 0) + (x.frigo ? 90 : 0);
  return x;
}
