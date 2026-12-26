/*
  ÉTATS DU BANC, SÉCURITÉS, VITESSE ET ÉNERGIE (logique pure, testée dans tests/test_volant.cpp)
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure manquante : jamais 0
constexpr bool mesure(float x) { return x == x; }

constexpr float limitePhase(int phase) { return phase == 1 ? 1000 : phase == 2 ? 1500 : phase == 3 ? 3000 : 0; }
constexpr float VITESSE_VIDE_MAX = 4560;                   // 24 V × 190 tr/min/V : consigne 100 %
constexpr float COURANT_MONTEE_A = 4.5f, COURANT_MAX_A = 8;                    // F1 = 10 A
constexpr float ALIM_COUPURE_V = 20, ALIM_RETOUR_V = 22, BUS_MAX_V = 28;
constexpr float SORTIE_MIN_V = 11.4f;                      // fin du maintien (essai E7)
constexpr float ROULEMENT_MAX = 60, MOTEUR_MAX = 70;
constexpr float RAMPE_PAR_S = 1.5f;                        // % de consigne par seconde : ≈ 45 s au moins pour 3 000 tr/min
constexpr float VITESSE_ARRET = 30;

// ================== TACHYMÈTRE (une marque par tour) ==================
constexpr uint32_t TOUR_MIN_US = 8000;                     // 7 500 tr/min : impossible avec ce moteur, donc parasite
struct Tachy {
  uint32_t dernierUs = 0;
  uint32_t periodes[4] = {};
  int n = 0, i = 0;
  bool vu = false;
};
constexpr void surTour(Tachy& t, uint32_t us) {
  const uint32_t p = us - t.dernierUs;
  if (t.vu && p < TOUR_MIN_US) return;
  t.dernierUs = us;
  if (!t.vu || p > 2000000) {                              // premier passage : pas encore de période
    t.vu = true;
    t.n = t.i = 0;
    return;
  }
  t.periodes[t.i] = p;
  t.i = (t.i + 1) % 4;
  if (t.n < 4) t.n++;
}
/** Vitesse en tr/min. Elle baisse d'elle-même si les tours tardent ; 0 après 2 s sans marque. */
constexpr float vitesse(const Tachy& t, uint32_t us) {
  const uint32_t silence = us - t.dernierUs;
  if (!t.vu || !t.n || silence > 2000000) return 0;
  uint32_t somme = 0;
  for (int k = 0; k < t.n; k++) somme += t.periodes[k];
  const float moyenne = (float)somme / t.n;
  return 60e6f / (silence > 1.5f * moyenne ? silence : moyenne);
}
/** Le disque ne peut pas s'arrêter d'un coup : 4 tours manqués à plus de 300 tr/min = capteur ou marque perdus. */
constexpr bool tachyPerdu(const Tachy& t, uint32_t us) {
  if (!t.vu || !t.n) return false;
  const uint32_t p = t.periodes[(t.i + 3) % 4];
  return p < 200000 && us - t.dernierUs > 4 * p + 20000;
}

constexpr float energieCinetique(float trMin, float j) {
  const float w = trMin * 0.1047198f;
  return 0.5f * j * w * w;
}

// ================== ÉTATS ==================
enum class Etat : uint8_t { Arret, Charge, Maintien, Coupure, RoueLibre, Freinage };
enum class Defaut : uint8_t { Aucun, Bouton, Survitesse, TachyPerdu, Bloque, Vibration, Temperature, Surtension, Surintensite, CapteurMuet, Clavier };

struct Entrees {
  bool boutonRelache = true;
  float trMin = 0;
  bool tachyPerdu = false;
  float alimV = 24, busV = 24, busA = 0, sortieV = 12;
  float vibrationG = 0;
  float roulementMax = 30, moteur = 30;                    // ABSENT = sonde pas encore réglée ou débranchée
};
struct Banc {
  Etat etat = Etat::Arret;
  Defaut defaut = Defaut::Aucun;
  bool arme = false;
  float cible = 0;                                         // tr/min
  float consigne = 0;                                      // % envoyé au contrôleur
  uint32_t bloqueMs = 0, vibreMs = 0, alimBasseMs = 0, alimBonneMs = 0, muetMs = 0, sondeMs = 0;    // temps cumulés
};

constexpr bool moteurPermis(const Banc& b) { return b.etat == Etat::Charge || b.etat == Etat::Maintien; }
constexpr bool freinSerre(const Banc& b) { return b.etat == Etat::Arret || b.etat == Etat::Freinage; }

constexpr void freiner(Banc& b) {
  b.consigne = 0;
  b.etat = Etat::Freinage;
}
constexpr void declencher(Banc& b, Defaut d) {
  if (b.defaut == Defaut::Aucun) b.defaut = d;
  b.arme = false;
  freiner(b);
}

/** Ce qui empêche d'armer ou de continuer. dtMs : temps depuis le dernier appel. */
constexpr Defaut verifier(Banc& b, const Entrees& e, float limite, float seuilG, uint32_t dtMs) {
  if (!e.boutonRelache) return Defaut::Bouton;
  if (e.trMin > limite * 1.05f) return Defaut::Survitesse;
  if (e.tachyPerdu) return Defaut::TachyPerdu;
  if (mesure(e.busV) && e.busV > BUS_MAX_V) return Defaut::Surtension;
  if (mesure(e.busA) && e.busA > COURANT_MAX_A) return Defaut::Surintensite;
  if ((mesure(e.roulementMax) && e.roulementMax > ROULEMENT_MAX) || (mesure(e.moteur) && e.moteur > MOTEUR_MAX)) return Defaut::Temperature;
  b.vibreMs = mesure(e.vibrationG) && e.vibrationG > seuilG ? b.vibreMs + dtMs : 0;
  if (b.vibreMs >= 300) return Defaut::Vibration;
  // Sans mesure de courant ou de vibration, on ne pousse pas un disque de 5 kg.
  b.muetMs = !mesure(e.busA) || !mesure(e.vibrationG) ? b.muetMs + dtMs : 0;
  if (b.muetMs >= 500 && b.etat != Etat::RoueLibre && b.etat != Etat::Coupure) return Defaut::CapteurMuet;
  b.sondeMs = !mesure(e.roulementMax) || !mesure(e.moteur) ? b.sondeMs + dtMs : 0;
  if (b.sondeMs >= 10000 && moteurPermis(b)) return Defaut::CapteurMuet;
  b.bloqueMs = moteurPermis(b) && b.consigne > 5 && e.trMin < VITESSE_ARRET ? b.bloqueMs + dtMs : 0;
  if (b.bloqueMs >= 4000) return Defaut::Bloque;           // rotor bloqué, moteur débranché ou tachymètre mal réglé
  return Defaut::Aucun;
}

/** À appeler toutes les 2 à 10 ms. */
constexpr void suivre(Banc& b, const Entrees& e, float limite, float seuilG, bool rechargeAuRetour, uint32_t dtMs) {
  if (b.etat != Etat::Arret) {
    const Defaut d = verifier(b, e, limite, seuilG, dtMs);
    if (d != Defaut::Aucun) declencher(b, d);
  } else if (!e.boutonRelache) {
    b.arme = false;
  }

  // Coupure : 4 ms sous 20 V, pour ignorer un parasite.
  b.alimBasseMs = e.alimV < ALIM_COUPURE_V ? b.alimBasseMs + dtMs : 0;
  b.alimBonneMs = e.alimV > ALIM_RETOUR_V ? b.alimBonneMs + dtMs : 0;
  if (moteurPermis(b) && b.alimBasseMs >= 4) {
    b.consigne = 0;
    b.etat = Etat::Coupure;
  }

  switch (b.etat) {
    case Etat::Charge:
    case Etat::Maintien: {
      const float but = b.cible > limite ? limite : b.cible;
      const float pas = RAMPE_PAR_S * dtMs * 1e-3f;
      const float plafond = but / VITESSE_VIDE_MAX * 100 + 10;                             // glissement du contrôleur : 10 % au plus
      if (e.busA > COURANT_MONTEE_A || e.trMin > but + 20) b.consigne -= 2 * pas;
      else if (e.trMin < but - 20 && b.consigne < plafond) b.consigne += pas;
      if (b.consigne < 0) b.consigne = 0;
      b.etat = e.trMin >= but - 50 && e.trMin > 0 ? Etat::Maintien : Etat::Charge;
      break;
    }
    case Etat::Coupure:
      if (b.alimBonneMs >= 1000) {
        if (rechargeAuRetour) b.etat = Etat::Charge;
        else freiner(b);
      } else if (e.sortieV < SORTIE_MIN_V) {
        freiner(b);
      }
      break;
    case Etat::RoueLibre:
    case Etat::Freinage:
      if (e.trMin < VITESSE_ARRET && !e.tachyPerdu) b.etat = Etat::Arret;
      break;
    case Etat::Arret: b.consigne = 0; break;
  }
}

/** Armer (touche a) : à l'arrêt complet, tous les capteurs présents. nullptr = armé, sinon la raison du refus. */
constexpr const char* armer(Banc& b, const Entrees& e, float seuilG) {
  if (b.etat != Etat::Arret || e.trMin > 0) return "le disque tourne encore";
  if (!e.boutonRelache) return "bouton d'arrêt enfoncé";
  if (!(e.alimV > ALIM_RETOUR_V)) return "alimentation 24 V absente (S1 ?)";
  if (!mesure(e.busA)) return "INA226 muet";
  if (!mesure(e.sortieV)) return "INA219 muet";
  if (!mesure(e.vibrationG) || e.vibrationG > seuilG / 2) return "MPU-6050 muet, ou déjà des vibrations";
  if (!mesure(e.roulementMax) || !mesure(e.moteur)) return "sonde de température absente ou pas réglée (touche o)";
  if (e.roulementMax > ROULEMENT_MAX - 10 || e.moteur > MOTEUR_MAX - 10) return "encore trop chaud";
  b = Banc{};
  b.arme = true;
  return nullptr;
}
constexpr bool demarrer(Banc& b, float cible) {
  if (!b.arme || b.etat != Etat::Arret) return false;
  b.cible = cible;
  b.consigne = 0;
  b.bloqueMs = 0;
  b.etat = Etat::Charge;
  return true;
}

// ================== PERTES EN ROUE LIBRE (essai E5) ==================
/** Puissance perdue entre deux vitesses (W) : énergie perdue ÷ durée. */
constexpr float pertes(float tr1, float tr2, float dureeS, float j) {
  return dureeS > 0 ? (energieCinetique(tr1, j) - energieCinetique(tr2, j)) / dureeS : ABSENT;
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::Arret: return "ARRET";
    case Etat::Charge: return "CHARGE";
    case Etat::Maintien: return "MAINTIEN";
    case Etat::Coupure: return "COUPURE";
    case Etat::RoueLibre: return "ROUE_LIBRE";
    case Etat::Freinage: return "FREINAGE";
  }
  return "?";
}
constexpr const char* nomDefaut(Defaut d) {
  switch (d) {
    case Defaut::Aucun: return "";
    case Defaut::Bouton: return "bouton d'arrêt";
    case Defaut::Survitesse: return "survitesse";
    case Defaut::TachyPerdu: return "tachymètre perdu en marche";
    case Defaut::Bloque: return "consigne sans rotation";
    case Defaut::Vibration: return "vibrations";
    case Defaut::Temperature: return "température";
    case Defaut::Surtension: return "bus > 28 V";
    case Defaut::Surintensite: return "courant > 8 A";
    case Defaut::CapteurMuet: return "capteur muet (INA226, MPU-6050 ou sonde)";
    case Defaut::Clavier: return "arrêt au clavier";
  }
  return "?";
}
