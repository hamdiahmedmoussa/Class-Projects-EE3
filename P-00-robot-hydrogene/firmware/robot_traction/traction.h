/*
  LOGIQUE DES ROUES DU ROBOT (aucun accès au matériel : testée sans carte, tests/test_traction.cpp)
  Vitesse de chaque roue, position du robot, et surtout : quand il faut s'arrêter.
  Unités : mètres, secondes, radians. Avancer = positif ; tourner à gauche = positif.
  ⚠️ Relancer les tests après toute modification.
*/
#pragma once
#include <cstdint>

constexpr float ABSENT = __builtin_nanf("");
constexpr float PI_F = 3.14159265f;
constexpr bool present(float x) { return x == x; }
constexpr float absolu(float x) { return x < 0 ? -x : x; }
constexpr float plusPetit(float a, float b) { return a < b ? a : b; }
/** Une valeur illisible (« nan ») devient 0 : dans le doute, on ne bouge pas. */
constexpr float borner(float x, float limite) { return !present(x) ? 0 : x > limite ? limite : x < -limite ? -limite : x; }
constexpr float approcher(float x, float but, float pas) { return but > x + pas ? x + pas : but < x - pas ? x - pas : but; }
constexpr float angleCourt(float a) {
  while (a > PI_F) a -= 2 * PI_F;
  while (a < -PI_F) a += 2 * PI_F;
  return a;
}

// ================== RÉGLAGES ==================
constexpr float VITESSE_LIMITE = 0.5f;        // m/s : limite de sécurité du dossier, jamais plus
constexpr float VITESSE_PRUDENTE = 0.2f;      // quand un capteur manque
constexpr float VITESSE_ACCOSTAGE = 0.05f;
constexpr float ROTATION_LIMITE = 1.0f;       // rad/s
constexpr float RAMPE = 0.5f;                 // m/s² en marche normale
constexpr float RAMPE_URGENCE = 1.5f;         // m/s² : 0,5 m/s → 0 en 0,33 s et 8 cm ; plus fort, le robot chargé peut basculer
constexpr float RAMPE_ROTATION = 3.0f;        // rad/s²
constexpr float DISTANCE_ARRET = 0.30f;       // obstacle : arrêt à 30 cm
constexpr float DISTANCE_ACCOSTAGE = 0.03f;
constexpr float INCLINAISON_MAX = 15;         // degrés (pentes prévues < 10°)
constexpr uint32_t LIAISON_MAX_MS = 200;      // sans consigne depuis 0,2 s → arrêt
constexpr float LIBRE = 4.0f;                 // le laser répond, mais ne voit rien

struct Reglages {
  float impulsionsParTour = 0;                // impulsions comptées pour UN tour de ROUE (codeur × réducteur × 4)
  float diametre = 0.150f, voie = 0.45f;
  float vitessePleine = 0.785f;               // m/s à 100 % de commande, roues en l'air
  float vitesseMax = VITESSE_PRUDENTE;
  float frottement = 0.04f;                   // commande qui fait tout juste tourner la roue
  float kp = 1.0f, ki = 5.0f;
};
constexpr bool reglagesValides(const Reglages& r) {
  return r.impulsionsParTour >= 100 && r.diametre > 0.05f && r.diametre < 0.3f && r.voie > 0.2f && r.voie < 0.8f && r.vitessePleine > 0.3f &&
         r.vitessePleine < 2 && r.vitesseMax > 0 && r.vitesseMax <= VITESSE_LIMITE && r.frottement >= 0 && r.frottement < 0.2f && r.kp >= 0 && r.ki >= 0;
}

// ================== ÉTAT ==================
/** Arrêt VERROUILLÉ : il faut supprimer la cause puis réarmer. Rien ne repart seul. */
enum class Cause : uint8_t { Aucune, AArmer, Urgence, PareChocs, Inclinaison, RoueBloquee, CodeurInverse, TropVite };
constexpr const char* nomCause(Cause c) {
  const char* const noms[] = {"marche", "à armer", "ARRÊT D'URGENCE", "PARE-CHOCS", "INCLINAISON", "ROUE BLOQUÉE OU CODEUR DÉBRANCHÉ", "CODEUR OU MOTEUR INVERSÉ",
                              "TROP VITE"};
  return noms[(int)c];
}
/** Ralentissement ou arrêt SANS verrou : le mouvement reprend quand la raison disparaît. */
enum class Limite : uint8_t { Aucune, Liaison, AttendZero, Obstacle, LaserMuet, InclinaisonMuette };
constexpr const char* nomLimite(Limite l) {
  const char* const noms[] = {"", "pas de consigne", "attend une consigne nulle", "obstacle", "laser muet", "capteur d'inclinaison muet"};
  return noms[(int)l];
}
enum class Refus : uint8_t { Aucun, Urgence, PareChocs, Inclinaison, Roule };
constexpr const char* nomRefus(Refus r) {
  const char* const noms[] = {"", "arrêt d'urgence enfoncé", "pare-chocs encore touché", "robot trop incliné", "le robot roule encore"};
  return noms[(int)r];
}

struct Roue {
  float vitesse = 0, integrale = 0, commande = 0;   // commande : -1 à +1
  float bloqueeS = 0, inverseeS = 0;
};
struct Entrees {
  float dt = 0.01f;
  bool urgenceRelachee = false, pareChocsLibre = false;   // contacts fermés = tout va bien ; fil coupé = arrêt
  float inclinaison = ABSENT;                             // degrés ; ABSENT = capteur muet
  float lacet = ABSENT;                                   // radians
  float avant = ABSENT, arriere = ABSENT;                 // m : obstacle le plus proche ; ABSENT = laser muet
  float v = 0, w = 0;                                     // consigne
  uint32_t ageConsigneMs = 0xFFFFFFFF;
  bool accostage = false, rearmer = false;
  int32_t impulsionsG = 0, impulsionsD = 0;               // depuis l'étape précédente
};
struct Robot {
  Cause cause = Cause::AArmer;
  Limite limite = Limite::Aucune;
  bool attendZero = true;
  int touches = 0;
  float inclineS = 0, arretS = 0;
  float v = 0, w = 0;                                     // consigne après les rampes
  Roue g, d;
  float x = 0, y = 0, cap = 0, parcouru = 0, lacetAvant = ABSENT;
};

// ================== CALCULS ==================
/** Vitesse permise pour pouvoir encore s'arrêter avant l'obstacle (freinage à 0,4 m/s²). */
constexpr float vitessePermise(float distance, float arret) {
  return !present(distance) || distance <= arret ? 0 : __builtin_sqrtf(2 * 0.4f * (distance - arret));
}
constexpr float inclinaisonTotale(float roulis, float tangage) { return __builtin_sqrtf(roulis * roulis + tangage * tangage); }

/** Les mesures servent même à l'arrêt : le robot peut être poussé à la main. */
constexpr void mesurer(Robot& r, const Entrees& e, const Reglages& reg) {
  const float pas = PI_F * reg.diametre / reg.impulsionsParTour;
  const float dg = e.impulsionsG * pas, dd = e.impulsionsD * pas, lisse = e.dt / (0.03f + e.dt);
  r.g.vitesse += (dg / e.dt - r.g.vitesse) * lisse;
  r.d.vitesse += (dd / e.dt - r.d.vitesse) * lisse;
  // Cap : le BNO085 s'il répond (il ne se trompe pas quand une roue glisse), sinon les codeurs.
  const float tourne = present(e.lacet) && present(r.lacetAvant) ? angleCourt(e.lacet - r.lacetAvant) : (dd - dg) / reg.voie;
  r.lacetAvant = e.lacet;
  const float ds = (dg + dd) / 2, milieu = r.cap + tourne / 2;
  r.x += ds * __builtin_cosf(milieu);
  r.y += ds * __builtin_sinf(milieu);
  r.cap = angleCourt(r.cap + tourne);
  r.parcouru += ds;
}
constexpr bool immobile(const Robot& r) { return absolu(r.g.vitesse) < 0.02f && absolu(r.d.vitesse) < 0.02f; }

constexpr void verrouiller(Robot& r, Cause c) {
  if (r.cause != Cause::Aucune && r.cause != Cause::AArmer && c != Cause::Urgence) return;   // garder la première cause
  if (r.cause != c) r.arretS = 0;
  r.cause = c;
}
constexpr void surveiller(Robot& r, const Entrees& e) {
  r.touches = e.pareChocsLibre ? 0 : r.touches + 1;
  r.inclineS = present(e.inclinaison) && e.inclinaison > INCLINAISON_MAX ? r.inclineS + e.dt : 0;
  if (!e.urgenceRelachee) verrouiller(r, Cause::Urgence);
  if (r.touches >= 2) verrouiller(r, Cause::PareChocs);
  if (r.inclineS >= 0.2f) verrouiller(r, Cause::Inclinaison);
  if (absolu(r.g.vitesse) > 1.5f * VITESSE_LIMITE || absolu(r.d.vitesse) > 1.5f * VITESSE_LIMITE) verrouiller(r, Cause::TropVite);
}
constexpr Refus rearmer(Robot& r, const Entrees& e) {
  if (r.cause == Cause::Aucune) return Refus::Aucun;
  if (!e.urgenceRelachee) return Refus::Urgence;
  if (!e.pareChocsLibre) return Refus::PareChocs;
  if (present(e.inclinaison) && e.inclinaison > INCLINAISON_MAX) return Refus::Inclinaison;
  if (!immobile(r)) return Refus::Roule;
  r.cause = Cause::Aucune;
  r.attendZero = true;                        // une ancienne consigne ne fait pas repartir le robot
  r.v = r.w = r.arretS = 0;
  r.g = r.d = Roue{};
  return Refus::Aucun;
}

/** Consigne demandée → consigne permise. */
constexpr void limiter(Robot& r, const Entrees& e, const Reglages& reg, float& v, float& w) {
  v = borner(e.v, reg.vitesseMax);
  w = borner(e.w, ROTATION_LIMITE);
  r.limite = Limite::Aucune;
  const bool perdue = e.ageConsigneMs > LIAISON_MAX_MS;
  if (perdue || (v == 0 && w == 0)) r.attendZero = false;
  if (perdue || r.attendZero) {
    r.limite = perdue ? Limite::Liaison : Limite::AttendZero;
    v = w = 0;
    return;
  }
  if (!present(e.inclinaison) && absolu(v) > VITESSE_PRUDENTE) {
    v = borner(v, VITESSE_PRUDENTE);
    r.limite = Limite::InclinaisonMuette;
  }
  if (e.accostage) v = borner(v, VITESSE_ACCOSTAGE);
  const float distance = v >= 0 ? e.avant : e.arriere;
  const float permise = vitessePermise(distance, e.accostage ? DISTANCE_ACCOSTAGE : DISTANCE_ARRET);
  if (absolu(v) > permise) {
    v = borner(v, permise);                   // tourner sur place reste possible, pour se dégager
    r.limite = present(distance) ? Limite::Obstacle : Limite::LaserMuet;
  }
  // La roue la plus rapide ne dépasse pas la limite : on réduit les deux vitesses ensemble (même virage).
  const float rapide = absolu(v) + absolu(w) * reg.voie / 2;
  if (rapide > VITESSE_LIMITE) {
    v *= VITESSE_LIMITE / rapide;
    w *= VITESSE_LIMITE / rapide;
  }
}

/** Une roue : commande prévue + correction (limitée, pour qu'un codeur en panne n'emballe pas le moteur). */
constexpr void asservir(Robot& r, Roue& m, float consigne, float dt, const Reglages& reg) {
  const float signe = consigne > 0 ? 1.0f : consigne < 0 ? -1.0f : 0.0f;
  const float erreur = consigne - m.vitesse;
  m.integrale = borner(m.integrale + reg.ki * erreur * dt, 0.35f);
  m.commande = borner(consigne / reg.vitessePleine + signe * reg.frottement + borner(reg.kp * erreur + m.integrale, 0.35f), 1);
  const bool bloquee = absolu(m.vitesse) < 0.01f && (absolu(consigne) >= 0.05f || absolu(m.commande) > 0.25f);
  const bool inversee = absolu(consigne) > 0.05f && absolu(m.vitesse) > 0.05f && consigne * m.vitesse < 0;
  m.bloqueeS = bloquee ? m.bloqueeS + dt : 0;
  m.inverseeS = inversee ? m.inverseeS + dt : 0;
  if (m.inverseeS >= 0.2f) verrouiller(r, Cause::CodeurInverse);
  else if (m.bloqueeS >= 0.6f) verrouiller(r, Cause::RoueBloquee);
}
constexpr void couper(Robot& r) {
  r.v = r.w = 0;
  r.g.commande = r.d.commande = r.g.integrale = r.d.integrale = 0;
  r.g.bloqueeS = r.d.bloqueeS = r.g.inverseeS = r.d.inverseeS = 0;
}

/** Une étape toutes les 10 ms. Le résultat est dans r.g.commande et r.d.commande. */
constexpr Refus etape(Robot& r, const Entrees& e, const Reglages& reg) {
  mesurer(r, e, reg);
  surveiller(r, e);
  const Refus refus = e.rearmer ? rearmer(r, e) : Refus::Aucun;

  if (r.cause != Cause::Aucune) {
    r.limite = Limite::Aucune;
    r.arretS += e.dt;
    // Pare-chocs, inclinaison : freinage rapide mais contrôlé. Autres causes : commande nulle tout de suite.
    const bool freiner = (r.cause == Cause::PareChocs || r.cause == Cause::Inclinaison) && r.arretS < 1;
    if (!freiner) {
      couper(r);
      return refus;
    }
  }
  float v = 0, w = 0;
  if (r.cause == Cause::Aucune) limiter(r, e, reg, v, w);
  // Obstacle, liaison perdue ou verrou : rampe rapide. Pour accélérer, toujours la rampe normale.
  const bool vite = r.cause != Cause::Aucune || r.limite != Limite::Aucune;
  const bool ralentit = absolu(v) < absolu(r.v);
  r.v = approcher(r.v, v, (vite && ralentit ? RAMPE_URGENCE : RAMPE) * e.dt);
  r.w = approcher(r.w, w, RAMPE_ROTATION * e.dt);
  if (r.v == 0 && r.w == 0 && immobile(r)) {
    couper(r);
    return refus;
  }
  asservir(r, r.g, r.v - r.w * reg.voie / 2, e.dt, reg);
  asservir(r, r.d, r.v + r.w * reg.voie / 2, e.dt, reg);
  if (r.cause != Cause::Aucune && r.cause != Cause::PareChocs && r.cause != Cause::Inclinaison) couper(r);
  return refus;
}

// ================== BNO085 EN MODE « RVC » ==================
/** 19 octets, 100 fois par seconde : AA AA, numéro, lacet, tangage, roulis (0,01°), accélérations, réserve, somme. */
struct Attitude {
  float lacet = 0, tangage = 0, roulis = 0;   // degrés
};
constexpr int16_t entier16(const uint8_t* p) { return (int16_t)(p[0] | p[1] << 8); }
constexpr bool decoderRvc(const uint8_t* t, Attitude& a) {
  if (t[0] != 0xAA || t[1] != 0xAA) return false;
  uint8_t somme = 0;
  for (int i = 2; i < 18; i++) somme += t[i];
  if (somme != t[18]) return false;
  a = {entier16(t + 3) * 0.01f, entier16(t + 5) * 0.01f, entier16(t + 7) * 0.01f};
  return true;
}

// ================== MESSAGES AVEC LE RASPBERRY PI ==================
/** Trame « $...*HH » : HH = OU exclusif des caractères entre $ et *, en hexadécimal majuscule. */
constexpr uint8_t sommeTrame(const char* s) {
  uint8_t x = 0;
  for (; *s && *s != '*'; s++) x ^= (uint8_t)*s;
  return x;
}
constexpr bool trameValide(const char* s) {
  if (*s != '$') return false;
  const char* p = s + 1;
  while (*p && *p != '*') p++;
  if (*p != '*' || !p[1] || !p[2] || p[3]) return false;
  const char* const hex = "0123456789ABCDEF";
  const uint8_t x = sommeTrame(s + 1);
  return p[1] == hex[x >> 4] && p[2] == hex[x & 15];
}

// ================== ROBOT IMAGINAIRE ==================
struct Simulation {
  float vg = 0, vd = 0, resteG = 0, resteD = 0;            // vraies vitesses des roues
  float cap = 0, avant = 0, obstacle = 3;                  // obstacle fixe à 3 m devant le départ
  bool urgence = false, choc = false, incline = false, codeurCoupe = false, codeurInverse = false, bloquee = false;
};
constexpr void simuler(Simulation& s, const Robot& r, Entrees& e, const Reglages& reg) {
  const float k = e.dt / (0.12f + e.dt);
  const auto moteur = [&](float c) { return absolu(c) < reg.frottement ? 0.0f : (c - (c > 0 ? 1 : -1) * reg.frottement) * reg.vitessePleine; };
  s.vg = s.bloquee ? 0 : s.vg + (moteur(r.g.commande) - s.vg) * k;
  s.vd += (moteur(r.d.commande) - s.vd) * k;
  const float parMetre = reg.impulsionsParTour / (PI_F * reg.diametre);
  s.resteG += s.vg * e.dt * parMetre;
  s.resteD += s.vd * e.dt * parMetre;
  e.impulsionsG = (int32_t)s.resteG;
  e.impulsionsD = (int32_t)s.resteD;
  s.resteG -= e.impulsionsG;
  s.resteD -= e.impulsionsD;
  if (s.codeurCoupe) e.impulsionsG = 0;
  if (s.codeurInverse) e.impulsionsG = -e.impulsionsG;
  s.cap = angleCourt(s.cap + (s.vd - s.vg) / reg.voie * e.dt);
  s.avant += (s.vg + s.vd) / 2 * e.dt * __builtin_cosf(s.cap);
  e.lacet = s.cap;
  e.inclinaison = s.incline ? 20 : 1;
  e.urgenceRelachee = !s.urgence;
  e.pareChocsLibre = !s.choc;
  // Le mur n'est vu que si le robot le regarde.
  e.avant = __builtin_cosf(s.cap) > 0.8f ? plusPetit(LIBRE, s.obstacle - s.avant) : LIBRE;
  e.arriere = LIBRE;
}
