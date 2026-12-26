/*
  ÉTATS, SÉCURITÉS, CHAUFFE ET SOUFFLANTE (logique pure, testée dans tests/test_sable.cpp)
  La vraie dernière barrière est MATÉRIELLE : thermostat REX-C100 + contacteur, réglé à 650 °C, sans ce programme.
*/
#pragma once
#include <stddef.h>
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure manquante : jamais 0
constexpr bool mesure(float x) { return x == x; }

constexpr float FIL_MAX = 700, FIL_PLAFOND = 600;          // plafond de régulation sous les 650 °C du REX-C100 : sinon il coupe à chaque charge
constexpr float SABLE_MAX = 450, DEPASSEMENT_MAX = 50, PAROI_MAX = 70;
constexpr float LECTURE_ABSENTE_S = 5, SANS_MONTEE_S = 1800, RELAIS_COLLE_S = 20, SANS_COURANT_S = 60;
constexpr float COURANT_NUL_A = 0.5f;

enum class Etat : uint8_t { Attente, Charge, Maintien, Refroidissement, Restitution, Defaut };
enum class Raison : uint8_t { Aucune, Fil, Sable, Lecture, Paroi, SansMontee, RelaisColle };
enum class Alerte : uint8_t { Aucune, WattmetreMuet, SansCourant, Lecture };     // LED seulement, la chauffe continue

struct Entrees {
  float t[6] = {30, 30, 30, 30, 30, 30};                   // T1 à T6
  bool utile[6] = {true, true, true, true, true, true};
  float paroi = 30, air = 30;
  float courantA = ABSENT;                                 // PZEM-017 ; ABSENT = muet
};
struct Banc {
  Etat etat = Etat::Attente;
  Raison raison = Raison::Aucune;
  Alerte alerte = Alerte::Aucune;
  float consigne = 0;                                      // sable (T1)
  float chauffe = 0;                                       // 0 à 1
  bool demande = false;                                    // tout ou rien, avec hystérésis
  float air = 0;                                           // consigne de T6 ; 0 = débit fixe
  float soufflante = 0, integrale = 0;                     // %
  float absentS[6] = {}, muetS = 0, colleS = 0, sansCourantS = 0, chauffeS = 0, finS = 0;
  float depart[4] = {ABSENT, ABSENT, ABSENT, ABSENT};      // T1 à T4 au début de la surveillance de montée
};

constexpr bool chauffeEnCours(const Banc& b) { return b.etat == Etat::Charge || b.etat == Etat::Maintien; }
constexpr void couper(Banc& b, Etat e) {
  b.etat = e;
  b.chauffe = 0;
  b.demande = false;
  b.soufflante = b.integrale = 0;
  b.chauffeS = b.finS = 0;
}
constexpr void declencher(Banc& b, Raison r) {
  if (b.etat != Etat::Defaut) b.raison = r;
  couper(b, Etat::Defaut);
}

constexpr Raison verifier(Banc& b, const Entrees& e, float dt) {
  if (e.utile[4] && e.t[4] > FIL_MAX) return Raison::Fil;
  for (int i = 0; i < 4; i++)
    if (e.utile[i] && (e.t[i] > SABLE_MAX || (chauffeEnCours(b) && e.t[i] > b.consigne + DEPASSEMENT_MAX))) return Raison::Sable;
  if (e.paroi > PAROI_MAX) return Raison::Paroi;

  bool perdu = false;
  for (int i = 0; i < 6; i++) {
    b.absentS[i] = e.utile[i] && !mesure(e.t[i]) ? b.absentS[i] + dt : 0;
    if (b.absentS[i] >= LECTURE_ABSENTE_S) perdu = true;
  }
  if (perdu && (chauffeEnCours(b) || b.etat == Etat::Restitution)) return Raison::Lecture;

  // Du courant alors que rien n'est demandé : relais statique collé. L'ESP32 ne peut plus rien, il faut une personne.
  b.colleS = b.chauffe <= 0 && mesure(e.courantA) && e.courantA > COURANT_NUL_A ? b.colleS + dt : 0;
  if (b.colleS >= RELAIS_COLLE_S) return Raison::RelaisColle;

  // 30 min de chauffe à fond et aucun thermocouple du sable n'a pris 1 °C.
  if (b.chauffe >= 0.9f) {
    bool monte = false;
    for (int i = 0; i < 4; i++) {
      if (!e.utile[i] || !mesure(e.t[i])) continue;
      if (b.chauffeS == 0 || !mesure(b.depart[i])) b.depart[i] = e.t[i];
      if (e.t[i] >= b.depart[i] + 1) monte = true;
    }
    b.chauffeS = monte ? 0 : b.chauffeS + dt;
    if (b.chauffeS >= SANS_MONTEE_S) return Raison::SansMontee;
  }
  b.muetS = mesure(e.courantA) ? 0 : b.muetS + dt;
  b.sansCourantS = b.chauffe >= 0.9f && mesure(e.courantA) && e.courantA < COURANT_NUL_A ? b.sansCourantS + dt : 0;
  b.alerte = perdu ? Alerte::Lecture : b.sansCourantS >= SANS_COURANT_S ? Alerte::SansCourant : b.muetS >= 10 ? Alerte::WattmetreMuet : Alerte::Aucune;
  return Raison::Aucune;
}

/** À appeler toutes les secondes (dt en secondes). */
constexpr void suivre(Banc& b, const Entrees& e, float dt) {
  const Raison r = verifier(b, e, dt);
  if (r != Raison::Aucune && b.etat != Etat::Defaut) declencher(b, r);

  switch (b.etat) {
    case Etat::Charge:
    case Etat::Maintien: {
      if (!mesure(e.t[0]) || !mesure(e.t[4])) {            // en attendant les 5 s du défaut : pas de chauffe à l'aveugle
        b.chauffe = 0;
        break;
      }
      if (e.t[0] >= b.consigne + (b.etat == Etat::Maintien ? 2 : 0)) {
        b.demande = false;
        b.etat = Etat::Maintien;
      } else if (b.etat == Etat::Charge || e.t[0] <= b.consigne - 2) {
        b.demande = true;
      }
      const float marge = (FIL_PLAFOND - e.t[4]) / 40;     // la puissance baisse sur les 40 derniers degrés du fil
      b.chauffe = !b.demande || marge <= 0 ? 0 : marge > 1 ? 1 : marge;
      break;
    }
    case Etat::Restitution:
      if (b.air > 0) {                                     // plus d'air = air moins chaud
        const float ecart = e.t[5] - b.air;
        if (mesure(ecart)) {
          b.integrale += ecart * 0.02f * dt;
          b.integrale = b.integrale < 0 ? 0 : b.integrale > 100 ? 100 : b.integrale;
          const float s = b.integrale + ecart * 0.5f;
          b.soufflante = s < 15 ? 15 : s > 100 ? 100 : s;  // sous 15 % l'air ne circule plus et T6 ne veut plus rien dire
          b.finS = b.soufflante <= 15 && ecart < -5 ? b.finS + dt : 0;
          if (b.finS >= 300) couper(b, Etat::Attente);     // même au débit minimal, l'air n'est plus assez chaud
        }
      }
      break;
    case Etat::Defaut: {
      const bool chaud = e.t[4] > (b.soufflante > 0 ? FIL_PLAFOND : FIL_MAX);
      b.soufflante = b.raison == Raison::Fil && chaud ? 40 : 0;
      break;
    }
    case Etat::Attente:
    case Etat::Refroidissement: break;
  }
}

// ================== COMMANDES ==================
/** nullptr = accepté, sinon la raison du refus. */
constexpr const char* charger(Banc& b, const Entrees& e, float consigne, float maximum) {
  if (b.etat == Etat::Defaut) return "défaut : taper reset";
  if (!(consigne >= 40)) return "consigne : 40 °C au moins";
  if (consigne > maximum) return "au-dessus de CONSIGNE_MAX (config.h) : encadrant et palier précédent réussi";
  if (!e.utile[0] || !e.utile[4]) return "T1 (cœur) et T5 (fil) sont obligatoires pour chauffer";
  for (int i = 0; i < 6; i++) if (e.utile[i] && !mesure(e.t[i])) return "un thermocouple ne répond pas (touche i)";
  if (!mesure(e.paroi)) return "sonde de paroi absente ou pas réglée (touche o)";
  couper(b, Etat::Charge);
  b.consigne = consigne;
  return nullptr;
}
constexpr const char* restituer(Banc& b, const Entrees& e, float air, float debit) {
  if (b.etat == Etat::Defaut) return "défaut : taper reset";
  if (!e.utile[5] || !mesure(e.t[5])) return "T6 (air de sortie) ne répond pas";
  if (air > 0 && (air < 40 || air > 300)) return "air : de 40 à 300 °C";
  if (air <= 0 && !(debit >= 15 && debit <= 100)) return "débit : de 15 à 100 %";
  couper(b, Etat::Restitution);
  b.air = air;
  b.soufflante = air > 0 ? 30 : debit;
  b.integrale = air > 0 ? 30 : 0;
  return nullptr;
}
/** Sortir du défaut : seulement si la cause a disparu. */
constexpr bool reinitialiser(Banc& b, const Entrees& e) {
  Banc essai;
  if (verifier(essai, e, 0) != Raison::Aucune || (mesure(e.courantA) && e.courantA > COURANT_NUL_A)) return false;
  if (b.raison == Raison::Fil && e.t[4] > FIL_PLAFOND) return false;
  for (int i = 0; i < 6; i++) if (e.utile[i] && !mesure(e.t[i])) return false;
  b = Banc{};
  return true;
}

/** Relais statique : cycle lent de 10 s. rapport : 0 à 1. */
constexpr bool relaisFerme(float rapport, uint32_t ms) { return rapport > 0 && (ms % 10000) < rapport * 10000; }

// ================== ÉNERGIE ==================
/** Moyenne pondérée par le volume (docs/calculs.md). Sans T2 ou T3 : ce qu'on a. */
constexpr float temperatureMoyenne(const Entrees& e) {
  constexpr float POIDS[3] = {0.06f, 0.45f, 0.49f};
  float s = 0, p = 0;
  for (int i = 0; i < 3; i++) {
    if (!e.utile[i]) continue;
    s += POIDS[i] * e.t[i];                                // un capteur utile mais muet → ABSENT
    p += POIDS[i];
  }
  return p > 0 ? s / p : ABSENT;
}
constexpr float stockeeWh(float moyenne, float air, float capacite) { return capacite * (moyenne - air) / 3600; }
/** Débit (L/s) d'après les 4 points mesurés en E9 ; ABSENT si pas étalonné. */
constexpr float debitAir(float pourcent, const float (&points)[4]) {
  if (!(points[3] > 0)) return ABSENT;
  if (pourcent <= 0) return 0;
  const float x = pourcent / 25;
  const int i = x >= 4 ? 3 : (int)x;
  const float bas = i ? points[i - 1] : 0;
  return bas + (points[i] - bas) * (x - i);
}
/** Le débit a été étalonné à froid : l'air est compté à l'entrée, 1,15 kg/m³ vers 35 °C. */
constexpr float puissanceAir(float litresS, float entree, float sortie) { return litresS * 1.15e-3f * 1005 * (sortie - entree); }

// ================== CAPTEURS ==================
/** MAX31855 : 32 bits. ABSENT si le thermocouple est coupé, en court-circuit, ou si la puce ne répond pas. */
constexpr float thermocouple(uint32_t brut) {
  if (brut == 0 || brut == 0xFFFFFFFF || (brut & 0x00010007)) return ABSENT;
  return ((int32_t)brut >> 18) * 0.25f;
}
constexpr uint16_t crcModbus(const uint8_t* d, size_t n) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= d[i];
    for (int k = 0; k < 8; k++) crc = crc & 1 ? (crc >> 1) ^ 0xA001 : crc >> 1;
  }
  return crc;
}
struct MesurePzem { float volts = ABSENT, amperes = ABSENT, watts = ABSENT; };
/** Réponse du PZEM-017 à « 01 04 00 00 00 06 » : 17 octets. */
constexpr MesurePzem decoderPzem017(const uint8_t* r, size_t n) {
  MesurePzem m;
  if (n != 17 || r[1] != 0x04 || r[2] != 12 || crcModbus(r, 15) != (r[15] | r[16] << 8)) return m;
  m.volts = (r[3] << 8 | r[4]) * 0.01f;
  m.amperes = (r[5] << 8 | r[6]) * 0.01f;
  m.watts = ((uint32_t)r[9] << 24 | (uint32_t)r[10] << 16 | r[7] << 8 | r[8]) * 0.1f;      // mot bas d'abord
  return m;
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::Attente: return "ATTENTE";
    case Etat::Charge: return "CHARGE";
    case Etat::Maintien: return "MAINTIEN";
    case Etat::Refroidissement: return "REFROIDISSEMENT";
    case Etat::Restitution: return "RESTITUTION";
    case Etat::Defaut: return "DEFAUT";
  }
  return "?";
}
constexpr const char* nomRaison(Raison r) {
  switch (r) {
    case Raison::Aucune: return "";
    case Raison::Fil: return "fil > 700 C";
    case Raison::Sable: return "sable trop chaud";
    case Raison::Lecture: return "thermocouple muet";
    case Raison::Paroi: return "paroi > 70 C";
    case Raison::SansMontee: return "30 min de chauffe sans montee";
    case Raison::RelaisColle: return "RELAIS COLLE : OUVRIR LE SECTIONNEUR";
  }
  return "?";
}
constexpr const char* nomAlerte(Alerte a) {
  switch (a) {
    case Alerte::Aucune: return "";
    case Alerte::WattmetreMuet: return "wattmetre muet";
    case Alerte::SansCourant: return "pas de courant (fil, fusible, contacteur ?)";
    case Alerte::Lecture: return "thermocouple muet";
  }
  return "?";
}
