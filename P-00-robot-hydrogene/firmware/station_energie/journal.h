/*
  LA CARTE SD
    /AAAA-MM-JJ.csv    une ligne par minute
    /evenements.csv    chaque changement d'état de la production, chaque alarme
    /bilans.csv        une ligne par jour
  Une mesure absente laisse une case VIDE.
*/
#pragma once
#include <SD.h>
#include "materiel.h"

bool carteOk = false;

String caseCsv(double x, int decimales) {
  if (!present(x)) return ";";
  String s = String(x, (unsigned)decimales);
  s.replace('.', SIGNE_DECIMAL);
  return ";" + s;
}

String texteDate(long long t) {
  if (!t) return "";
  const time_t s = t;
  tm x;
  gmtime_r(&s, &x);
  char d[11];
  strftime(d, sizeof(d), "%Y-%m-%d", &x);
  return d;
}
String texteHeure(long long t, bool avecSecondes) {
  if (!t) return "";
  char h[16];
  const int s = t % 86400;
  if (avecSecondes) snprintf(h, sizeof(h), "%02d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
  else snprintf(h, sizeof(h), "%02d:%02d", s / 3600, s / 60 % 60);
  return h;
}

/** Si la carte a été retirée, on réessaie de la démarrer à la ligne suivante. */
bool ajouterLigne(const String& chemin, const char* entete, const String& ligne) {
  if (!carteOk) carteOk = SD.begin(BROCHE_CS_SD);
  if (!carteOk) return false;
  File f = SD.open(chemin, FILE_APPEND);
  bool ok = (bool)f;
  if (ok && f.size() == 0) ok = f.println(entete) > 0;
  if (ok) ok = f.println(ligne) > 0;
  if (f) f.close();
  if (!ok) {
    SD.end();
    carteOk = false;
  }
  return ok;
}

const char* const ENTETE_MINUTES =
  "date;heure;solaire_W;solaire_V;eolien_W;eolien_V;vent_m_s;batterie_A;batterie_V;soc;electrolyseur_W;pression_1_bar;pression_2_bar;"
  "mq8_1_V;mq8_2_V;T_cartouche_A;T_cartouche_B;T_panneau;T_bain;etat;cause;litres_estimes";
const char* const ENTETE_EVENEMENTS = "date;heure;etat;detail;pression_1_bar;pression_2_bar;T_cartouche;litres_estimes";
const char* const ENTETE_BILANS =
  "date;heures_mesurees;solaire_Wh;eolien_Wh;batterie_net_Wh;electrolyseur_Wh;production_h;litres_estimes;vent_moyen;T_panneau_max;"
  "pression_max_bar;T_cartouche_max;soc_min;alarmes";
