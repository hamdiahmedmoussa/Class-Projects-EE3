/*
  LA CARTE SD
    /AAAA-MM-JJ_essai.csv : une ligne par minute, une journée de 6 h à 6 h par fichier
    /bilans.csv           : une ligne par journée
  Une mesure absente laisse une case VIDE.
*/
#pragma once
#include <SD.h>
#include <stdarg.h>
#include "materiel.h"
#include "bilan.h"

bool carteOk = false;

/** Une ligne de CSV qui se construit case par case. */
struct Ligne {
  char texte[600] = "";
  size_t n = 0;
  void ecrire(const char* format, ...) {
    va_list a;
    va_start(a, format);
    const int k = vsnprintf(texte + n, sizeof(texte) - n, format, a);
    va_end(a);
    if (k > 0) n = min(n + k, sizeof(texte) - 1);
  }
  void caseNombre(double x, int decimales) {
    const size_t debut = n;
    if (present(x)) ecrire(";%.*f", decimales, x);
    else ecrire(";");
    for (size_t i = debut; i < n; i++) if (texte[i] == '.') texte[i] = SIGNE_DECIMAL;
  }
};

void texteDate(long long t, char (&d)[11]) {
  const time_t s = t;
  tm x;
  gmtime_r(&s, &x);
  strftime(d, sizeof(d), "%Y-%m-%d", &x);
}
/** Date du matin où la journée de mesure a commencé. */
void dateDuJour(long jour, char (&d)[11]) { texteDate(jour * 86400LL + HEURE_DEBUT_JOUR * 3600, d); }

const char* const ENTETE_MESURES =
  "date;heure;T_air;HR_air;eau_air_g_m3;rosee;T_caisson;HR_caisson;T_sortie;HR_sortie;T_absorbeur;"
  "T_plaque2;T_plaque3;T_plaque4;T_plaque5;T_eau_mer;T_lit;T_condenseur_B;T_boitier;"
  "masse1_g;masse2_g;TDS_mg_L;soleil_W_m2;conso_W;batterie_V;ventilateur;alarmes";

Ligne ligneMesures(long long t, const Mesures& m, bool ventilateur, uint16_t alarmes) {
  Ligne l;
  char date[11] = "";
  if (t) texteDate(t, date);
  l.ecrire(t ? "%s;%02d:%02d" : "%s;", date, (int)(t % 86400 / 3600), (int)(t % 3600 / 60));
  l.caseNombre(m.tAir, 1);
  l.caseNombre(m.hrAir, 1);
  l.caseNombre(humiditeAbsolue(m.tAir, m.hrAir), 1);
  l.caseNombre(pointDeRosee(m.tAir, m.hrAir), 1);
  for (float x : {m.tCaisson, m.hrCaisson, m.tSortie, m.hrSortie, m.tAbsorbeur}) l.caseNombre(x, 1);
  for (float x : m.sondes) l.caseNombre(x, 1);
  for (float x : m.masse) l.caseNombre(x, 1);
  l.caseNombre(m.tds, 0);
  l.caseNombre(m.eclairement, 0);
  l.caseNombre(m.puissance, 2);
  l.caseNombre(m.batterie, 2);
  l.ecrire(";%d;%u", ventilateur, alarmes);
  return l;
}

const char* const ENTETE_BILANS =
  "jour;essai;complet;heures_mesurees;litres_1;L_m2_1;rendement_pct_1;kWh_soleil_par_L_1;litres_2;L_m2_2;rendement_pct_2;"
  "kWh_soleil_par_L_2;kWh_elec_par_L;soleil_kWh_m2;elec_Wh;ventilateur_h;TDS_moyen;T_nuit;HR_nuit;eau_air_nuit_g_m3;"
  "T_air_max;T_absorbeur_max;T_lit_max;T_boitier_max";

Ligne ligneBilan(const Bilan& b, const char* essai) {
  Ligne l;
  char date[11];
  dateDuJour(b.jour, date);
  l.ecrire("%s;%s;%s", date, essai, complete(b) ? "oui" : "non");
  l.caseNombre(b.minutes / 60, 1);
  const double surfaces[2] = {SURFACE_1_M2, SURFACE_2_M2};
  for (int i = 0; i < 2; i++) {
    const Indicateurs r = indicateurs(b, i, surfaces[i]);
    l.caseNombre(r.litres, 3);
    l.caseNombre(r.litresParM2, 2);
    l.caseNombre(r.rendementPct, 1);
    l.caseNombre(r.kwhSolaireParL, 2);
  }
  l.caseNombre(kwhElectriqueParL(b), 4);
  l.caseNombre(b.minutesSoleil > 0 ? b.soleilWh / 1000 : (double)ABSENT, 2);
  l.caseNombre(b.minutesElec > 0 ? b.electriciteWh : (double)ABSENT, 1);
  l.caseNombre(b.minutesVentilateur / 60, 1);
  l.caseNombre(valeur(b.tds), 0);
  l.caseNombre(valeur(b.tNuit), 1);
  l.caseNombre(valeur(b.hrNuit), 1);
  l.caseNombre(valeur(b.eauAirNuit), 1);
  for (float x : {b.airMax, b.absorbeurMax, b.litMax, b.boitierMax}) l.caseNombre(x, 1);
  return l;
}

/** Ajoute une ligne. Si la carte a été retirée, on réessaie de la démarrer à la ligne suivante. */
bool ajouterLigne(const char* chemin, const char* entete, const char* texte) {
  if (!carteOk) carteOk = SD.begin(BROCHE_CS_SD);
  if (!carteOk) return false;
  File f = SD.open(chemin, FILE_APPEND);
  bool ok = (bool)f;
  if (ok && f.size() == 0) ok = f.println(entete) > 0;
  if (ok) ok = f.println(texte) > 0;
  if (f) f.close();
  if (!ok) {
    SD.end();
    carteOk = false;
  }
  return ok;
}
