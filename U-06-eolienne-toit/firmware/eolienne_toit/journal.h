/*
  LA CARTE SD
    /AAAA-MM-JJ.csv    une ligne par minute
    /evenements.csv    chaque changement d'état du frein (essai E12), chaque démarrage
    /bilans.csv        une ligne par journée, d'un lever de soleil au suivant (essai E11)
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
  "date;heure;vent;ecart_type;rafale;direction;vent_10min;turbulence;secondes;nuit;rotor_tr_min;lambda;eolien_W;eolien_V;solaire_W;"
  "batterie_A;batterie_V;soc;T_batterie;T_boitier;etat;prioritaire;secondaire";
const char* const ENTETE_EVENEMENTS = "date;heure;etat;cause;vent_10min;rafale;rotor_tr_min;eolien_V;batterie_V";
const char* const ENTETE_BILANS =
  "jour;heures_mesurees;eolien_jour_Wh;eolien_nuit_Wh;solaire_Wh;batterie_net_Wh;vent_jour;vent_nuit;heures_nuit;rafale_max;"
  "rotor_max_tr_min;marche_h;freinages;soc_min;T_boitier_max;T_batterie_max";

String ligneBilan(const Bilan& b) {
  String l = texteDate(b.jour * 86400LL + 43200);
  l += caseCsv((b.secondesJour + b.secondesNuit) / 3600.0, 1);
  const bool elec = !STATION_SEULE;
  for (double x : {b.eolienJourWh, b.eolienNuitWh, b.solaireWh, b.batterieWh}) l += caseCsv(elec ? x : (double)ABSENT, 1);
  l += caseCsv(b.secondesJour ? b.ventJour / b.secondesJour : (double)ABSENT, 2);
  l += caseCsv(b.secondesNuit ? b.ventNuit / b.secondesNuit : (double)ABSENT, 2);
  l += caseCsv(b.secondesNuit / 3600.0, 1) + caseCsv(b.rafaleMax, 1) + caseCsv(elec ? b.toursMax : ABSENT, 0);
  l += caseCsv(elec ? b.marcheS / 3600.0 : (double)ABSENT, 1) + caseCsv(b.freinages, 0) + caseCsv(elec ? b.socMin : ABSENT, 0);
  l += caseCsv(b.boitierMax, 1) + caseCsv(b.batterieMaxC, 1);
  return l;
}
