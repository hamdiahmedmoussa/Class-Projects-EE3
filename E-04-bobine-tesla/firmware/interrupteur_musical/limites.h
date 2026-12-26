/*
  LIMITES DE SÉCURITÉ ET ARMEMENT (logique pure, testée dans tests/test_interrupteur.cpp)
  Toutes les limites sont ICI. Ne jamais les augmenter sans l'accord d'un encadrant : elles protègent les
  transistors, et le limiteur matériel (74HC123, 200 µs) n'est qu'une deuxième barrière.
*/
#pragma once
#include <stdint.h>

constexpr uint32_t TON_MAX_US = 150, TON_MIN_US = 10;      // sous 10 µs : 3 cycles à 300 kHz, inutile
constexpr float RAPPORT_CYCLIQUE_MAX = 0.10f;
constexpr int NOTE_GRAVE = 36, NOTE_AIGUE = 84;                // 65 à 1 047 Hz
constexpr float FREQUENCE_MAX = 1050;
constexpr int VOIX_MAX = 2;
constexpr uint32_t DELAI_SANS_MIDI_MS = 2000;
constexpr uint32_t ARMEMENT_MAX_MS = 180000;               // 3 min, puis on laisse refroidir (essai E9)

// ================== GARDE : la dernière barrière du programme ==================
/*
  Un « réservoir » de temps : il se remplit de 0,1 µs par microseconde et chaque rafale le vide de sa
  durée. Quelle que soit la source (audio, MIDI, erreur de calcul), le rapport cyclique ne peut donc pas
  dépasser 10 % en moyenne.
*/
struct Garde {
  float reserveUs = 0;
  uint32_t derniereUs = 0;             // dernier calcul
  uint32_t finUs = 0;                  // fin de la dernière rafale
  uint32_t dureeUs = 0;
};

/** Durée réellement permise pour une rafale demandée maintenant (0 = refusée). */
constexpr uint32_t permettre(Garde& g, uint32_t demandeUs, uint32_t maintenant) {
  g.reserveUs += (uint32_t)(maintenant - g.derniereUs) * RAPPORT_CYCLIQUE_MAX;
  g.derniereUs = maintenant;
  if (g.reserveUs > 2 * TON_MAX_US) g.reserveUs = 2 * TON_MAX_US;      // au plus deux rafales d'avance (deux voix)
  if (g.dureeUs && (int32_t)(maintenant - g.finUs) < (int32_t)(2 * g.dureeUs)) return 0;   // au moins 2 × T_on de silence
  uint32_t t = demandeUs > TON_MAX_US ? TON_MAX_US : demandeUs;
  if (t > g.reserveUs) t = (uint32_t)g.reserveUs;
  if (t < TON_MIN_US) return 0;
  g.reserveUs -= t;
  g.dureeUs = t;
  g.finUs = maintenant + t;
  return t;
}

/** T_on pour que toutes les voix ensemble restent sous 10 %. sommeHz : somme de leurs fréquences. */
constexpr uint32_t limiterTon(float tonUs, float sommeHz) {
  float t = tonUs;
  if (t > TON_MAX_US) t = TON_MAX_US;
  if (sommeHz > 0 && t > RAPPORT_CYCLIQUE_MAX * 1e6f / sommeHz) t = RAPPORT_CYCLIQUE_MAX * 1e6f / sommeHz;
  return t < TON_MIN_US ? 0 : (uint32_t)t;
}

// ================== ARMEMENT ==================
/*
  DESARME ──(clé tournée de « arrêt » à « marche », bouton d'arrêt relâché)──► ARME
  Le moindre problème → ARRET. Pour repartir : clé sur « arrêt », puis de nouveau sur « marche ».
*/
enum class Etat : uint8_t { Desarme, Arme, Arret };
enum class Raison : uint8_t { Aucune, Bouton, Cle, DureeMax, CleDejaTournee };

struct Armement {
  Etat etat = Etat::Desarme;
  Raison raison = Raison::Aucune;
  bool cleVueArret = false;            // allumer la carte clé tournée ne doit PAS armer
  uint32_t armeDepuisMs = 0;
};

constexpr void suivreArmement(Armement& a, bool cleMarche, bool arretRelache, uint32_t maintenant) {
  const bool etaitArme = a.etat == Etat::Arme;
  if (!cleMarche) {
    a.cleVueArret = true;
    a.etat = Etat::Desarme;
    a.raison = Raison::Aucune;
    return;
  }
  if (!arretRelache) {
    a.etat = Etat::Arret;
    a.raison = Raison::Bouton;
    a.cleVueArret = false;
    return;
  }
  if (etaitArme) {
    if (maintenant - a.armeDepuisMs < ARMEMENT_MAX_MS) return;
    a.etat = Etat::Arret;
    a.raison = Raison::DureeMax;
    a.cleVueArret = false;
    return;
  }
  if (a.etat == Etat::Desarme) {
    if (!a.cleVueArret) {
      a.etat = Etat::Arret;
      a.raison = Raison::CleDejaTournee;
      return;
    }
    a.etat = Etat::Arme;
    a.armeDepuisMs = maintenant;
    a.cleVueArret = false;
  }
}

constexpr const char* nomRaison(Raison r) {
  switch (r) {
    case Raison::Aucune: return "";
    case Raison::Bouton: return "bouton d'arrêt appuyé, ou fil coupé";
    case Raison::Cle: return "clé";
    case Raison::DureeMax: return "3 minutes de marche : laisser refroidir";
    case Raison::CleDejaTournee: return "clé déjà tournée à l'allumage";
  }
  return "?";
}
