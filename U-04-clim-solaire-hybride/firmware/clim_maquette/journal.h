/*
  LE JOURNAL dans la mémoire flash (LittleFS, ≈ 1,4 Mo).
    /AAAA-MM-JJ.csv : une ligne toutes les 2 minutes (≈ 70 ko par jour), 12 derniers jours gardés
    /bilans.csv     : une ligne par jour, jamais effacé
*/
#pragma once
#include <LittleFS.h>
#include "indicateurs.h"

const int JOURS_GARDES = 12;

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

void ecrireBilan(const Bilan& b, const char* mode) {
  String l = String(b.date) + ";" + mode;
  l += caseCsv(b.mesureS / 3600.0, 1) + caseCsv(b.solaireWh, 0) + caseCsv(b.reseauWh, 0) + caseCsv(b.chargesWh, 0);
  l += caseCsv(partSolaire(b), 1) + caseCsv(partSolaireCorrigee(b), 1) + caseCsv(b.acheteWh / 1000.0, 3);
  l += caseCsv(b.degresHeures, 1) + caseCsv(kwhParDegreHeure(b), 5) + caseCsv(economieFdj(b, REFERENCE_KWH_PAR_DH), 1);
  l += caseCsv(pourcent(b.confortS, b.confortPossibleS), 0) + caseCsv(pourcent(b.preS, b.prePossibleS), 0);
  l += caseCsv(b.compresseurS / 3600.0, 2) + caseCsv(b.demarrages, 0) + caseCsv(b.glaceMaxKg, 2) + caseCsv(b.tExtMax, 1);
  l += caseCsv(b.socDebut, 0) + caseCsv(b.socFin, 0) + caseCsv(b.alarmes, 0);
  ajouterLigne("/bilans.csv",
               "date;mode;heures_mesurees;solaire_Wh;reseau_Wh;charges_Wh;part_solaire;part_solaire_corrigee;kWh_achetes;degres_heures;"
               "kWh_par_degre_heure;economie_FDJ;confort_pct;pre_refroidissement_pct;compresseur_h;demarrages;glace_estimee_kg;T_ext_max;"
               "batterie_debut;batterie_fin;alarmes", l);
}
