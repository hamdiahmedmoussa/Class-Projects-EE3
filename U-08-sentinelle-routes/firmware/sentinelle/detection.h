/*
  DÉTECTION DU CHOC ET ÉTATS DU BOÎTIER VÉHICULE (logique pure, testée dans tests/)
  Le même fichier sert sur l'ESP32 et sur ordinateur (logiciel/rejouer_crash.cpp, essai T0).
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

// --- Seuils (calculs.md § 1.3), à régler avec les essais T0, T7, T8 et T9 ---
constexpr int FREQUENCE_HZ = 800;
constexpr float PRE_HORIZONTAL_G = 3, PRE_TOTAL_G = 6;
constexpr int FENETRE = 150 * FREQUENCE_HZ / 1000;         // 150 ms
constexpr float DELTA_V_MIN = 2.5f, PIC_MIN_G = 4;
constexpr float VITESSE_MIN_KMH = 20, DELTA_V_SANS_VITESSE = 4;
constexpr float DELTA_V_VIOLENT = 6;                       // alerte même si le véhicule roule encore
constexpr float VITESSE_ARRET_KMH = 5;
constexpr float ANGLE_RETOURNE = 60;
constexpr uint32_t REBOURS_MS = 15000, REPETITION_MS = 60000;

struct Vec { float x = 0, y = 0, z = 0; };
constexpr Vec operator+(Vec a, Vec b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
constexpr Vec operator-(Vec a, Vec b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
constexpr Vec operator*(Vec a, float k) { return {a.x * k, a.y * k, a.z * k}; }
constexpr float scalaire(Vec a, Vec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
constexpr float norme(Vec a) { return __builtin_sqrtf(scalaire(a, a)); }
constexpr Vec unitaire(Vec a) {
  const float n = norme(a);
  return n > 0 ? a * (1 / n) : Vec{0, 0, 1};
}
/** Partie de a perpendiculaire à la verticale. */
constexpr Vec horizontale(Vec a, Vec verticale) { return a - verticale * scalaire(a, verticale); }

struct Choc {
  float deltaV = 0;                    // m/s, horizontale
  float deltaVVerticale = 0;
  float pic = 0;                       // g, horizontal
};

/*
  La moyenne de la seconde précédente contient la gravité ET le décalage du capteur : on la soustrait.
  Elle est faite de 10 blocs de 0,1 s ; un bloc touché par un choc est jeté.
*/
constexpr int TAILLE_BLOC = FREQUENCE_HZ / 10, NB_AVANT = 16;   // 16 mesures = 20 ms avant le déclenchement
struct Detecteur {
  Vec somme;
  int nBloc = 0;
  bool blocSale = false;
  Vec blocs[10] = {};
  int nbBlocs = 0, iBloc = 0;
  Vec base;
  Vec avant[NB_AVANT] = {};
  int iAvant = 0, nAvant = 0;
  int reste = 0;                       // mesures encore à analyser (0 = pas d'analyse en cours)
  Vec cumul;                           // m/s
  Choc choc;
};

constexpr void integrer(Detecteur& d, Vec a, Vec verticale) {
  const Vec ecart = a - d.base;
  const float h = norme(horizontale(ecart, verticale));
  if (h > d.choc.pic) d.choc.pic = h;
  d.cumul = d.cumul + ecart * (9.81f / FREQUENCE_HZ);
  // On additionne des VECTEURS : une vibration qui va et vient s'annule, un vrai choc non.
  const float dv = norme(horizontale(d.cumul, verticale));
  if (dv > d.choc.deltaV) d.choc.deltaV = dv;
  const float vert = scalaire(d.cumul, verticale), absolu = vert < 0 ? -vert : vert;
  if (absolu > d.choc.deltaVVerticale) d.choc.deltaVVerticale = absolu;
}

enum class Mesure : uint8_t { Rien, Debut, Fin };          // Debut : pré-déclenchement ; Fin : d.choc est prêt

/** Une mesure (en g), 800 fois par seconde. verticale : vecteur unitaire donné par le MPU-6050. */
constexpr Mesure ajouterMesure(Detecteur& d, Vec a, Vec verticale) {
  d.avant[d.iAvant] = a;
  d.iAvant = (d.iAvant + 1) % NB_AVANT;
  if (d.nAvant < NB_AVANT) d.nAvant++;

  Mesure resultat = Mesure::Rien;
  if (d.reste > 0) {
    integrer(d, a, verticale);
    d.blocSale = true;
    if (--d.reste == 0) resultat = Mesure::Fin;
  } else if (d.nbBlocs >= 3) {
    const Vec ecart = a - d.base;
    if (norme(horizontale(ecart, verticale)) > PRE_HORIZONTAL_G || norme(ecart) > PRE_TOTAL_G) {
      d.choc = Choc{};
      d.cumul = Vec{};
      for (int i = 0; i < d.nAvant; i++) integrer(d, d.avant[(d.iAvant + NB_AVANT - d.nAvant + i) % NB_AVANT], verticale);
      d.reste = FENETRE - d.nAvant;
      d.blocSale = true;
      resultat = Mesure::Debut;
    }
  }

  d.somme = d.somme + a;
  if (++d.nBloc == TAILLE_BLOC) {
    if (!d.blocSale) {
      d.blocs[d.iBloc] = d.somme * (1.0f / TAILLE_BLOC);
      d.iBloc = (d.iBloc + 1) % 10;
      if (d.nbBlocs < 10) d.nbBlocs++;
      Vec s;
      for (int i = 0; i < d.nbBlocs; i++) s = s + d.blocs[i];
      d.base = s * (1.0f / d.nbBlocs);
    }
    d.somme = Vec{};
    d.nBloc = 0;
    d.blocSale = false;
  }
  return resultat;
}

/** vitesseMax : la plus grande vitesse GPS des 10 dernières secondes, ABSENT si le GPS ne sait pas. */
constexpr bool estChocViolent(const Choc& c, float vitesseMax) {
  if (c.deltaV < DELTA_V_MIN || c.pic < PIC_MIN_G) return false;
  // Sans GPS (tunnel, démarrage), on garde le choc : l'occupant a 15 s pour annuler.
  return !present(vitesseMax) || vitesseMax >= VITESSE_MIN_KMH || c.deltaV >= DELTA_V_SANS_VITESSE;
}

/** Angle avec la verticale (degrés) à partir du MPU-6050. */
constexpr float angleVerticale(Vec mesure, Vec verticale) {
  const float n = norme(mesure);
  if (!(n >= 0.5f && n <= 1.5f)) return ABSENT;            // secousse : ce n'est pas la gravité seule
  const float c = scalaire(mesure, verticale) / n;
  return __builtin_acosf(c > 1 ? 1 : c < -1 ? -1 : c) * 57.29578f;
}

// ================== ÉTATS DU BOÎTIER ==================
enum class EtatV : uint8_t { Surveillance, CompteARebours, AlerteEnvoyee, Acquittee, Annulee };
enum class ActionV : uint8_t { Rien, EnvoyerAlerte, EnvoyerAnnulation };

struct EntreesV {
  bool choc = false;                   // choc violent confirmé à l'instant
  float deltaV = 0;
  bool sos = false;                    // bouton SOS tenu 3 s
  bool annuler = false;                // bouton annuler (à l'appui)
  bool retourne = false;               // plus de 60° depuis 3 s
  float vitesse = ABSENT;              // km/h
  bool accuseAlerte = false, accuseAnnulation = false;     // accusé final de la passerelle
};
struct Boitier {
  EtatV etat = EtatV::Surveillance;
  uint32_t depuisMs = 0, prochainMs = 0;
  int envois = 0;
  float deltaV = 0;
  bool sos = false, retourne = false;
  bool retourneAvant = false;          // un véhicule resté couché ne relance pas une alerte annulée
};

constexpr void passer(Boitier& v, EtatV e, uint32_t maintenant) {
  v.etat = e;
  v.depuisMs = maintenant;
  v.prochainMs = maintenant;
  v.envois = 0;
}

constexpr ActionV etapeBoitier(Boitier& v, const EntreesV& e, uint32_t maintenant) {
  const uint32_t duree = maintenant - v.depuisMs;
  const bool vientDeSeRetourner = e.retourne && !v.retourneAvant;
  v.retourneAvant = e.retourne;
  if (v.etat == EtatV::CompteARebours || v.etat == EtatV::AlerteEnvoyee) {
    if (e.choc && e.deltaV > v.deltaV) v.deltaV = e.deltaV;                    // deuxième choc plus fort
    if (e.retourne) v.retourne = true;
  }

  switch (v.etat) {
    case EtatV::Surveillance:
      if (e.choc || e.sos || vientDeSeRetourner) {
        passer(v, EtatV::CompteARebours, maintenant);
        v.deltaV = e.choc ? e.deltaV : 0;
        v.sos = e.sos;
        v.retourne = e.retourne;
      }
      return ActionV::Rien;

    case EtatV::CompteARebours: {
      if (e.annuler) {
        passer(v, EtatV::Surveillance, maintenant);
        return ActionV::Rien;
      }
      if (duree < REBOURS_MS) return ActionV::Rien;
      const bool arrete = !present(e.vitesse) || e.vitesse < VITESSE_ARRET_KMH;
      const bool alerter = arrete || v.sos || v.retourne || v.deltaV >= DELTA_V_VIOLENT;
      passer(v, alerter ? EtatV::AlerteEnvoyee : EtatV::Surveillance, maintenant);
      if (!alerter) return ActionV::Rien;
      break;                                               // premier envoi tout de suite, plus bas
    }
    case EtatV::AlerteEnvoyee:
      if (e.annuler) {
        passer(v, EtatV::Annulee, maintenant);
      } else if (e.accuseAlerte) {
        passer(v, EtatV::Acquittee, maintenant);
        return ActionV::Rien;
      }
      break;
    case EtatV::Acquittee:
      if (!e.annuler) {
        if (duree >= 30 * 60000u) passer(v, EtatV::Surveillance, maintenant);
        return ActionV::Rien;
      }
      passer(v, EtatV::Annulee, maintenant);
      break;
    case EtatV::Annulee:
      if (e.accuseAnnulation || v.envois >= 10) {
        passer(v, EtatV::Surveillance, maintenant);
        return ActionV::Rien;
      }
      break;
  }
  if ((int32_t)(maintenant - v.prochainMs) < 0) return ActionV::Rien;
  v.prochainMs = maintenant + REPETITION_MS;
  v.envois++;
  return v.etat == EtatV::Annulee ? ActionV::EnvoyerAnnulation : ActionV::EnvoyerAlerte;
}

constexpr const char* nomEtat(EtatV e) {
  switch (e) {
    case EtatV::Surveillance: return "SURVEILLANCE";
    case EtatV::CompteARebours: return "COMPTE_A_REBOURS";
    case EtatV::AlerteEnvoyee: return "ALERTE_ENVOYEE";
    case EtatV::Acquittee: return "ACQUITTEE";
    case EtatV::Annulee: return "ANNULEE";
  }
  return "?";
}
