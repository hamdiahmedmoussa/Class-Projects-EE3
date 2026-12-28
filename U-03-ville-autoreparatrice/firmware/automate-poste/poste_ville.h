/*
  UN AUTOMATE DE LA VILLE (logique pure, testée dans firmware/tests/test_poste_ville.cpp)
  Mêmes règles que logiciel/ville/reseau.py. Trois rôles : A (K1, K2), B (K5, K4), C (K3).

  Organe 0 de A et de B = disjoncteur : il se protège SEUL, même si le Wi-Fi est coupé.
  Carte mémoire Modbus :
    bobines 0-1    organes (1 = fermé)            bobine 2      effacer les indicateurs de défaut
    registre 0     seuil (mA, 1000 à 1500)        registre 1    attente avant réenclenchement (ms, 300 à 2000)
    mesures 0-1    courants signés (mA)           mesures 2-3   tensions (mV)
    mesure 4       bit 0, 1 = défaut vu ; bit 4 = verrouillé      mesure 5   nombre de déclenchements
  Il n'existe AUCUNE commande pour créer un défaut.
*/
#pragma once
#include <stddef.h>
#include <stdint.h>

constexpr int SOUS_TENSION_MV = 6000, COUPURE_MAX_MA = 1000, SURVEILLANCE_MS = 2000;
constexpr int MESURES_DE_SUITE = 3;                        // 3 ms au-dessus du seuil : un pic isolé ne déclenche pas
constexpr int valeurAbsolue(int x) { return x < 0 ? -x : x; }

enum class Refus : uint8_t { Aucun, CourantDeDefaut, DejaAlimente, Verrouille, DeuxCotes };
constexpr const char* nomRefus(Refus r) {
  const char* const noms[] = {"", "un interrupteur ne coupe pas un courant de défaut", "quartier déjà alimenté par l'autre poste",
                              "disjoncteur verrouillé : isoler d'abord le défaut", "les deux côtés sont sous tension"};
  return noms[(int)r];
}

struct Poste {
  int organes = 2;                                         // 1 pour l'automate C
  bool disjoncteur = true;                                 // faux pour C
  bool fermes[2] = {true, true};
  uint16_t seuil = 1200, tempo = 500;
  int courants[2] = {}, tensions[2] = {};
  bool vus[2] = {};
  uint8_t suite[2] = {};
  bool verrouille = false;
  uint16_t declenchements = 0;
  int attenteMs = -1;                                      // avant le réenclenchement ; -1 = aucun prévu
  int surveillanceMs = 0;                                  // juste après une fermeture : le prochain défaut verrouille
};
constexpr Poste posteC() {
  Poste p;
  p.organes = 1;
  p.disjoncteur = false;
  p.fermes[0] = p.fermes[1] = false;                       // K3 est ouvert en temps normal
  return p;
}

/** Toutes les millisecondes, après la mesure des courants. */
constexpr void etape(Poste& p) {
  for (int i = 0; i < p.organes; i++) {
    p.suite[i] = valeurAbsolue(p.courants[i]) > p.seuil ? (p.suite[i] < 250 ? p.suite[i] + 1 : 250) : 0;
    if (p.suite[i] >= MESURES_DE_SUITE) p.vus[i] = true;
  }
  if (!p.disjoncteur) return;
  if (p.fermes[0] && p.suite[0] >= MESURES_DE_SUITE) {
    p.fermes[0] = false;
    p.suite[0] = 0;
    p.declenchements++;
    if (p.surveillanceMs > 0) {                            // déjà refermé une fois : le défaut est permanent
      p.verrouille = true;
      p.surveillanceMs = 0;
    } else {
      p.attenteMs = p.tempo;
    }
    return;
  }
  if (p.attenteMs > 0) {
    if (--p.attenteMs == 0) {
      p.attenteMs = -1;
      p.fermes[0] = true;
      p.surveillanceMs = SURVEILLANCE_MS;
    }
  } else if (p.surveillanceMs > 0 && --p.surveillanceMs == 0) {
    p.vus[0] = p.vus[1] = false;                           // le défaut était fugitif : on oublie
  }
}

/** La SEULE fonction qui obéit à un ordre venu du réseau. */
constexpr Refus manoeuvrer(Poste& p, int i, bool fermer) {
  const bool tete = i == 0 && p.disjoncteur;
  if (!fermer) {
    if (!p.fermes[i] && !tete) return Refus::Aucun;
    if (!tete && valeurAbsolue(p.courants[i]) > COUPURE_MAX_MA) return Refus::CourantDeDefaut;
    p.fermes[i] = false;
    if (tete) {
      p.attenteMs = -1;
      p.surveillanceMs = 0;
    }
    return Refus::Aucun;
  }
  if (p.fermes[i]) return Refus::Aucun;
  if (tete) {
    if (p.tensions[0] > SOUS_TENSION_MV) return Refus::DejaAlimente;
    if (p.verrouille && p.fermes[1]) return Refus::Verrouille;
    p.verrouille = false;
    p.attenteMs = -1;
    p.surveillanceMs = SURVEILLANCE_MS;
  } else if (p.tensions[0] > SOUS_TENSION_MV && p.tensions[1] > SOUS_TENSION_MV) {
    return Refus::DeuxCotes;
  }
  p.fermes[i] = true;
  p.suite[i] = 0;
  return Refus::Aucun;
}

// ================== MODBUS TCP ==================
constexpr uint16_t lire16(const uint8_t* t) { return (uint16_t)(t[0] << 8 | t[1]); }
constexpr void ecrire16(uint8_t* t, uint16_t v) {
  t[0] = (uint8_t)(v >> 8);
  t[1] = (uint8_t)v;
}
constexpr uint16_t entree(const Poste& p, int a) {
  if (a < 2) return (uint16_t)p.courants[a];
  if (a < 4) return (uint16_t)p.tensions[a - 2];
  if (a == 4) return (uint16_t)(p.vus[0] | p.vus[1] << 1 | p.verrouille << 4);
  return p.declenchements;
}
constexpr size_t exception(const uint8_t* t, uint8_t* r, uint8_t code) {
  for (int i = 0; i < 8; i++) r[i] = t[i];
  ecrire16(r + 4, 3);
  r[7] = t[7] | 0x80;
  r[8] = code;                                             // 1 fonction, 2 adresse, 3 valeur ou manœuvre refusée
  return 9;
}
/** Traite UNE trame complète. Renvoie la taille de la réponse (r : 32 octets au moins), 0 si la trame est illisible. */
constexpr size_t traiterTrame(Poste& p, const uint8_t* t, size_t n, uint8_t* r, Refus* refus = nullptr) {
  if (refus) *refus = Refus::Aucun;
  if (n < 8 || lire16(t + 2) != 0 || lire16(t + 4) != n - 6) return 0;
  const uint8_t f = t[7];
  if (f != 1 && f != 3 && f != 4 && f != 5 && f != 6) return exception(t, r, 1);   // pas d'écriture multiple
  if (n != 12) return exception(t, r, 3);
  const uint16_t a = lire16(t + 8), v = lire16(t + 10);
  for (int i = 0; i < 12; i++) r[i] = t[i];
  if (f == 1 || f == 3 || f == 4) {
    const int taille = f == 1 ? 3 : f == 3 ? 2 : 6;
    if (v == 0 || v > 125) return exception(t, r, 3);
    if (a + v > taille) return exception(t, r, 2);
    if (f == 1) {
      const bool bobines[3] = {p.fermes[0], p.organes > 1 && p.fermes[1], false};
      r[8] = 1;
      r[9] = 0;
      for (int i = 0; i < v; i++) r[9] |= bobines[a + i] << i;
      ecrire16(r + 4, 4);
      return 10;
    }
    r[8] = (uint8_t)(2 * v);
    for (int i = 0; i < v; i++) ecrire16(r + 9 + 2 * i, f == 4 ? entree(p, a + i) : a + i == 0 ? p.seuil : p.tempo);
    ecrire16(r + 4, (uint16_t)(3 + 2 * v));
    return 9 + 2 * v;
  }
  if (f == 5) {
    if (v != 0xFF00 && v != 0) return exception(t, r, 3);
    if (a == 2) {
      p.vus[0] = p.vus[1] = false;
    } else if (a < p.organes) {
      const Refus x = manoeuvrer(p, a, v != 0);
      if (refus) *refus = x;
      if (x != Refus::Aucun) return exception(t, r, 3);
    } else {
      return exception(t, r, 2);
    }
    return 12;
  }
  if (a > 1) return exception(t, r, 2);
  if (a == 0 ? v < 1000 || v > 1500 : v < 300 || v > 2000) return exception(t, r, 3);
  (a == 0 ? p.seuil : p.tempo) = v;
  return 12;
}

// ================== INA219 (shunt 0,1 ohm) ==================
constexpr int courantIna219(uint16_t brut) { return (int16_t)brut / 10; }                    // 10 µV par pas → 0,1 mA
constexpr int tensionIna219(uint16_t brut) { return (brut >> 3) * 4; }                       // 4 mV par pas
