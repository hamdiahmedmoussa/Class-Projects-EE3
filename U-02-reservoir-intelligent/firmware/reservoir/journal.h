/*
  LE JOURNAL dans la mémoire flash (LittleFS).
    /AAAA-MM-JJ.csv : une ligne par minute, les 10 derniers jours (≈ 70 ko par jour, ≈ 1,4 Mo disponibles)
    /bilans.csv     : une ligne par jour, jamais effacé
*/
#pragma once
#include <LittleFS.h>

const int JOURS_GARDES = 10;

struct BilanJour {
  uint32_t date = 0;            // 20261225 ; 0 = date inconnue
  double pompeL = 0, distribueL = 0, energieWh = 0;
  uint32_t pompageS = 0, eviteS = 0, alarmes = 0;
};

double litresParKwh(const BilanJour& j) { return j.energieWh > 1 ? j.pompeL / (j.energieWh / 1000) : 0; }

/** « 2026-12-25 » : seul format accepté pour demander un fichier (pas de « ../ »). */
bool dateCorrecte(const String& s) {
  if (s.length() != 10) return false;
  for (int i = 0; i < 10; i++) {
    if (i == 4 || i == 7 ? s[i] != '-' : !isDigit(s[i])) return false;
  }
  return true;
}

void ajouterLigne(const char* chemin, const char* entete, const char* ligne) {
  const bool nouveau = !LittleFS.exists(chemin);
  File f = LittleFS.open(chemin, "a");
  if (!f) {
    Serial.println("Journal : écriture impossible");
    return;
  }
  if (nouveau) f.println(entete);
  String texte = ligne;               // ces lignes ne contiennent pas d'autre point que celui des nombres
  texte.replace('.', SIGNE_DECIMAL);
  f.println(texte);
}

/** Efface les fichiers les plus vieux (les noms se trient comme les dates). */
void effacerVieuxJournaux() {
  while (true) {
    int nb = 0;
    String plusVieux;
    File racine = LittleFS.open("/");
    for (File f = racine.openNextFile(); f; f = racine.openNextFile()) {
      const String nom = f.name();
      if (nom.length() != 14 || !dateCorrecte(nom.substring(0, 10))) continue;
      nb++;
      if (plusVieux.isEmpty() || nom < plusVieux) plusVieux = nom;
    }
    racine.close();
    if (nb <= JOURS_GARDES || !LittleFS.remove("/" + plusVieux)) return;
  }
}

void ecrireBilan(const BilanJour& j) {
  char ligne[160];
  snprintf(ligne, sizeof(ligne), "%lu;%.0f;%.0f;%.3f;%.0f;%.2f;%.2f;%lu", (unsigned long)j.date, j.pompeL, j.distribueL,
           j.energieWh / 1000, litresParKwh(j), j.pompageS / 3600.0, j.eviteS / 3600.0, (unsigned long)j.alarmes);
  ajouterLigne("/bilans.csv", "date;litres_pompes;litres_distribues;kWh;litres_par_kWh;heures_pompage;heures_a_vide_evitees;alarmes", ligne);
}
