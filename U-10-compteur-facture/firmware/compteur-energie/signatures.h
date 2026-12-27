/*
  RECONNAÎTRE LES APPAREILS (sans rien qui dépende de l'ESP32 : tests/test_facture.cpp)
  Quand un appareil s'allume, la puissance de la maison fait un SAUT ; quand il s'éteint, le saut inverse.
  La taille du saut est sa « signature » : ΔP (watts) et, si la tension est mesurée, ΔQ (vars).
  Limite connue : une clim « inverter » change de puissance en continu et ne fait pas de saut net.
*/
#pragma once
#include <math.h>
#include <stdint.h>

constexpr float TOLERANCE = 0.15f;             // ± 15 % sur la signature
constexpr int NB_APPAREILS = 10, TAILLE_NOM = 24;
constexpr float valeurAbsolue(float x) { return x < 0 ? -x : x; }
constexpr float plusGrand(float a, float b) { return a > b ? a : b; }

// ================== DÉTECTER LES SAUTS ==================
struct Saut {
  float dp = 0, dq = 0;                        // positif = un appareil s'allume
};
struct Detecteur {
  float p[3] = {}, q[3] = {};                  // les 3 dernières secondes
  int n = 0, attente = 0;
  float palierP = 0, palierQ = 0;
  bool pret = false;
};
/** À appeler chaque seconde. Vrai quand la puissance s'est posée sur un nouveau palier (3 s stables). */
constexpr bool suivre(Detecteur& d, float p, float q, float seuil, Saut& saut) {
  for (int i = 0; i < 2; i++) {
    d.p[i] = d.p[i + 1];
    d.q[i] = d.q[i + 1];
  }
  d.p[2] = p;
  d.q[2] = q;
  if (d.n < 3) d.n++;
  if (d.n < 3) return false;
  float mini = p, maxi = p;
  for (float x : d.p) {
    if (x < mini) mini = x;
    if (x > maxi) maxi = x;
  }
  const float mp = (d.p[0] + d.p[1] + d.p[2]) / 3, mq = (d.q[0] + d.q[1] + d.q[2]) / 3;
  const bool stable = maxi - mini <= plusGrand(seuil / 4, 0.03f * mp);
  const float ecart = mp - d.palierP;
  if (d.pret && valeurAbsolue(ecart) < seuil) {
    if (stable) {                              // petites variations : le palier suit doucement
      d.palierP += ecart * 0.05f;
      d.palierQ += (mq - d.palierQ) * 0.05f;
      d.attente = 0;
    }
    return false;
  }
  if (!stable && ++d.attente < 60) return false;   // attendre la fin du pic de démarrage
  const bool vrai = d.pret && stable;              // instable depuis 1 min : on repart d'ici, sans rien conclure
  saut = {ecart, mq - d.palierQ};
  d.palierP = mp;
  d.palierQ = mq;
  d.pret = true;
  d.attente = 0;
  return vrai;
}

// ================== LES APPAREILS APPRIS ==================
struct Appareil {
  char nom[TAILLE_NOM] = {};                   // vide = place libre
  float dp = 0, dq = 0;                        // signature apprise
  uint16_t dureeMaxMin = 0;                    // alerte s'il reste allumé plus longtemps ; 0 = jamais
  bool allume = false;
  float watts = 0;                             // taille du dernier saut
  uint32_t allumeS = 0;
  double kwhJour = 0, kwhCycle = 0;
};
struct Appareils {
  Appareil liste[NB_APPAREILS];
  int tropS = 0;                               // depuis combien de temps la somme dépasse la mesure
};
constexpr bool existe(const Appareil& a) { return a.nom[0] != '\0'; }

/** Écart entre un saut et une signature (0 = identique). Sans mesure de tension, seul ΔP compte. */
constexpr float distance(const Appareil& a, float dp, float dq, bool avecQ) {
  const float x = (dp - a.dp) / a.dp, y = avecQ ? (dq - a.dq) / plusGrand(valeurAbsolue(a.dq), 0.15f * a.dp + 50) : 0;
  return sqrtf(x * x + y * y);
}
/** L'appareil le plus ressemblant parmi ceux qui PEUVENT faire ce saut : on n'allume pas ce qui est déjà allumé. */
constexpr int reconnaitre(const Appareils& l, const Saut& s, bool avecQ) {
  const bool allumage = s.dp > 0;
  const float dp = valeurAbsolue(s.dp), dq = allumage ? s.dq : -s.dq;
  int choix = -1;
  float mieux = TOLERANCE;
  for (int i = 0; i < NB_APPAREILS; i++) {
    const Appareil& a = l.liste[i];
    if (!existe(a) || a.allume == allumage) continue;
    const float d = distance(a, dp, dq, avecQ);
    if (d < mieux) {
      mieux = d;
      choix = i;
    }
  }
  return choix;
}
/** Allumer ce qui est éteint, éteindre ce qui est allumé. */
constexpr void basculer(Appareil& a) {
  a.allume = !a.allume;
  a.watts = a.allume ? a.dp : 0;
  a.allumeS = 0;
}
/** Deux appareils changent dans les mêmes 3 secondes : chercher la paire dont la somme donne ce saut (à 6 % près). */
constexpr bool reconnaitrePaire(const Appareils& l, const Saut& s, bool avecQ, int& un, int& deux) {
  float mieux = 0.06f;
  un = deux = -1;
  for (int i = 0; i < NB_APPAREILS; i++) {
    for (int j = i + 1; j < NB_APPAREILS; j++) {
      const Appareil &a = l.liste[i], &b = l.liste[j];
      if (!existe(a) || !existe(b)) continue;
      const float sa = a.allume ? -1 : 1, sb = b.allume ? -1 : 1, taille = a.dp + b.dp;
      const float x = (s.dp - sa * a.dp - sb * b.dp) / taille, y = avecQ ? (s.dq - sa * a.dq - sb * b.dq) / taille : 0;
      const float d = sqrtf(x * x + y * y);
      if (d < mieux) {
        mieux = d;
        un = a.dp >= b.dp ? i : j;                 // le plus gros d'abord
        deux = i + j - un;
      }
    }
  }
  return un >= 0;
}
/** Range le saut : rend le numéro de l'appareil, ou -1 (« autres »). second : le 2e appareil si deux ont changé ensemble. */
constexpr int attribuer(Appareils& l, const Saut& s, bool avecQ, int* second = nullptr) {
  if (second) *second = -1;
  const int i = reconnaitre(l, s, avecQ);
  if (i < 0) {
    int un = -1, deux = -1;
    if (!reconnaitrePaire(l, s, avecQ, un, deux)) return -1;
    basculer(l.liste[un]);
    basculer(l.liste[deux]);
    if (second) *second = deux;
    return un;
  }
  Appareil& a = l.liste[i];
  a.allume = s.dp > 0;
  a.watts = a.allume ? s.dp : 0;
  a.allumeS = 0;
  return i;
}
constexpr float sommeAllumes(const Appareils& l) {
  float w = 0;
  for (const Appareil& a : l.liste) if (a.allume) w += a.watts;
  return w;
}
/** Énergie de chaque appareil. Si une extinction a été manquée, la somme dépasse la mesure : on corrige après 10 s. */
constexpr void compterAppareils(Appareils& l, float puissance, float dureeS) {
  float somme = sommeAllumes(l);
  l.tropS = somme > puissance + plusGrand(60, 0.2f * puissance) ? l.tropS + 1 : 0;
  while (l.tropS >= 10 && somme > puissance + 60) {
    int choix = -1;
    float mieux = 0;
    for (int i = 0; i < NB_APPAREILS; i++) {
      if (!l.liste[i].allume) continue;
      const float reste = valeurAbsolue(somme - l.liste[i].watts - puissance);
      if (choix < 0 || reste < mieux) {
        choix = i;
        mieux = reste;
      }
    }
    if (choix < 0) break;
    l.liste[choix].allume = false;
    l.liste[choix].watts = 0;
    l.liste[choix].allumeS = 0;
    somme = sommeAllumes(l);
  }
  const float part = somme > puissance ? puissance / somme : 1;   // jamais plus que l'énergie mesurée
  for (Appareil& a : l.liste) {
    if (!a.allume) continue;
    const double kwh = (double)a.watts * part * dureeS / 3600000.0;
    a.kwhJour += kwh;
    a.kwhCycle += kwh;
    a.allumeS += (uint32_t)(dureeS + 0.5f);
  }
}

// ================== APPRENDRE ==================
/** Recopie un nom sans les caractères qui casseraient la page ou le fichier CSV, sans couper une lettre accentuée. */
constexpr void nettoyerNom(const char* source, char* nom) {
  int n = 0;
  for (; *source && n < TAILLE_NOM - 1; source++) {
    const unsigned char c = (unsigned char)*source;
    if (c >= 32 && c != 127 && c != '"' && c != '\\' && c != ';' && c != '<' && c != '>' && c != '&') nom[n++] = *source;
  }
  if (((unsigned char)*source & 0xC0) == 0x80) {                  // coupé au milieu d'une lettre accentuée
    while (n && ((unsigned char)nom[n - 1] & 0xC0) == 0x80) n--;
    if (n) n--;
  }
  while (n && nom[n - 1] == ' ') n--;
  for (int i = n; i < TAILLE_NOM; i++) nom[i] = '\0';
}
constexpr bool memeNom(const char* a, const char* b) {
  while (*a && *a == *b) {
    a++;
    b++;
  }
  return *a == *b;
}

struct Apprentissage {
  char nom[TAILLE_NOM] = {};                   // vide = pas d'apprentissage en cours
  int n = 0, resteS = 0;
  float dp = 0, dq = 0;
};
constexpr int ALLUMAGES_POUR_APPRENDRE = 3;
/** Un saut pendant l'apprentissage. Vrai après 3 allumages semblables (à 25 % près). */
constexpr bool apprendre(Apprentissage& a, const Saut& s) {
  if (!a.nom[0] || s.dp <= 0) return false;
  if (a.n && valeurAbsolue(s.dp - a.dp) > 0.25f * a.dp) a.n = 0;  // trop différent : on recommence avec celui-ci
  a.dp = (a.dp * a.n + s.dp) / (a.n + 1);
  a.dq = (a.dq * a.n + s.dq) / (a.n + 1);
  return ++a.n >= ALLUMAGES_POUR_APPRENDRE;
}
/** Ajoute l'appareil, ou met à jour sa signature s'il existe déjà. Faux si les 10 places sont prises. */
constexpr bool ajouterAppareil(Appareils& l, const char* nom, float dp, float dq) {
  Appareil* place = nullptr;
  for (Appareil& a : l.liste) {
    if (memeNom(a.nom, nom)) {
      place = &a;
      break;
    }
    if (!place && !existe(a)) place = &a;
  }
  if (!place || !nom[0] || dp <= 0) return false;
  nettoyerNom(nom, place->nom);
  place->dp = dp;
  place->dq = dq;
  return true;
}
