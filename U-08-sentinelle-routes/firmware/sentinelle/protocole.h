/*
  LE MESSAGE DE 32 OCTETS ET LE RELAIS DE BORNE EN BORNE (logique pure, testée dans tests/)

  Le rang est la distance à la passerelle : 0 = passerelle, 1, 2, 3… = bornes, 255 = véhicule.
  Une alerte ne fait que DESCENDRE les rangs, un accusé ne fait que les REMONTER : aucune boucle possible.
*/
#pragma once
#include "signature.h"

const uint8_t VERSION = 1;
const int TAILLE = 32;
const uint8_t RANG_VEHICULE = 255, SAUTS_MAX = 15;

enum Type : uint8_t { ALERTE = 1, ANNULATION = 2, ACCUSE = 3, ETAT = 4, PING = 5 };
enum Drapeau : uint8_t { POSITION_VALIDE = 1, RETOURNE = 2, ALIM_COUPEE = 4, SOS_MANUEL = 8 };

struct Message {
  uint8_t type = 0;
  uint32_t source = 0;                 // numéro du boîtier d'origine (jamais la plaque)
  uint16_t numero = 0;                 // change à CHAQUE envoi du boîtier, répétitions comprises
  uint8_t sauts = 0, rang = RANG_VEHICULE;
  int32_t latitude = 0, longitude = 0; // 10^-7 degré
  uint32_t heure = 0;                  // UTC, secondes depuis 1970
  uint8_t deltaV = 0, pic = 0, vitesse = 0, drapeaux = 0;   // 0,1 m/s ; g ; km/h
  uint16_t evenement = 0;              // le même pour toutes les répétitions d'un accident : un seul SMS
};

constexpr void ecrire(uint8_t* o, uint32_t v, int n) { for (int i = 0; i < n; i++) o[i] = (uint8_t)(v >> (8 * i)); }
constexpr uint32_t relire(const uint8_t* o, int n) {
  uint32_t v = 0;
  for (int i = 0; i < n; i++) v |= (uint32_t)o[i] << (8 * i);
  return v;
}

/** Les bornes changent « sauts » et « rang » : ces deux octets ne sont donc pas signés. */
constexpr uint32_t signer(const uint8_t* trame, const char* cle) {
  uint8_t copie[28] = {};
  for (int i = 0; i < 28; i++) copie[i] = i == 8 || i == 9 ? 0 : trame[i];
  return signature(cle, copie, 28);
}

constexpr void encoder(const Message& m, const char* cle, uint8_t (&t)[TAILLE]) {
  t[0] = VERSION;
  t[1] = m.type;
  ecrire(t + 2, m.source, 4);
  ecrire(t + 6, m.numero, 2);
  t[8] = m.sauts;
  t[9] = m.rang;
  ecrire(t + 10, (uint32_t)m.latitude, 4);
  ecrire(t + 14, (uint32_t)m.longitude, 4);
  ecrire(t + 18, m.heure, 4);
  t[22] = m.deltaV;
  t[23] = m.pic;
  t[24] = m.vitesse;
  t[25] = m.drapeaux;
  ecrire(t + 26, m.evenement, 2);
  ecrire(t + 28, signer(t, cle), 4);
}

/** Faux si la version ou la signature est mauvaise : le message est ignoré partout (essai T17). */
constexpr bool decoder(const uint8_t* t, size_t n, const char* cle, Message& m) {
  if (n != TAILLE || t[0] != VERSION || t[1] < ALERTE || t[1] > PING || relire(t + 28, 4) != signer(t, cle)) return false;
  m.type = t[1];
  m.source = relire(t + 2, 4);
  m.numero = (uint16_t)relire(t + 6, 2);
  m.sauts = t[8];
  m.rang = t[9];
  m.latitude = (int32_t)relire(t + 10, 4);
  m.longitude = (int32_t)relire(t + 14, 4);
  m.heure = relire(t + 18, 4);
  m.deltaV = t[22];
  m.pic = t[23];
  m.vitesse = t[24];
  m.drapeaux = t[25];
  m.evenement = (uint16_t)relire(t + 26, 2);
  return true;
}

// ================== TEMPS D'ÉMISSION (calculs.md § 4) ==================
constexpr uint32_t dureeMessageMs(int sf, int octets) {
  const float symbole = (float)(1 << sf) / 125;           // ms, bande de 125 kHz
  const int de = sf >= 11 ? 1 : 0;
  const int haut = 8 * octets - 4 * sf + 28 + 16, bas = 4 * (sf - 2 * de);
  const int charge = 8 + (haut > 0 ? (haut + bas - 1) / bas * 5 : 0);
  return (uint32_t)((12.25f + charge) * symbole + 0.5f);
}

/** Règle du 1 % : au plus 36 s d'émission par heure. Le « seau » se vide de 10 ms par seconde. */
struct TempsParole {
  float utiliseMs = 0;
  uint32_t derniereMs = 0;
};
constexpr bool peutEmettre(TempsParole& t, uint32_t duree, bool urgent, uint32_t maintenant) {
  t.utiliseMs -= (maintenant - t.derniereMs) * 0.01f;
  if (t.utiliseMs < 0) t.utiliseMs = 0;
  t.derniereMs = maintenant;
  if (t.utiliseMs + duree > (urgent ? 36000 : 18000)) return false;   // la moitié est réservée aux alertes
  t.utiliseMs += duree;
  return true;
}

// ================== RELAIS ==================
constexpr bool monte(uint8_t type) { return type == ACCUSE; }         // s'éloigne de la passerelle
constexpr bool memeMessage(const Message& a, const Message& b) {
  return a.type == b.type && a.source == b.source && a.numero == b.numero;
}

const int NB_VUS = 48, NB_FILE = 8, ESSAIS = 3;

struct Envoi {
  Message m;
  uint32_t quandMs = 0;
  uint8_t essais = 0;
  bool actif = false;
};
struct Relais {
  uint8_t rang = RANG_VEHICULE;
  Message vus[NB_VUS] = {};
  int suivant = 0;
  Envoi file[NB_FILE] = {};
};

constexpr bool echu(uint32_t maintenant, uint32_t quand) { return (int32_t)(maintenant - quand) >= 0; }

constexpr bool dejaVu(const Relais& r, const Message& m) {
  for (const Message& v : r.vus) if (v.type && memeMessage(v, m)) return true;
  return false;
}
constexpr void memoriser(Relais& r, const Message& m) {
  r.vus[r.suivant] = m;
  r.suivant = (r.suivant + 1) % NB_VUS;
}

/** Met un message dans la file d'émission. File pleine : un message d'état laisse sa place. */
constexpr bool mettreEnFile(Relais& r, const Message& m, uint32_t quandMs) {
  Envoi* place = nullptr;
  for (Envoi& e : r.file) if (!e.actif) place = &e;
  if (!place && m.type != ETAT) for (Envoi& e : r.file) if (e.m.type == ETAT) place = &e;
  if (!place) return false;
  place->m = m;
  place->quandMs = quandMs;
  place->essais = 0;
  place->actif = true;
  return true;
}

/** Notre propre message (véhicule, état d'une borne, accusé de la passerelle). */
constexpr bool emettre(Relais& r, Message m, uint32_t maintenant) {
  m.rang = r.rang;
  m.sauts = 0;
  memoriser(r, m);
  return mettreEnFile(r, m, maintenant);
}

/**
 * Un message valide vient d'être entendu. hasardMs : 0 à 1000, pour que deux bornes ne parlent pas ensemble.
 * Renvoie vrai si le message est nouveau.
 */
constexpr bool recevoir(Relais& r, const Message& m, uint32_t maintenant, uint32_t hasardMs, bool relayer) {
  for (Envoi& e : r.file) {
    if (!e.actif) continue;
    // Accusé implicite : la borne suivante l'a relayé, on arrête de répéter.
    if (memeMessage(e.m, m) && (monte(m.type) ? m.rang > r.rang : m.rang < r.rang)) e.actif = false;
    // Accusé final : l'alerte est arrivée au bout.
    if (m.type == ACCUSE && !monte(e.m.type) && e.m.source == m.source && e.m.numero == m.numero) e.actif = false;
  }
  if (dejaVu(r, m)) return false;
  memoriser(r, m);
  const bool bonSens = monte(m.type) ? m.rang < r.rang : m.rang > r.rang;
  if (relayer && bonSens && m.type != PING && m.sauts < SAUTS_MAX) {
    Message copie = m;
    copie.sauts++;
    copie.rang = r.rang;
    mettreEnFile(r, copie, maintenant + hasardMs);
  }
  return true;
}

/** Place dans la file du message à envoyer maintenant, ou -1. Les alertes passent avant les états. */
constexpr int aEnvoyer(const Relais& r, uint32_t maintenant) {
  int choix = -1;
  for (int i = 0; i < NB_FILE; i++) {
    if (!r.file[i].actif || !echu(maintenant, r.file[i].quandMs)) continue;
    if (choix < 0 || (r.file[choix].m.type == ETAT && r.file[i].m.type != ETAT)) choix = i;
  }
  return choix;
}
constexpr void apresEnvoi(Relais& r, int i, uint32_t maintenant, uint32_t hasardMs) {
  Envoi& e = r.file[i];
  if (++e.essais >= ESSAIS) e.actif = false;
  e.quandMs = maintenant + 3000 + hasardMs;               // le temps d'entendre la borne suivante relayer
}

// ================== PASSERELLE : UN SEUL SMS PAR ACCIDENT ==================
enum class Action : uint8_t { Rien, SmsAlerte, SmsAnnulation, Reaccuser };

struct Dossier {                       // le dernier accident connu de chaque boîtier
  uint32_t source = 0;
  uint16_t evenement = 0;
  bool alerteEnvoyee = false, annulationEnvoyee = false;    // SMS accepté par le réseau
  bool enCours = false;                // SMS dans la file du modem
};
const int NB_DOSSIERS = 16;
struct Dossiers {
  Dossier d[NB_DOSSIERS] = {};
  int suivant = 0;
};

constexpr Dossier* trouver(Dossiers& t, uint32_t source) {
  for (Dossier& d : t.d) if (d.source == source) return &d;
  return nullptr;
}

/** Que faire de cette alerte ou de cette annulation ? Un ancien message rejoué ne donne jamais de SMS. */
constexpr Action decider(Dossiers& t, const Message& m) {
  if (m.type != ALERTE && m.type != ANNULATION) return Action::Rien;
  Dossier* d = trouver(t, m.source);
  if (!d) {
    d = &t.d[t.suivant];
    t.suivant = (t.suivant + 1) % NB_DOSSIERS;
    *d = Dossier{};
    d->source = m.source;
    d->evenement = m.evenement;
  } else if ((int16_t)(m.evenement - d->evenement) < 0) {
    return Action::Rien;
  } else if (m.evenement != d->evenement) {
    *d = Dossier{};
    d->source = m.source;
    d->evenement = m.evenement;
  }
  if (m.type == ALERTE ? d->alerteEnvoyee : d->annulationEnvoyee) return Action::Reaccuser;
  if (d->enCours) return Action::Rien;                     // le SMS part : l'accusé suivra
  d->enCours = true;
  return m.type == ALERTE ? Action::SmsAlerte : Action::SmsAnnulation;
}

/** Résultat du modem. En cas d'échec, la répétition suivante du véhicule relance le SMS. */
constexpr void smsFini(Dossiers& t, const Message& m, bool ok) {
  Dossier* d = trouver(t, m.source);
  if (!d || d->evenement != m.evenement) return;
  d->enCours = false;
  if (ok) (m.type == ALERTE ? d->alerteEnvoyee : d->annulationEnvoyee) = true;
}
