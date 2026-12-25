/*
  REJOUER UN ENREGISTREMENT DE CHOC SUR ORDINATEUR (essai T0)
  Utilise le MÊME fichier detection.h que l'ESP32 : ce qu'on règle ici vaut pour la carte.

    g++ -std=c++17 -O2 -o rejouer_crash logiciel/rejouer_crash.cpp
    ./rejouer_crash enregistrement.csv [fréquence_Hz] [vitesse_kmh]

  Le fichier a trois colonnes x;y;z en g (la commande « d 3 » du boîtier donne ce format). Les lignes
  qui ne sont pas des nombres sont sautées. Fréquence par défaut : 800 Hz ; une autre fréquence est
  ramenée à 800 Hz. Il faut au moins 0,3 s de mesures calmes avant le choc : elles donnent la verticale.
*/
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "../firmware/sentinelle/detection.h"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::fprintf(stderr, "Usage : rejouer_crash enregistrement.csv [frequence_Hz] [vitesse_kmh]\n");
    return 2;
  }
  const double frequence = argc > 2 ? std::atof(argv[2]) : FREQUENCE_HZ;
  const float vitesse = argc > 3 ? (float)std::atof(argv[3]) : ABSENT;
  std::FILE* f = std::fopen(argv[1], "r");
  if (!f || frequence <= 0) {
    std::fprintf(stderr, "Fichier illisible ou frequence incorrecte.\n");
    return 2;
  }
  std::vector<Vec> brut;
  char ligne[256];
  while (std::fgets(ligne, sizeof(ligne), f)) {
    for (char* c = ligne; *c; c++) if (*c == ',') *c = '.';    // virgule décimale acceptée
    Vec v;
    if (std::sscanf(ligne, "%f;%f;%f", &v.x, &v.y, &v.z) == 3) brut.push_back(v);
  }
  std::fclose(f);
  if (brut.size() < (size_t)(0.5 * frequence)) {
    std::fprintf(stderr, "Moins de 0,5 s de mesures.\n");
    return 2;
  }

  Vec somme;
  const int calmes = (int)(0.3 * frequence);
  for (int i = 0; i < calmes; i++) somme = somme + brut[i];
  const Vec verticale = unitaire(somme);

  Detecteur d;
  int declenchements = 0, violents = 0;
  const double pas = frequence / FREQUENCE_HZ;
  for (double t = 0; t < brut.size() - 1; t += pas) {
    const size_t i = (size_t)t;
    const float part = (float)(t - i);
    const Mesure m = ajouterMesure(d, brut[i] * (1 - part) + brut[i + 1] * part, verticale);
    if (m == Mesure::Debut) declenchements++;
    if (m != Mesure::Fin) continue;
    const bool violent = estChocViolent(d.choc, vitesse);
    violents += violent;
    std::printf("%.3f s : dV horizontal %.2f m/s, vertical %.2f m/s, pic %.1f g -> %s\n", t / frequence, d.choc.deltaV, d.choc.deltaVVerticale,
                d.choc.pic, violent ? "CHOC VIOLENT" : "ignore");
  }
  std::printf("%s : %d pre-declenchement(s), %d choc(s) violent(s)\n", argv[1], declenchements, violents);
  return violents ? 0 : 1;                 // 0 = choc détecté : pratique pour compter sur beaucoup de fichiers
}
