/*
  TESTS DE LA SENTINELLE (signature, message, choc, états du véhicule, relais, passerelle)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_sentinelle.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_sentinelle.cpp && ./test
*/
#include <cstdio>
#include <initializer_list>
#include "../firmware/sentinelle/protocole.h"
#include "../firmware/sentinelle/detection.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

// ================== SIGNATURE ET MESSAGE ==================
constexpr int testSignature() {
  Sha256 s;
  for (char c : {'a', 'b', 'c'}) s.ajouter((uint8_t)c);
  uint8_t r[32] = {};
  s.finir(r);
  VERIFIE(r[0] == 0xba && r[1] == 0x78 && r[2] == 0x16 && r[3] == 0xbf && r[31] == 0xad);          // FIPS 180-2
  // RFC 4231, cas n° 2 : clé « Jefe »
  const char texte[] = "what do ya want for nothing?";
  uint8_t t[28] = {};
  for (int i = 0; i < 28; i++) t[i] = (uint8_t)texte[i];
  VERIFIE(signature("Jefe", t, 28) == 0x5bdcc146);
  return 0;
}
static_assert(testSignature() == 0);

constexpr const char* CLE = "cle-de-test-0123456789";

constexpr Message alerte(uint16_t numero, uint16_t evenement) {
  Message m;
  m.type = ALERTE;
  m.source = 7;
  m.numero = numero;
  m.latitude = 115890100;
  m.longitude = -431450200;
  m.heure = 1798200000;
  m.deltaV = 63;
  m.drapeaux = POSITION_VALIDE;
  m.evenement = evenement;
  return m;
}

constexpr int testMessage() {
  uint8_t t[TAILLE] = {};
  encoder(alerte(300, 299), CLE, t);
  Message m;
  VERIFIE(decoder(t, 32, CLE, m));
  VERIFIE(m.source == 7 && m.numero == 300 && m.latitude == 115890100 && m.longitude == -431450200);
  VERIFIE(m.heure == 1798200000 && m.deltaV == 63 && m.evenement == 299 && m.drapeaux == POSITION_VALIDE);
  t[8] = 3;                                                           // une borne change les sauts et le rang
  t[9] = 2;
  VERIFIE(decoder(t, 32, CLE, m) && m.sauts == 3 && m.rang == 2);
  // Essai T17 : tout autre octet modifié est refusé, et une autre clé aussi.
  for (int i = 0; i < 32; i++) {
    if (i == 8 || i == 9) continue;
    t[i] ^= 1;
    VERIFIE(!decoder(t, 32, CLE, m));
    t[i] ^= 1;
  }
  VERIFIE(!decoder(t, 32, "une-autre-cle", m) && !decoder(t, 31, CLE, m));
  return 0;
}
static_assert(testMessage() == 0);

constexpr int testTempsParole() {
  VERIFIE(proche(dureeMessageMs(7, 32), 72, 1.1) && proche(dureeMessageMs(10, 32), 453, 1.1) && proche(dureeMessageMs(12, 32), 1810, 3));   // calculs.md § 4
  TempsParole t;
  int n = 0;
  while (peutEmettre(t, 453, true, 0)) n++;
  VERIFIE(n == 79);                                                   // ≈ 80 messages par heure
  VERIFIE(!peutEmettre(t, 453, true, 10000) && peutEmettre(t, 453, true, 60000));
  TempsParole u;
  n = 0;
  while (peutEmettre(u, 453, false, 0)) n++;
  VERIFIE(n == 39 && peutEmettre(u, 453, true, 0));                   // la moitié du temps reste pour les alertes
  return 0;
}
static_assert(testTempsParole() == 0);

// ================== DÉTECTION ==================
struct Impulsion { float dureeS, horizontalG, verticalG; };

/** Rejoue 1 s de route puis une impulsion en demi-sinus. Le boîtier est monté de travers et son zéro est décalé. */
constexpr Choc rejouer(Impulsion p, float vibrationG, bool& declenche) {
  const Vec haut = unitaire({0.3f, -0.2f, 0.93f});
  const Vec avant = unitaire(horizontale({1, 0, 0}, haut));
  const Vec decalage = {-0.4f, -0.3f, 0.2f};                        // dans le sens du choc : le pire cas
  Detecteur d;
  Choc c;
  declenche = false;
  const int n = (int)(p.dureeS * FREQUENCE_HZ + 0.5f);
  for (int i = 0; i < 2 * FREQUENCE_HZ; i++) {
    float h = 0, v = 1;                                               // 1 g de gravité
    const float va = i % 8 < 4 ? vibrationG : -vibrationG;            // piste : vibration à 100 Hz
    const int k = i - FREQUENCE_HZ;
    if (k >= 0 && k < n) {
      const float s = __builtin_sinf(3.14159265f * (k + 0.5f) / n);
      h = -p.horizontalG * s;                                         // le véhicule ralentit
      v += p.verticalG * s;
    }
    const Mesure m = ajouterMesure(d, haut * (v + va) + avant * (h + va * 0.5f) + decalage, haut);
    if (m == Mesure::Debut) declenche = true;
    if (m == Mesure::Fin && d.choc.deltaV > c.deltaV) c = d.choc;
  }
  return c;
}
/** Amplitude (g) d'un demi-sinus qui donne ce ΔV. */
constexpr float amplitude(float deltaV, float dureeS) { return deltaV * 3.14159265f / 2 / dureeS / 9.81f; }

constexpr int testDetection() {
  bool declenche = false;
  // Choc à 30 km/h en 100 ms, même sur une piste qui vibre.
  Choc c = rejouer({0.1f, amplitude(8.3f, 0.1f), 2}, 1, declenche);
  VERIFIE(declenche && proche(c.deltaV, 8.3, 0.4) && estChocViolent(c, 60) && estChocViolent(c, ABSENT));
  // Nid-de-poule : 6 g vertical et 2 g horizontal pendant 20 ms.
  c = rejouer({0.02f, 2, 6}, 0.5f, declenche);
  VERIFIE(!estChocViolent(c, 60) && c.deltaV < 1);
  // Freinage d'urgence de 1 g : même pas de pré-déclenchement.
  c = rejouer({0.9f, 1, 0}, 0, declenche);
  VERIFIE(!declenche);
  // Coup de poing sur le boîtier : 30 g pendant 4 ms.
  c = rejouer({0.004f, 30, 10}, 0, declenche);
  VERIFIE(declenche && !estChocViolent(c, 60));
  // Dos d'âne pris trop vite : 8 g vertical pendant 60 ms.
  c = rejouer({0.06f, 1, 8}, 0.5f, declenche);
  VERIFIE(declenche && !estChocViolent(c, 60) && c.deltaVVerticale > 2);
  // Essai T7 : chariot arrêté en 50 ms, détecté au-dessus de 2,5 m/s et pas en dessous.
  VERIFIE(!estChocViolent(rejouer({0.05f, amplitude(2.2f, 0.05f), 0}, 0, declenche), 60));
  VERIFIE(estChocViolent(rejouer({0.05f, amplitude(2.8f, 0.05f), 0}, 0, declenche), 60));
  // Le boîtier tombe de 30 cm, véhicule à l'arrêt (≈ 3 m/s avec le rebond) : rejeté. Un choc de 5 m/s à l'arrêt : gardé.
  VERIFIE(!estChocViolent(rejouer({0.02f, amplitude(3, 0.02f), 0}, 0, declenche), 0));
  VERIFIE(estChocViolent(rejouer({0.08f, amplitude(5, 0.08f), 0}, 0, declenche), 0));

  const Vec haut = unitaire({0.3f, -0.2f, 0.93f});
  VERIFIE(angleVerticale(haut, haut) < 1 && proche(angleVerticale(haut * -1, haut), 180, 1));
  VERIFIE(!present(angleVerticale(haut * 3, haut)));
  return 0;
}
static_assert(testDetection() == 0);

// ================== ÉTATS DU VÉHICULE ==================
/** Fait passer « duree » ms avec les mêmes entrées ; compte les actions demandées. */
constexpr int avancer(Boitier& v, EntreesV e, uint32_t& t, uint32_t duree, ActionV cherchee) {
  int n = 0;
  for (const uint32_t fin = t + duree; t < fin; t += 100) if (etapeBoitier(v, e, t) == cherchee) n++;
  return n;
}

constexpr int testBoitier() {
  EntreesV rien, choc, annuler, accuse;
  rien.vitesse = 0;
  choc = annuler = accuse = rien;
  choc.choc = true;
  choc.deltaV = 3;
  annuler.annuler = true;
  accuse.accuseAlerte = true;
  uint32_t t = 1000;

  // Annulé pendant les 15 s : aucun envoi (T16).
  Boitier v;
  avancer(v, choc, t, 100, ActionV::Rien);
  VERIFIE(v.etat == EtatV::CompteARebours);
  VERIFIE(avancer(v, rien, t, 14000, ActionV::EnvoyerAlerte) == 0);
  VERIFIE(avancer(v, annuler, t, 100, ActionV::EnvoyerAlerte) == 0 && v.etat == EtatV::Surveillance);

  // Alerte : 3 envois en 150 s (à 0, 60 et 120 s, exigence X9), puis accusé.
  avancer(v, choc, t, 100, ActionV::Rien);
  VERIFIE(avancer(v, rien, t, 15000 + 150000, ActionV::EnvoyerAlerte) == 3);
  avancer(v, accuse, t, 100, ActionV::Rien);
  VERIFIE(v.etat == EtatV::Acquittee && avancer(v, rien, t, 300000, ActionV::EnvoyerAlerte) == 0);
  // Annulée après coup : le message « annulé » part.
  VERIFIE(avancer(v, annuler, t, 100, ActionV::EnvoyerAnnulation) == 1 && v.etat == EtatV::Annulee);
  accuse.accuseAnnulation = true;
  avancer(v, accuse, t, 100, ActionV::Rien);
  VERIFIE(v.etat == EtatV::Surveillance);

  // Le véhicule roule encore : petit choc abandonné, choc très violent signalé.
  EntreesV roule = rien;
  roule.vitesse = 50;
  avancer(v, choc, t, 100, ActionV::Rien);
  VERIFIE(avancer(v, roule, t, 16000, ActionV::EnvoyerAlerte) == 0 && v.etat == EtatV::Surveillance);
  choc.deltaV = 6.5f;
  avancer(v, choc, t, 100, ActionV::Rien);
  VERIFIE(avancer(v, roule, t, 16000, ActionV::EnvoyerAlerte) == 1);

  // Retournement sans choc ; après annulation, le véhicule encore couché ne relance pas l'alerte.
  Boitier w;
  EntreesV couche = rien;
  couche.retourne = true;
  avancer(w, couche, t, 5000, ActionV::Rien);
  VERIFIE(w.etat == EtatV::CompteARebours);
  couche.annuler = true;
  avancer(w, couche, t, 100, ActionV::Rien);
  couche.annuler = false;
  VERIFIE(avancer(w, couche, t, 60000, ActionV::EnvoyerAlerte) == 0 && w.etat == EtatV::Surveillance);

  Boitier s;
  EntreesV sos = roule;
  sos.sos = true;
  avancer(s, sos, t, 100, ActionV::Rien);
  VERIFIE(avancer(s, roule, t, 16000, ActionV::EnvoyerAlerte) == 1);
  return 0;
}
static_assert(testBoitier() == 0);

// ================== CHAÎNE COMPLÈTE ==================
struct Reseau {
  Relais noeud[5];                     // 0 : passerelle, 1 à 3 : bornes, 4 : véhicule
  uint32_t hasard = 1;
  int perte = 0;                       // % de messages perdus sur chaque liaison
  int sms = 0, recus = 0, accuses = 0, emissions = 0, sautsMax = 0;
  Dossiers dossiers;
};
constexpr uint32_t tirage(Reseau& r, uint32_t n) {
  r.hasard = r.hasard * 1664525u + 1013904223u;
  return (r.hasard >> 16) % n;
}

/** Chaque nœud n'entend que ses voisins directs. */
constexpr void parler(Reseau& r, int de, const Message& m, uint32_t t) {
  r.emissions++;
  for (int vers = de - 1; vers <= de + 1; vers += 2) {
    if (vers < 0 || vers > 4 || tirage(r, 100) < (uint32_t)r.perte) continue;
    const bool nouveau = recevoir(r.noeud[vers], m, t, tirage(r, 1000), vers >= 1 && vers <= 3);
    if (vers == 0 && nouveau) {
      r.recus++;
      if (m.sauts > r.sautsMax) r.sautsMax = m.sauts;
      const Action a = decider(r.dossiers, m);
      if (a == Action::SmsAlerte) {
        r.sms++;
        smsFini(r.dossiers, m, true);
      }
      if (a != Action::Rien) {
        Message accuse = m;
        accuse.type = ACCUSE;
        emettre(r.noeud[0], accuse, t);
      }
    }
    if (vers == 4 && nouveau && m.type == ACCUSE && m.source == 7) r.accuses++;
  }
}
constexpr void faireTourner(Reseau& r, uint32_t& t, uint32_t duree) {
  for (const uint32_t fin = t + duree; t < fin; t += 100) {
    for (int i = 0; i < 5; i++) {
      const int k = aEnvoyer(r.noeud[i], t);
      if (k < 0) continue;
      const Message m = r.noeud[i].file[k].m;
      apresEnvoi(r.noeud[i], k, t, tirage(r, 1000));
      parler(r, i, m, t);
    }
  }
}
constexpr Reseau chaine(int perte) {
  Reseau r;
  r.perte = perte;
  for (int i = 0; i < 5; i++) r.noeud[i].rang = i == 4 ? RANG_VEHICULE : (uint8_t)i;
  return r;
}

constexpr int testChaine() {
  // Essai T10 : 100 alertes, chacune arrive une seule fois et donne un seul SMS.
  Reseau r = chaine(0);
  uint32_t t = 0;
  for (int i = 1; i <= 100; i++) {
    emettre(r.noeud[4], alerte((uint16_t)i, (uint16_t)i), t);
    faireTourner(r, t, 20000);
  }
  VERIFIE(r.recus == 100 && r.sms == 100 && r.accuses == 100 && r.sautsMax == 3);
  VERIFIE(r.emissions < 100 * 14);                                    // l'accusé implicite évite les répétitions inutiles
  for (const Relais& n : r.noeud) for (const Envoi& e : n.file) VERIFIE(!e.actif);   // plus rien ne tourne : pas de boucle

  // 30 % de pertes sur chaque liaison : le véhicule répète toutes les 60 s avec un NOUVEAU numéro.
  r = chaine(30);
  t = 0;
  uint16_t numero = 1;
  int premiers = 0;
  for (uint16_t accident = 1; accident <= 40; accident++) {
    const int avant = r.accuses;
    for (int essai = 0; essai < 6 && r.accuses == avant; essai++) {
      emettre(r.noeud[4], alerte(numero++, accident), t);
      faireTourner(r, t, 60000);
      if (essai == 0 && r.sms == accident) premiers++;
    }
    VERIFIE(r.accuses > avant && r.sms == accident);                  // toujours un seul SMS par accident
  }
  VERIFIE(premiers >= 32);                                            // le plus souvent dès le premier envoi
  return 0;
}
static_assert(testChaine() == 0);

/** Une borne ne renvoie jamais une alerte vers l'arrière, ni un accusé vers la passerelle. */
constexpr int testSens() {
  Message m = alerte(1, 1);
  Relais b;
  b.rang = 2;
  m.rang = 1;                                                         // déjà plus près de la passerelle que nous
  VERIFIE(recevoir(b, m, 0, 0, true) && aEnvoyer(b, 0) == -1);
  m.numero = 2;
  m.rang = 3;
  VERIFIE(recevoir(b, m, 0, 0, true) && aEnvoyer(b, 0) >= 0 && b.file[aEnvoyer(b, 0)].m.rang == 2);
  b = Relais{};
  b.rang = 2;
  m.type = ACCUSE;
  VERIFIE(recevoir(b, m, 0, 0, true) && aEnvoyer(b, 0) == -1);
  m.numero = 3;
  m.rang = 1;
  VERIFIE(recevoir(b, m, 0, 0, true) && aEnvoyer(b, 0) >= 0);
  m.numero = 4;
  m.sauts = SAUTS_MAX;
  b = Relais{};
  b.rang = 2;
  VERIFIE(recevoir(b, m, 0, 0, true) && aEnvoyer(b, 0) == -1);
  return 0;
}
static_assert(testSens() == 0);

constexpr int testPasserelle() {
  Dossiers d;
  VERIFIE(decider(d, alerte(10, 10)) == Action::SmsAlerte);
  VERIFIE(decider(d, alerte(11, 10)) == Action::Rien);                // le SMS est en cours
  smsFini(d, alerte(10, 10), false);
  VERIFIE(decider(d, alerte(12, 10)) == Action::SmsAlerte);           // échec du modem : on recommence
  smsFini(d, alerte(12, 10), true);
  VERIFIE(decider(d, alerte(13, 10)) == Action::Reaccuser);
  Message a = alerte(14, 10);
  a.type = ANNULATION;
  VERIFIE(decider(d, a) == Action::SmsAnnulation);
  VERIFIE(decider(d, alerte(20, 20)) == Action::SmsAlerte);           // nouvel accident
  VERIFIE(decider(d, alerte(10, 10)) == Action::Rien);                // ancien message rejoué (T17)
  Message e;
  e.type = ETAT;
  VERIFIE(decider(d, e) == Action::Rien);
  return 0;
}
static_assert(testPasserelle() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
