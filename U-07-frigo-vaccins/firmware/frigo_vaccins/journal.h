/*
  LE JOURNAL dans la mémoire flash (LittleFS, ≈ 1,4 Mo).
    /AAAA-MM-JJ.csv : une ligne toutes les 5 minutes (≈ 30 ko par jour), 30 derniers jours gardés
    /bilans.csv     : une ligne par jour, jamais effacé
    /evenements.csv : alarmes et acquittements
*/
#pragma once
#include <LittleFS.h>
#include "bilan.h"

const int JOURS_GARDES = 30;

/** « 2026-12-25 » : seul format accepté pour demander un fichier (pas de « ../ »). */
bool dateCorrecte(const String& s) {
  if (s.length() != 10) return false;
  for (int i = 0; i < 10; i++) {
    if (i == 4 || i == 7 ? s[i] != '-' : !isDigit(s[i])) return false;
  }
  return true;
}

/** Un nombre, ou une case vide si la mesure est absente. */
String caseCsv(double x, int decimales) {
  if (!present(x)) return ";";
  String s = String(x, (unsigned)decimales);
  s.replace('.', SIGNE_DECIMAL);
  return ";" + s;
}

void ajouterLigne(const char* chemin, const char* entete, const String& ligne) {
  const bool nouveau = !LittleFS.exists(chemin);
  File f = LittleFS.open(chemin, "a");
  if (!f) {
    Serial.println("Journal : écriture impossible");
    return;
  }
  if (nouveau) f.println(entete);
  f.println(ligne);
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

void ecrireBilan(const Bilan& b, const Glace& g) {
  String l = String(b.date) + caseCsv(b.mesureS / 3600, 1) + caseCsv(b.trouMaxS / 60, 0);
  l += caseCsv(b.produitMin, 2) + caseCsv(b.produitMax, 2) + caseCsv(b.froidS / 60, 0) + caseCsv(b.chaudS / 60, 0);
  l += caseCsv(b.energieWh, 0) + caseCsv(b.marcheS / 3600, 2) + caseCsv(b.demarrages, 0) + caseCsv(b.ouvertures, 0);
  l += caseCsv(b.extS > 0 ? b.extSomme / b.extS : ABSENT, 1) + caseCsv(b.extMax, 1) + caseCsv(b.boitierMax, 1);
  l += caseCsv(g.kg, 1) + caseCsv(b.autonomieMaxS / 3600, 1) + caseCsv(b.alarmesGraves, 0);
  ajouterLigne("/bilans.csv",
               "date;heures_mesurees;trou_max_min;produit_min;produit_max;minutes_sous_2C;minutes_sur_8C;energie_Wh;compresseur_h;demarrages;"
               "ouvertures;T_ext_moyenne;T_ext_max;T_boitier_max;glace_estimee_kg;heures_sans_soleil_entre_2_et_8C;alarmes_graves", l);
}
