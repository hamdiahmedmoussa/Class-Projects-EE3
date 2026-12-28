/*
  LE BANC SOLAIRE COMPLET · ESP32 + 4 panneaux + cellule de référence + brosse + carte SD

  Chaque seconde  : tension, courant, puissance des 4 panneaux ; soleil ; batterie.
  Chaque minute   : courant de court-circuit (Isc) de chaque panneau, 200 ms l'un après l'autre ; une ligne sur la carte SD.
  À 14 h          : bilan du jour (poussière, chaleur, technologies) dans jours.csv.
  Si besoin       : passage de la brosse, avec mesure de son gain (3 mesures avant, 3 après).

  La brosse est surveillée par sa PROPRE tâche, 100 fois par seconde : une page web lente ne retarde jamais l'arrêt du moteur.

  Bibliothèques : « OneWire » et « DallasTemperature ». Mémoire : Partition Scheme → Minimal SPIFFS (1.9MB APP).
  Avant de téléverser : copier config.exemple.h en config.h et le remplir (README, section 10).
*/
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Preferences.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <esp_sntp.h>
#include <esp_task_wdt.h>
#include <sys/time.h>
#include <atomic>
#include "config.h"
#include "securite.h"
#include "analyse.h"
#include "decision.h"
#include "brosse.h"
#include "capteurs.h"
#include "simulation.h"
#include "page.h"

const double K_ISC[NB_VOIES] = FACTEURS_ISC, K_P[NB_VOIES] = FACTEURS_PUISSANCE, NOMINALES[NB_VOIES] = PUISSANCES_NOMINALES;
const uint8_t MOSFET[NB_VOIES] = BROCHES_ISC;
const DeviceAddress ADRESSES[NB_VOIES] = SONDES;
const bool AUTOMATIQUE = NETTOYAGE_AUTOMATIQUE || MODE_SIMULATION;
const uint32_t DUREE_ISC = 200, ATTENTE_DEMARRAGE = 10000;

WebServer serveur(80);
Preferences memoire;
TwoWire bus2(1);
Ina219 inaVoie[NB_VOIES] = {{Wire, 0x40}, {Wire, 0x41}, {Wire, 0x44}, {Wire, 0x45}};
Ina219 inaRef(bus2, 0x40), inaBat(bus2, 0x41);
Bme280 air;
OneWire fil(BROCHE_SONDES);
DallasTemperature sondes(&fil);

BancSimule simule;
Midi midi;
Suivi suivi;
Batterie batterie;
GainNettoyage gain;
BilanJour dernierBilan;

// --- Mesures du moment ---
Mesure voie[NB_VOIES];
double iRef = NAN, soleil = NAN, tAir = NAN, humidite = NAN, uBat = NAN, iBat = NAN;
double energie[NB_VOIES] = {0, 0, 0, 0};      // Wh depuis minuit
double dernierGain = NAN;
bool carteOk = false;
String alarme;                                // dernière alarme, affichée sur la page

struct Moyenne {
  double s = 0;
  int n = 0;
  void ajouter(double v) { if (!isnan(v)) { s += v; n++; } }
  double finir() { const double m = n ? s / n : NAN; s = 0; n = 0; return m; }
};
Moyenne mU[NB_VOIES], mI[NB_VOIES], mP[NB_VOIES], mBat;

// --- Courbe des 24 dernières heures : un point toutes les 5 minutes ---
const int NB_POINTS = 288;
float courbe[NB_POINTS][NB_VOIES];
uint32_t heurePoint[NB_POINTS];
int nbPoints = 0, prochain = 0;
Moyenne mCourbe[NB_VOIES];

// ================================================================== Heure
time_t heureSimulee = 1798761600;             // 1er janvier 2027, 3 h du matin à Djibouti
std::atomic<bool> heureInternet{false};
time_t maintenant() { return MODE_SIMULATION ? heureSimulee : time(nullptr); }
bool heureConnue() { return MODE_SIMULATION || time(nullptr) > 1767225600; }
long jourDe(time_t t) { return (t + 3 * 3600) / 86400; }                   // Djibouti : UTC+3, sans heure d'été
int minuteDe(time_t t) { return (t + 3 * 3600) % 86400 / 60; }
String dateHeure(time_t t, const char* format) {
  struct tm h;
  char s[24];
  localtime_r(&t, &h);
  strftime(s, sizeof(s), format, &h);
  return s;
}

// ================================================================== Brosse : une tâche à part
Brosse brosse;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
enum Ordre : uint8_t { RIEN, LANCER, RANGER, ARRETER };
std::atomic<uint8_t> ordre{RIEN};
double chariot = 0;                           // position simulée, de 0 à 1

bool butee(int broche) {
  if (MODE_SIMULATION) return broche == BROCHE_BUTEE_GAUCHE ? chariot <= 0.01 : chariot >= 0.99;
  return digitalRead(broche) == HIGH;         // contact normalement fermé : ouvert (HIGH) = appuyé ou fil coupé
}
void moteur(int sens) {
  if (MODE_SIMULATION) { chariot = fmin(1, fmax(0, chariot + sens * 0.01 / 6)); return; }
  digitalWrite(BROCHE_MOTEUR_1, sens > 0);
  digitalWrite(BROCHE_MOTEUR_2, sens < 0);
}
Brosse copieBrosse() {
  portENTER_CRITICAL(&verrou);
  const Brosse b = brosse;
  portEXIT_CRITICAL(&verrou);
  return b;
}
void tacheBrosse(void*) {
  esp_task_wdt_add(nullptr);
  int stableG = 0, stableD = 0;
  bool g = butee(BROCHE_BUTEE_GAUCHE), d = butee(BROCHE_BUTEE_DROITE);
  for (;;) {
    esp_task_wdt_reset();
    // Trois lectures identiques de suite (30 ms) : un parasite du moteur ne compte pas.
    const bool lg = butee(BROCHE_BUTEE_GAUCHE), ld = butee(BROCHE_BUTEE_DROITE);
    stableG = lg == g ? 0 : stableG + 1;
    stableD = ld == d ? 0 : stableD + 1;
    if (stableG >= 3) { g = lg; stableG = 0; }
    if (stableD >= 3) { d = ld; stableD = 0; }
    const uint8_t o = ordre.exchange(RIEN);
    const uint32_t ms = millis();
    portENTER_CRITICAL(&verrou);
    if (o == LANCER) brosse.lancer(g, d, ms);
    if (o == RANGER) brosse.ranger(g, d, ms);
    if (o == ARRETER) brosse.arreter();
    brosse.avancer(g, d, ms);
    const int sens = brosse.moteur();
    portEXIT_CRITICAL(&verrou);
    moteur(sens);
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

// ================================================================== Carte SD
String nomDuJour(time_t t) { return "/" + dateHeure(t, "%Y-%m-%d") + ".csv"; }

/** Ajoute une ligne. Le fichier est refermé à chaque fois : une coupure de courant ne perd qu'une ligne au plus. */
bool ajouterLigne(const String& nom, const char* entete, const String& ligne) {
  if (!carteOk) return false;
  const bool nouveau = !SD.exists(nom);
  File f = SD.open(nom, FILE_APPEND);
  bool ok = (bool)f;
  if (ok && nouveau) ok = f.println(entete) > 0;
  if (ok) ok = f.println(ligne) > 0;
  if (f) f.close();
  if (!ok) { carteOk = false; SD.end(); }
  return ok;
}
void signaler(const String& texte) {
  alarme = (heureConnue() ? dateHeure(maintenant(), "%d/%m %H:%M") + " : " : String()) + texte;
  Serial.println("ALARME " + alarme);
  if (heureConnue()) ajouterLigne("/alarmes.csv", "date_heure;message", dateHeure(maintenant(), "%Y-%m-%d %H:%M:%S") + ";" + texte);
}
String champ(double v, int d) { return isnan(v) ? String() : String(v, d); }   // inconnu = case vide, jamais un faux zéro

void ecrireMinute(time_t t, const char* etatBrosse) {
  static const char* ENTETE = "date_heure;U1;I1;P1;Isc1;T1;U2;I2;P2;Isc2;T2;U3;I3;P3;Isc3;T3;U4;I4;P4;Isc4;T4;Iref;G;Tair;HR;Ubat;brosse";
  if (!heureConnue()) return;
  String l = dateHeure(t, "%Y-%m-%d %H:%M:%S");
  l.reserve(220);
  for (const Mesure& m : voie) l += ";" + champ(m.u, 2) + ";" + champ(m.i, 3) + ";" + champ(m.p, 2) + ";" + champ(m.isc, 4) + ";" + champ(m.t, 1);
  l += ";" + champ(iRef, 4) + ";" + champ(soleil, 0) + ";" + champ(tAir, 1) + ";" + champ(humidite, 0) + ";" + champ(uBat, 2) + ";" + etatBrosse;
  ajouterLigne(nomDuJour(t), ENTETE, l);
}

// ================================================================== Mémoire permanente
void sauver() {
  memoire.putBytes("suivi", &suivi, sizeof(suivi));
  memoire.putDouble("gain", dernierGain);
}
void retrouver() {
  if (MODE_SIMULATION) return;                // la simulation repart toujours de zéro et n'efface pas les vraies données
  if (memoire.getBytesLength("suivi") == sizeof(suivi)) memoire.getBytes("suivi", &suivi, sizeof(suivi));
  dernierGain = memoire.getDouble("gain", NAN);
}

// ================================================================== Mesures
void mesurerSeconde(double dureeS) {
  for (int i = 0; i < NB_VOIES; i++) {
    if (!inaVoie[i].lire(voie[i].u, voie[i].i, SHUNT_OHMS)) { voie[i].p = NAN; continue; }
    voie[i].i = fmax(0, voie[i].i);
    voie[i].p = voie[i].u * voie[i].i;
    energie[i] += voie[i].p * dureeS / 3600;
    mU[i].ajouter(voie[i].u);
    mI[i].ajouter(voie[i].i);
    mP[i].ajouter(voie[i].p);
  }
  double u;
  inaRef.lire(u, iRef, SHUNT_OHMS);
  soleil = isnan(iRef) ? NAN : eclairement(iRef, ISC_REF_STC);
  inaBat.lire(uBat, iBat, SHUNT_OHMS);
  mBat.ajouter(uBat);
}
void lireTemperatures() {
  for (int i = 0; i < NB_VOIES; i++) {
    const float t = ADRESSES[i][0] ? sondes.getTempC(ADRESSES[i]) : DEVICE_DISCONNECTED_C;
    voie[i].t = t == DEVICE_DISCONNECTED_C || t == 85.0f ? NAN : t;            // 85 °C = valeur de mise sous tension
  }
  sondes.requestTemperatures();
  air.lire(tAir, humidite);
}

/** Court-circuits de 200 ms, un panneau après l'autre, sans bloquer le programme. */
class MesureIsc {
 public:
  uint32_t fin = 0;                           // la tension met quelques instants à remonter
  bool enCours() const { return n >= 0; }
  void lancer() { n = 0; fermer(); }
  /** Vrai une seule fois, quand les quatre valeurs sont prêtes. */
  bool avancer() {
    if (n < 0 || millis() - debut < DUREE_ISC) return false;
    double u, i;
    const bool ok = inaVoie[n].lire(u, i, SHUNT_OHMS);
    digitalWrite(MOSFET[n], LOW);
    voie[n].isc = ok ? fmax(0, i) : NAN;
    if (++n < NB_VOIES) { fermer(); return false; }
    n = -1;
    fin = millis();
    return true;
  }

 private:
  int n = -1;
  uint32_t debut = 0;
  void fermer() { digitalWrite(MOSFET[n], HIGH); debut = millis(); }
} court;

// ================================================================== Passage de brosse, avec mesure du gain
enum class Etape : uint8_t { AUCUNE, AVANT, BROSSE, APRES };
Etape etape = Etape::AUCUNE;
int mesuresFaites = 0;
uint32_t prochaineMesure = 0;
bool passageDemande = false;

bool brosseRangee() { return copieBrosse().etat == EtatBrosse::RANGEE; }

void debutPassage() {
  if (etape != Etape::AUCUNE || court.enCours()) return;
  passageDemande = false;
  gain.vider();
  mesuresFaites = 0;
  prochaineMesure = millis();
  etape = Etape::AVANT;
  Serial.println("Nettoyage : mesures avant le passage.");
}
void mesureFaite() {
  if (etape == Etape::AVANT) gain.ajouterAvant(voie[0].isc, voie[1].isc);
  else gain.ajouterApres(voie[0].isc, voie[1].isc);
  mesuresFaites++;
  prochaineMesure = millis() + 1000;
}
void avancerPassage() {
  if (etape == Etape::AUCUNE) return;
  static uint32_t passagesAvant = 0, debutBrosse = 0;
  if (etape == Etape::BROSSE) {
    const Brosse b = copieBrosse();
    if (b.enMouvement() || millis() - debutBrosse < 200) return;                // 200 ms : le temps que l'ordre soit pris
    if (b.passages == passagesAvant) {                                         // alarme : le passage ne compte pas
      signaler(b.panne == PanneBrosse::AUCUNE ? "La brosse n'a pas pu partir." : textePanne(b.panne));
      etape = Etape::AUCUNE;
      return;
    }
    if (MODE_SIMULATION) { simule.brosser(); simule.minute(minuteDe(heureSimulee)); }
    mesuresFaites = 0;
    prochaineMesure = millis() + 2000;
    etape = Etape::APRES;
    return;
  }
  if (mesuresFaites >= GainNettoyage::N) {
    if (etape == Etape::AVANT) {
      passagesAvant = copieBrosse().passages;
      debutBrosse = millis();
      ordre = LANCER;
      etape = Etape::BROSSE;
      return;
    }
    dernierGain = gain.gainPct();
    if (heureConnue()) {
      const time_t t = maintenant();
      apresNettoyage(suivi, jourDe(t));
      ajouterLigne("/nettoyages.csv", "date_heure;gain_pct", dateHeure(t, "%Y-%m-%d %H:%M:%S") + ";" + champ(dernierGain, 2));
    }
    midi.vider();                                                              // la suite de la journée se mesure panneaux propres
    sauver();
    Serial.println(isnan(dernierGain) ? String("Nettoyage fini, gain non mesuré (lumière changeante ou trop faible).") : "Nettoyage fini, gain " + String(dernierGain, 1) + " %.");
    etape = Etape::AUCUNE;
    return;
  }
  if ((int32_t)(millis() - prochaineMesure) < 0 || court.enCours()) return;
  if (MODE_SIMULATION) {
    for (int i = 0; i < NB_VOIES; i++) voie[i] = simule.voie[i];
    mesureFaite();
  } else court.lancer();
}

// ================================================================== Chaque minute, chaque jour
void bilanDuJour(time_t t) {
  const long jour = jourDe(t);
  if (minuteDe(t) < FIN_MIDI || jour == suivi.jourBilan) return;
  const BilanJour b = midi.bilan();
  midi.vider();
  finDeMidi(suivi, b, jour, SEUIL_NETTOYAGE_PCT);
  sauver();
  if (b.valable()) dernierBilan = b;
  String l = dateHeure(t, "%Y-%m-%d") + ";" + b.minutes + ";" + champ(b.i1, 4);
  for (int i = 1; i < NB_VOIES; i++) l += ";" + champ(b.k[i], 4);
  for (int i = 1; i < NB_VOIES; i++) l += ";" + champ(b.kP[i], 4);
  l += ";" + champ(pertePoussierePct(b, K_ISC[1]), 2) + ";" + champ(suivi.pertePct, 2) + ";" + champ(gainPuissancePct(b, 2, K_P[2]), 2);
  ajouterLigne("/jours.csv", "date;minutes_claires;Isc1_normalise;k2;k3;k4;kP2;kP3;kP4;perte_poussiere_P2_pct;perte_P1_pct;gain_refroidissement_P3_pct", l);
  Serial.println("Bilan : " + l);
}
void minuit(time_t t) {
  static long jourEnCours = -1;
  const long jour = jourDe(t);
  if (jour == jourEnCours) return;
  if (jourEnCours >= 0) {
    String l = dateHeure(t - 86400, "%Y-%m-%d");
    for (int i = 0; i < NB_VOIES; i++) l += ";" + champ(energie[i], 2);
    for (int i = 0; i < NB_VOIES; i++) l += ";" + champ(energie[i] / NOMINALES[i], 3);
    ajouterLigne("/energie.csv", "date;Wh1;Wh2;Wh3;Wh4;Wh_par_Wc1;Wh_par_Wc2;Wh_par_Wc3;Wh_par_Wc4", l);
    for (double& e : energie) e = 0;
    midi.vider();
  }
  jourEnCours = jour;
}
void ajouterPoint(time_t t) {
  static int n = 0;
  for (int i = 0; i < NB_VOIES; i++) mCourbe[i].ajouter(voie[i].p);
  if (++n < 5) return;
  n = 0;
  for (int i = 0; i < NB_VOIES; i++) courbe[prochain][i] = mCourbe[i].finir();
  heurePoint[prochain] = heureConnue() ? (uint32_t)t : 0;
  prochain = (prochain + 1) % NB_POINTS;
  if (nbPoints < NB_POINTS) nbPoints++;
}

/** Appelée quand les quatre Isc de la minute sont mesurés. */
void finDeMinute() {
  const time_t t = maintenant();
  if (!MODE_SIMULATION) {
    for (int i = 0; i < NB_VOIES; i++) { voie[i].u = mU[i].finir(); voie[i].i = mI[i].finir(); voie[i].p = mP[i].finir(); }
    uBat = mBat.finir();                       // le soleil, lui, reste celui de la dernière seconde : au même instant que les Isc
  }
  batterie.minute(uBat);
  if (heureConnue()) {
    minuit(t);
    midi.ajouter(minuteDe(t), soleil, voie);
    bilanDuJour(t);
  }
  ajouterPoint(t);
  static uint32_t passagesVus = 0;
  const Brosse b = copieBrosse();
  ecrireMinute(t, b.etat == EtatBrosse::ALARME ? "alarme" : b.passages != passagesVus ? "passage" : b.etat == EtatBrosse::RANGEE ? "rangee" : "hors_place");
  passagesVus = b.passages;
  if (heureConnue() && decider(suivi, AUTOMATIQUE, jourDe(t), minuteDe(t), soleil, !batterie.economie, brosseRangee()) == Avis::NETTOYER) debutPassage();
}

void surveiller() {                            // toutes les 30 secondes
  if (!carteOk) {
    static bool signale = false;
    carteOk = SD.begin(BROCHE_SD);
    if (!carteOk && !signale) { signaler("Carte SD absente ou illisible : les mesures ne sont pas gardées."); signale = true; }
    if (carteOk) signale = false;
  }
  static bool eteint = false;
  if (batterie.economie && !eteint) { signaler("Batterie faible : Wi-Fi coupé, brosse arrêtée."); WiFi.mode(WIFI_OFF); eteint = true; }
  if (!batterie.economie && eteint) { eteint = false; connecterWifi(); }
  if (!MODE_SIMULATION && heureInternet.exchange(false) && !reglerHorloge(Wire, time(nullptr))) Serial.println("Horloge DS3231 absente.");
}

// ================================================================== Page web
void envoyerEtat() {
  const Brosse b = copieBrosse();
  const time_t t = maintenant();
  static const char* NOMS[] = {"inconnue", "rangee", "aller", "pause", "retour", "alarme"};
  auto nb = [](double v, int d) { return isnan(v) ? String("null") : String(v, d); };
  String j;
  j.reserve(1100);
  j = "{\"heure\":\"" + (heureConnue() ? dateHeure(t, "%d/%m/%Y %H:%M") : String("heure inconnue")) + "\",\"simulation\":" + (MODE_SIMULATION ? "true" : "false") + ",\"voies\":[";
  for (int i = 0; i < NB_VOIES; i++)
    j += String(i ? "," : "") + "{\"u\":" + nb(voie[i].u, 1) + ",\"i\":" + nb(voie[i].i, 2) + ",\"p\":" + nb(voie[i].p, 1) + ",\"isc\":" + nb(voie[i].isc, 3) + ",\"t\":" + nb(voie[i].t, 0) + ",\"wh\":" + nb(energie[i], 1) + "}";
  j += "],\"soleil\":" + nb(soleil, 0) + ",\"air\":" + nb(tAir, 0) + ",\"humidite\":" + nb(humidite, 0) + ",\"batterie\":" + nb(uBat, 1);
  j += ",\"poussiere\":" + nb(pertePoussierePct(dernierBilan, K_ISC[1]), 1) + ",\"froid\":" + nb(gainPuissancePct(dernierBilan, 2, K_P[2]), 1) + ",\"techno\":" + nb(gainPuissancePct(dernierBilan, 3, NOMINALES[3] / NOMINALES[0]), 1);
  j += ",\"perte1\":" + nb(suivi.pertePct, 1) + ",\"seuil\":" + nb(SEUIL_NETTOYAGE_PCT, 1) + ",\"gain\":" + nb(dernierGain, 1);
  j += ",\"depuis\":" + (suivi.jourNettoyage >= 0 && heureConnue() ? String(jourDe(t) - suivi.jourNettoyage) : String("null"));
  j += String(",\"brosse\":\"") + NOMS[(int)b.etat] + "\",\"passage\":" + (etape != Etape::AUCUNE ? "true" : "false") + ",\"panne\":\"" + textePanne(b.panne) + "\"";
  j += String(",\"avis\":\"") + (heureConnue() ? texteAvis(decider(suivi, AUTOMATIQUE, jourDe(t), minuteDe(t), soleil, !batterie.economie, brosseRangee())) : "Heure inconnue : pas de nettoyage automatique.") + "\"";
  j += String(",\"carte\":") + (carteOk ? "true" : "false") + ",\"alarme\":\"" + alarme + "\"}";
  serveur.send(200, "application/json", j);
}
void envoyerCourbe() {
  String j = "[";
  j.reserve(NB_POINTS * 36);
  for (int n = 0; n < nbPoints; n++) {
    const int k = (prochain - nbPoints + n + NB_POINTS) % NB_POINTS;
    j += (n ? ",[" : "[") + String(heurePoint[k]);
    for (float p : courbe[k]) j += isnan(p) ? String(",null") : "," + String(p, 1);
    j += "]";
  }
  serveur.send(200, "application/json", j + "]");
}
bool nomPermis(const String& n) {              // seulement nos propres fichiers : jamais un chemin libre
  if (n == "jours.csv" || n == "energie.csv" || n == "nettoyages.csv" || n == "alarmes.csv") return true;
  if (n.length() != 14 || !n.endsWith(".csv")) return false;
  for (int i = 0; i < 10; i++)
    if (i == 4 || i == 7 ? n[i] != '-' : !isDigit(n[i])) return false;
  return true;
}
void envoyerFichiers() {
  String j = "[";
  if (carteOk) {
    File dossier = SD.open("/");
    while (File f = dossier.openNextFile()) {
      const String nom = f.name();
      if (!f.isDirectory() && nomPermis(nom)) j += String(j.length() > 1 ? "," : "") + "{\"nom\":\"" + nom + "\",\"octets\":" + f.size() + "}";
      f.close();
      esp_task_wdt_reset();
    }
  }
  serveur.send(200, "application/json", j + "]");
}
void envoyerFichier() {
  const String nom = serveur.arg("nom");
  if (!nomPermis(nom) || !carteOk || !SD.exists("/" + nom)) return serveur.send(404, "text/plain; charset=utf-8", "Fichier introuvable.");
  File f = SD.open("/" + nom);
  serveur.sendHeader("Content-Disposition", "attachment; filename=\"" + nom + "\"");
  serveur.setContentLength(f.size());
  serveur.send(200, "text/csv; charset=utf-8", "");
  static uint8_t bloc[1024];
  while (const size_t n = f.read(bloc, sizeof(bloc))) {
    esp_task_wdt_reset();
    if (serveur.client().write(bloc, n) != n) break;       // le téléphone est parti
  }
  f.close();
}

/** Bouton du boîtier et bouton de la page : la même chose. */
void commandeBrosse() {
  const Brosse b = copieBrosse();
  if (b.enMouvement()) ordre = ARRETER;
  else if (b.etat != EtatBrosse::RANGEE) ordre = RANGER;
  else if (!batterie.economie && etape == Etape::AUCUNE) passageDemande = true;
}

void connecterWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOM, WIFI_MOT_DE_PASSE);
  for (int i = 0; i < 30 && WiFi.status() != WL_CONNECTED; i++) { delay(500); esp_task_wdt_reset(); }
  if (WiFi.status() == WL_CONNECTED) Serial.println("Page : http://" + WiFi.localIP().toString());
  else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(RESEAU_BOITIER_NOM, RESEAU_BOITIER_MOT_DE_PASSE);
    Serial.println("Wi-Fi introuvable. Réseau « " RESEAU_BOITIER_NOM " », puis http://" + WiFi.softAPIP().toString());
  }
}

// ================================================================== Démarrage
void setup() {
  // En premier : moteur arrêté, aucun panneau en court-circuit.
  for (int b : {BROCHE_MOTEUR_1, BROCHE_MOTEUR_2, BROCHE_LED}) { pinMode(b, OUTPUT); digitalWrite(b, LOW); }
  for (int b : MOSFET) { pinMode(b, OUTPUT); digitalWrite(b, LOW); }
  pinMode(BROCHE_BUTEE_GAUCHE, INPUT);
  pinMode(BROCHE_BUTEE_DROITE, INPUT);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Banc solaire (SIMULATION : rien n'est branché)" : "Banc solaire");

  const esp_task_wdt_config_t garde = {.timeout_ms = 30000, .idle_core_mask = 0, .trigger_panic = true};
  if (esp_task_wdt_reconfigure(&garde) != ESP_OK) esp_task_wdt_init(&garde);
  esp_task_wdt_add(nullptr);

  setenv("TZ", "<+03>-3", 1);                 // Djibouti
  tzset();
  memoire.begin("banc", false);
  retrouver();
  carteOk = SD.begin(BROCHE_SD);

  if (!MODE_SIMULATION) {
    Wire.begin(21, 22, 100000);
    bus2.begin(32, 33, 100000);
    Wire.setTimeOut(50);
    bus2.setTimeOut(50);
    for (int i = 0; i < NB_VOIES; i++) if (!inaVoie[i].regler()) signaler("INA219 du panneau P" + String(i + 1) + " absent.");
    if (!inaRef.regler()) signaler("INA219 de la cellule de référence absent.");
    if (!inaBat.regler()) signaler("INA219 de la batterie absent.");
    if (!air.commencer(Wire)) Serial.println("BME280 absent (ou BMP280, qui ne mesure pas l'humidité).");
    const time_t t = lireHorloge(Wire);
    if (t) { const timeval tv = {t, 0}; settimeofday(&tv, nullptr); }
    else Serial.println("Horloge DS3231 absente ou pile vide : l'heure viendra d'internet.");
    sondes.begin();
    sondes.setWaitForConversion(false);
    Serial.println("Sondes de température trouvées (à recopier dans config.h) :");
    DeviceAddress a;
    for (int i = 0; sondes.getAddress(a, i); i++) {
      for (int n = 0; n < 8; n++) Serial.printf("%s0x%02X", n ? ", " : "  {", a[n]);
      Serial.println("}");
    }
    sondes.requestTemperatures();
  }
  brosse.demarrage(butee(BROCHE_BUTEE_GAUCHE), butee(BROCHE_BUTEE_DROITE));
  if (brosse.etat != EtatBrosse::RANGEE) signaler("La brosse n'est pas à sa place : vérifier la voie, puis appuyer sur le bouton pour la ranger.");
  xTaskCreatePinnedToCore(tacheBrosse, "brosse", 4096, nullptr, 5, nullptr, 1);

  if (!MODE_SIMULATION) {
    sntp_set_time_sync_notification_cb([](struct timeval*) { heureInternet = true; });
    configTzTime("<+03>-3", "pool.ntp.org");
  }
  connecterWifi();

  static const char* entetes[] = {EN_TETE_COMMANDE};
  serveur.collectHeaders(entetes, 1);
  serveur.on("/", []() { if (autorise(serveur)) serveur.send_P(200, "text/html; charset=utf-8", PAGE_BANC); });
  serveur.on("/etat", []() { if (autorise(serveur)) envoyerEtat(); });
  serveur.on("/courbe", []() { if (autorise(serveur)) envoyerCourbe(); });
  serveur.on("/fichiers", []() { if (autorise(serveur)) envoyerFichiers(); });
  serveur.on("/fichier", []() { if (autorise(serveur)) envoyerFichier(); });
  serveur.on("/brosse", HTTP_POST, []() { if (commandeAutorisee(serveur)) { commandeBrosse(); serveur.send(200, "text/plain", "ok"); } });
  serveur.on("/propre", HTTP_POST, []() {
    if (!commandeAutorisee(serveur)) return;
    if (!heureConnue()) return serveur.send(409, "text/plain; charset=utf-8", "Heure inconnue.");
    apresNettoyage(suivi, jourDe(maintenant()));
    midi.vider();
    sauver();
    serveur.send(200, "text/plain", "ok");
  });
  serveur.on("/vu", HTTP_POST, []() { if (commandeAutorisee(serveur)) { alarme = ""; serveur.send(200, "text/plain", "ok"); } });
  serveur.begin();
}

void lireBouton() {
  static bool avant = false;
  static uint32_t change = 0;
  const bool appuye = digitalRead(BROCHE_BOUTON) == LOW;
  if (appuye == avant || millis() - change < 50) return;
  avant = appuye;
  change = millis();
  if (appuye) commandeBrosse();
}

void loop() {
  esp_task_wdt_reset();
  serveur.handleClient();
  lireBouton();
  const uint32_t ms = millis();
  static uint32_t seconde = 0, deux = 0, minute = 0, trente = 0;

  if (passageDemande) debutPassage();
  avancerPassage();

  if (MODE_SIMULATION) {
    // 50 ms = 1 minute de soleil. Le temps s'arrête pendant un passage de brosse.
    if (etape == Etape::AUCUNE && ms - minute >= 50) {
      minute = ms;
      heureSimulee += 60;
      simule.minute(minuteDe(heureSimulee));
      for (int i = 0; i < NB_VOIES; i++) { voie[i] = simule.voie[i]; energie[i] += voie[i].p / 60; }
      iRef = simule.iRef;
      soleil = eclairement(iRef, BancSimule::ISC_REF);
      tAir = simule.air;
      humidite = simule.humidite;
      uBat = simule.uBat;
      finDeMinute();
    }
  } else {
    if (court.avancer()) {
      if (etape == Etape::AVANT || etape == Etape::APRES) mesureFaite();
      else finDeMinute();
    }
    if (ms - seconde >= 1000 && !court.enCours() && millis() - court.fin >= 60) {          // pendant un court-circuit, la tension n'a pas de sens
      const double duree = (ms - seconde) / 1000.0;
      seconde = ms;
      mesurerSeconde(fmin(duree, 5));
    }
    if (ms - deux >= 2000) { deux = ms; lireTemperatures(); }
    if (ms > ATTENTE_DEMARRAGE && ms - minute >= 60000 && etape == Etape::AUCUNE && !court.enCours()) { minute = ms; court.lancer(); }
  }
  if (ms - trente >= 30000) { trente = ms; surveiller(); }
  digitalWrite(BROCHE_LED, (alarme.length() || !carteOk) && ms / 500 % 2);
}
