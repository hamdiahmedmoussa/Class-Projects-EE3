/*
  NOTES, VOIX ET MORCEAUX (logique pure, testée dans tests/test_interrupteur.cpp)
*/
#pragma once
#include "limites.h"

/** 440 × 2^((note − 69) / 12). 0 si la note est hors des limites. */
constexpr float noteVersFrequence(int note) {
  if (note < NOTE_GRAVE || note > NOTE_AIGUE) return 0;
  return (float)(440 * __builtin_exp2((note - 69) / 12.0));
}

struct Voix {
  int note = -1;                       // -1 = libre
  float periodeUs = 0;
  double prochaineUs = 0;              // instant exact (avec décimales) : la note reste juste
  float force = 1;                     // 0 à 1 (vélocité MIDI)
  uint32_t ordre = 0;
};
struct Orgue {
  Voix voix[VOIX_MAX];
  uint32_t compteur = 0;
};

/** Le temps vient de esp_timer (64 bits, en µs). Une note de plus que VOIX_MAX remplace la plus ancienne. */
constexpr void noteOn(Orgue& o, int note, float force, double maintenant) {
  const float f = noteVersFrequence(note);
  if (f <= 0) return;
  Voix* v = nullptr;
  for (Voix& x : o.voix) if (x.note == note) v = &x;
  if (!v) for (Voix& x : o.voix) if (x.note < 0) v = &x;
  if (!v) {
    v = &o.voix[0];
    for (Voix& x : o.voix) if (x.ordre < v->ordre) v = &x;
  }
  v->note = note;
  v->periodeUs = 1e6f / f;
  v->prochaineUs = maintenant;
  v->force = force < 0 ? 0 : force > 1 ? 1 : force;
  v->ordre = ++o.compteur;
}
constexpr void noteOff(Orgue& o, int note) { for (Voix& v : o.voix) if (v.note == note) v.note = -1; }
constexpr void silence(Orgue& o) { for (Voix& v : o.voix) v.note = -1; }

constexpr float sommeFrequences(const Orgue& o) {
  float s = 0;
  for (const Voix& v : o.voix) if (v.note >= 0) s += 1e6f / v.periodeUs;
  return s;
}
/** Instant de la prochaine rafale, ou -1 s'il n'y a rien à jouer. */
constexpr double prochaineRafale(const Orgue& o) {
  double t = -1;
  for (const Voix& v : o.voix) if (v.note >= 0 && (t < 0 || v.prochaineUs < t)) t = v.prochaineUs;
  return t;
}

/** Rafale à émettre maintenant : renvoie sa durée (µs), 0 si ce n'est pas l'heure. tonUs : réglage des potentiomètres. */
constexpr uint32_t jouer(Orgue& o, float tonUs, double maintenant) {
  Voix* v = nullptr;
  for (Voix& x : o.voix) if (x.note >= 0 && x.prochaineUs <= maintenant && (!v || x.prochaineUs < v->prochaineUs)) v = &x;
  if (!v) return 0;
  v->prochaineUs += v->periodeUs;
  if (v->prochaineUs < maintenant) v->prochaineUs = maintenant + v->periodeUs;             // retard : on ne rattrape pas en rafale
  const uint32_t t = limiterTon(tonUs * v->force, sommeFrequences(o));
  // Si l'autre voix tombe juste après, on la décale : il faut 2 × T_on de silence.
  for (Voix& x : o.voix) if (&x != v && x.note >= 0 && x.prochaineUs < maintenant + 3.0 * t + 5) x.prochaineUs = maintenant + 3.0 * t + 5;
  return t;
}

// ================== MORCEAUX (domaine public) ==================
struct NoteMorceau { uint8_t note; uint8_t huitiemes; };       // note MIDI (0 = silence), durée en croches
struct Morceau { const char* nom; const NoteMorceau* notes; int n; int crocheMs; };

constexpr NoteMorceau GAMME[] = {{60, 4}, {62, 4}, {64, 4}, {65, 4}, {67, 4}, {69, 4}, {71, 4}, {72, 4}};   // Do4 à Do5 : essai E10
constexpr NoteMorceau FRERE_JACQUES[] = {
  {60, 2}, {62, 2}, {64, 2}, {60, 2}, {60, 2}, {62, 2}, {64, 2}, {60, 2}, {64, 2}, {65, 2}, {67, 4}, {64, 2}, {65, 2}, {67, 4},
  {67, 1}, {69, 1}, {67, 1}, {65, 1}, {64, 2}, {60, 2}, {67, 1}, {69, 1}, {67, 1}, {65, 1}, {64, 2}, {60, 2},
  {60, 2}, {55, 2}, {60, 4}, {60, 2}, {55, 2}, {60, 4}};
constexpr NoteMorceau HYMNE_A_LA_JOIE[] = {
  {64, 2}, {64, 2}, {65, 2}, {67, 2}, {67, 2}, {65, 2}, {64, 2}, {62, 2}, {60, 2}, {60, 2}, {62, 2}, {64, 2}, {64, 3}, {62, 1}, {62, 4},
  {64, 2}, {64, 2}, {65, 2}, {67, 2}, {67, 2}, {65, 2}, {64, 2}, {62, 2}, {60, 2}, {60, 2}, {62, 2}, {64, 2}, {62, 3}, {60, 1}, {60, 4}};
constexpr Morceau MORCEAUX[] = {{"gamme Do4-Do5", GAMME, sizeof(GAMME) / sizeof(GAMME[0]), 250},
                                {"Frère Jacques", FRERE_JACQUES, sizeof(FRERE_JACQUES) / sizeof(FRERE_JACQUES[0]), 250},
                                {"Hymne à la joie", HYMNE_A_LA_JOIE, sizeof(HYMNE_A_LA_JOIE) / sizeof(HYMNE_A_LA_JOIE[0]), 230}};
constexpr int NB_MORCEAUX = sizeof(MORCEAUX) / sizeof(MORCEAUX[0]);
