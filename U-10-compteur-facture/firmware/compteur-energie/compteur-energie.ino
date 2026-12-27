/*
  LE COMPTEUR QUI PRÉDIT LA FACTURE (projet U-10) · ESP32 + pince SCT-013

  Chaque seconde :
    1. mesurer le courant (et la tension, avec l'adaptateur 9 V alternatif) pendant 200 ms, 10 périodes du secteur ;
    2. ajouter l'énergie consommée ; reconnaître les appareils qui s'allument ou s'éteignent ;
    3. prévoir la facture à la date du prochain relevé, et vérifier les alertes.
  Les kWh sont gardés en mémoire (toutes les 10 min et chaque jour) : une coupure de courant ne les efface pas.

  Fichiers :
    mesure.h, signatures.h, facture.h   les calculs, testés sans carte (tests/)
    horloge.h                           la date (DS3231)
    page.h, securite.h                  page web, mots de passe
  Avant de téléverser : copie config.exemple.h en config.h et remplis-le (voir README).

  ⚠️ La pince est posée PAR UN ÉLECTRICIEN, tableau coupé. Les étudiants n'ouvrent jamais un tableau.
*/
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <esp_sntp.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "securite.h"
#include "mesure.h"
#include "signatures.h"
#include "facture.h"
#include "horloge.h"
#include "page.h"

// 200 ms : 1000 couples (courant, tension), une lecture toutes les 100 µs = 10 périodes entières.
const int NB_COUPLES = 1000;
const unsigned long PAS_US = 100;
float voieU[NB_COUPLES], voieI[NB_COUPLES];

/** Tout ce qui survit à une coupure de courant. Changer VERSION si la structure change. */
const uint32_t VERSION = 1;
struct Memoire {
  uint32_t version = VERSION;
  Compteurs compteurs;
  Appareils appareils;
  Grille grille;
  int jourReleve = 1;                                      // jour du mois où l'agent d'EdD relève le compteur
  float puissanceMax = 0;                                  // W, alerte ; 0 = pas d'alerte
  uint32_t demarrages = 0;
};
Memoire m;
Preferences flash;
WebServer serveur(80);

Secteur secteur;
Detecteur detecteur;
Apprentissage lecon;
Surveillance surveillance;
Prevision prevision;
uint8_t alertes = 0;
int64_t heure = 0;                                         // 0 = inconnue
int64_t heureSimulee = joursDepuis1970(2026, 7, 12) * 86400LL + 5 * 3600;
bool cadenceOk = true, fichiersOk = false;
volatile bool internetRecu = false;                        // une vraie heure est arrivée d'internet

// ================== MÉMOIRE ==================
void sauvegarder() {
  if (MODE_SIMULATION) return;                             // ne jamais mélanger une simulation et de vrais kWh
  if (flash.putBytes("etat", &m, sizeof(m)) != sizeof(m)) Serial.println("!!! Sauvegarde impossible.");
}
void relire() {
  if (MODE_SIMULATION) {
    ajouterAppareil(m.appareils, "Clim", CLIM_W, 700);
    ajouterAppareil(m.appareils, "Chauffe-eau", CHAUFFE_EAU_W, 0);
    ajouterAppareil(m.appareils, "Réfrigérateur", FRIGO_W, 90);
    m.appareils.liste[1].dureeMaxMin = 60;                 // pour voir une alerte
    return;
  }
  flash.begin("compteur");
  Memoire lue;
  if (flash.getBytesLength("etat") == sizeof(lue) && flash.getBytes("etat", &lue, sizeof(lue)) == sizeof(lue) && lue.version == VERSION) m = lue;
  for (Appareil& a : m.appareils.liste) {                  // après une coupure, on ne sait pas ce qui est allumé
    a.allume = false;
    a.watts = 0;
    a.allumeS = 0;
  }
  m.demarrages++;
  sauvegarder();
}

// ================== FICHIERS CSV (Excel en français : « ; » et virgule) ==================
String nombreCsv(double v, int decimales) {
  String s(v, decimales);
  s.replace('.', ',');
  return s;
}
void ajouterLigne(const char* fichier, const char* entete, const String& ligne) {
  if (MODE_SIMULATION || !fichiersOk) return;
  File f = LittleFS.open(fichier, "a", true);
  if (!f) return;
  if (f.size() == 0) f.printf("\xEF\xBB\xBF%s\n", entete);
  f.println(ligne);
  f.close();
}
void noterEvenement(const char* nom, const Saut& s) {
  Serial.printf("%s %s : %s (%+.0f W, %+.0f var)\n", heure ? texteHeure(heure).c_str() : "--:--", nom, s.dp > 0 ? "allumé" : "éteint", s.dp, s.dq);
  if (!heure) return;
  if (!MODE_SIMULATION && fichiersOk) {                    // deux fichiers de 300 ko au plus
    File f = LittleFS.open("/evenements.csv");
    const size_t taille = f ? f.size() : 0;
    f.close();
    if (taille > 300000) {
      LittleFS.remove("/evenements_avant.csv");
      LittleFS.rename("/evenements.csv", "/evenements_avant.csv");
    }
  }
  ajouterLigne("/evenements.csv", "date;heure;appareil;action;delta_W;delta_var",
               texteDate(jourDe(heure)) + ";" + texteHeure(heure) + ";" + nom + ";" + (s.dp > 0 ? "allumé" : "éteint") + ";" + nombreCsv(s.dp, 0) + ";" + nombreCsv(s.dq, 0));
}
void noterFin(const Fin& f, const Appareils& avant) {
  if (f.jour) {
    String detail;
    for (const Appareil& a : avant.liste) if (existe(a)) detail += String(detail.length() ? " | " : "") + a.nom + " " + nombreCsv(a.kwhJour, 2);
    ajouterLigne("/jours.csv", "date;kWh;heures_mesurees;kWh_par_appareil", texteDate(f.date) + ";" + nombreCsv(f.kwhJour, 2) + ";" + nombreCsv(f.mesureS / 3600.0, 1) + ";" + detail);
  }
  if (f.cycle) {
    String l = texteDate(f.cycleDebut) + ";" + texteDate(f.cycleFin) + ";" + nombreCsv(f.kwhCycle, 1) + ";" + nombreCsv(montant(f.kwhCycle, m.grille), 0);
    for (float p : f.prevu) l += ";" + (p > 0 ? nombreCsv(p, 0) : String());
    ajouterLigne("/cycles.csv", "debut;fin;kWh;facture_calculee_FDJ;prevu_jour_10;prevu_jour_20;prevu_jour_25", l);
    Serial.println("Cycle terminé : " + l);
  }
}

// ================== MESURE ==================
void mesurerReel() {
  const unsigned long debut = micros();
  unsigned long prochain = debut;
  for (int k = 0; k < NB_COUPLES; k++) {
    while ((long)(micros() - prochain) < 0) {}             // attendre l'instant exact
    voieI[k] = analogReadMilliVolts(BROCHE_PINCE) / 1000.0f;
    prochain += PAS_US;
    while ((long)(micros() - prochain) < 0) {}
    voieU[k] = AVEC_TENSION ? analogReadMilliVolts(BROCHE_TENSION) / 1000.0f : 0;
    prochain += PAS_US;
  }
  cadenceOk = micros() - debut < 205000;                   // sinon les 200 ms ne font plus 10 périodes entières

  const double i = courantEfficace(valeurEfficace(voieI, NB_COUPLES), AMPERE_PAR_VOLT, CALIBRATION, SEUIL_BRUIT_A);
  const double u = AVEC_TENSION ? valeurEfficace(voieU, NB_COUPLES) * VOLT_PAR_VOLT : 0;
  if (u > 100) {
    const double p = i > 0 ? puissanceActive(voieU, voieI, NB_COUPLES, 0.5 + RETARD_US / (2.0 * PAS_US)) * VOLT_PAR_VOLT * AMPERE_PAR_VOLT * CALIBRATION : 0;
    secteur = completer(u, i, p, true);
  } else {                                                 // pas d'adaptateur, ou adaptateur débranché
    secteur = completer(TENSION_SECTEUR, i, TENSION_SECTEUR * i * FACTEUR_SUPPOSE, false);
  }
}

/** Tout ce qui suit une mesure. */
void traiter(float dureeS) {
  const Appareils avant = m.appareils;
  const Fin f = suivreDate(m.compteurs, heure, m.jourReleve);
  if (f.jour || f.cycle) {
    noterFin(f, avant);
    nouveauJour(m.appareils, f.cycle);
    sauvegarder();
  }
  ajouterEnergie(m.compteurs, energieKWh(secteur.active, dureeS), dureeS);

  const bool avecQ = secteur.tensionMesuree;
  Saut s;
  if (suivre(detecteur, secteur.active, avecQ ? secteur.reactive : 0, SEUIL_SAUT_W, s)) {
    int second = -1;
    const int n = attribuer(m.appareils, s, avecQ, &second);
    if (second >= 0) {                                     // deux appareils ensemble : une ligne pour chacun
      for (int i : {n, second}) {
        const Appareil& a = m.appareils.liste[i];
        noterEvenement(a.nom, {a.allume ? a.dp : -a.dp, a.allume ? a.dq : -a.dq});
      }
    } else {
      noterEvenement(n >= 0 ? m.appareils.liste[n].nom : "inconnu", s);
    }
    // Les appareils déjà connus ne gênent pas la leçon.
    if ((n < 0 || memeNom(m.appareils.liste[n].nom, lecon.nom)) && apprendre(lecon, s)) {
      const bool ok = ajouterAppareil(m.appareils, lecon.nom, lecon.dp, lecon.dq);
      Serial.printf("%s : %s (%.0f W)\n", ok ? "Appareil appris" : "Plus de place", lecon.nom, lecon.dp);
      lecon = Apprentissage{};
      sauvegarder();
    }
  }
  compterAppareils(m.appareils, secteur.active, dureeS);
  prevision = prevoirFacture(m.compteurs, heure, m.jourReleve, m.grille);
  noterPrevision(m.compteurs, heure, prevision);

  const uint8_t avantAlertes = alertes;
  alertes = verifierAlertes(surveillance, m.compteurs, m.appareils, secteur.active, m.puissanceMax, heure != 0, dureeS);
  if (alertes & ~avantAlertes) Serial.printf("!!! Nouvelle alerte (code %d) : voir la page.\n", alertes & ~avantAlertes);
}

// ================== PAGE WEB ==================
/** Un nombre pour JSON : « nan » n'existe pas en JSON. */
String json(double v, int decimales) { return isfinite(v) ? String(v, decimales) : String("null"); }

void envoyerMesures() {
  String j = "{\"courant\":" + json(secteur.courant, 2) + ",\"puissance\":" + json(secteur.active, 0) + ",\"tension\":" + json(secteur.tension, 0);
  j += ",\"facteur\":" + json(secteur.facteur, 2) + ",\"mesuree\":" + (secteur.tensionMesuree ? "true" : "false") + ",\"inverse\":" + (secteur.pinceInversee ? "true" : "false");
  j += String(",\"cadence\":") + (cadenceOk ? "true" : "false") + ",\"simulation\":" + (MODE_SIMULATION ? "true" : "false") + "}";
  serveur.send(200, "application/json", j);
}
void envoyerEtat() {
  const Compteurs& c = m.compteurs;
  String j;
  j.reserve(2200);
  j = "{\"date\":\"" + (heure ? texteDate(jourDe(heure)) + " " + texteHeure(heure).substring(0, 5) : String()) + "\",\"alertes\":" + alertes;
  j += ",\"jour\":" + json(c.jour, 2) + ",\"moyenne\":" + json(moyenneJours(c), 2) + ",\"cycle\":" + json(c.cycle, 2) + ",\"total\":" + json(c.total, 1);
  j += ",\"coutCycle\":" + json(montant(c.cycle, m.grille), 0) + ",\"demarrages\":" + m.demarrages;
  j += ",\"prevision\":";
  if (prevision.ok) {
    j += "{\"kwh\":" + json(prevision.kwh, 0) + ",\"facture\":" + json(prevision.facture, 0) + ",\"jours\":" + json(prevision.joursRestants, 1);
    j += String(",\"provisoire\":") + (prevision.provisoire ? "true" : "false") + ",\"releve\":\"" + texteDate(finCycle(jourDe(heure), m.jourReleve)) + "\"}";
  } else {
    j += "null";
  }
  j += ",\"appareils\":[";
  bool premier = true;
  for (int i = 0; i < NB_APPAREILS; i++) {
    const Appareil& a = m.appareils.liste[i];
    if (!existe(a)) continue;
    if (!premier) j += ",";
    premier = false;
    j += "{\"n\":" + String(i) + ",\"nom\":\"" + a.nom + "\",\"w\":" + json(a.dp, 0) + ",\"max\":" + a.dureeMaxMin + ",\"allume\":" + (a.allume ? "true" : "false");
    j += ",\"depuis\":" + String(a.allumeS / 60) + ",\"jour\":" + json(a.kwhJour, 2) + ",\"cycle\":" + json(a.kwhCycle, 2) + "}";
  }
  j += "],\"lecon\":" + (lecon.nom[0] ? "{\"nom\":\"" + String(lecon.nom) + "\",\"n\":" + lecon.n + "}" : String("null"));
  j += ",\"reglages\":{\"releve\":" + String(m.jourReleve) + ",\"max\":" + json(m.puissanceMax, 0) + ",\"abonnement\":" + json(m.grille.abonnement, 0) + ",\"taxe\":" + json(m.grille.taxePourcent, 1);
  j += ",\"prix\":[";
  for (int i = 0; i < NB_TRANCHES; i++) j += String(i ? "," : "") + json(m.grille.prix[i], 2);
  j += "],\"jusqua\":[";
  for (int i = 0; i < NB_TRANCHES; i++) j += String(i ? "," : "") + json(m.grille.jusqua[i], 0);
  j += "]}}";
  serveur.send(200, "application/json", j);
}
void repondre(bool ok, const char* erreur) { serveur.send(ok ? 200 : 400, "text/plain; charset=utf-8", ok ? "ok" : erreur); }

void commandeReglages() {
  Grille g;
  for (int i = 0; i < NB_TRANCHES; i++) {
    g.prix[i] = serveur.arg("p" + String(i)).toFloat();
    g.jusqua[i] = serveur.arg("l" + String(i)).toFloat();
  }
  g.abonnement = serveur.arg("abonnement").toFloat();
  g.taxePourcent = serveur.arg("taxe").toFloat();
  const int releve = serveur.arg("releve").toInt();
  const float maxi = serveur.arg("max").toFloat();
  if (!grilleValide(g)) return repondre(false, "Tarif refusé : chaque tranche doit avoir un prix, les limites doivent augmenter, et la dernière tranche rester sans limite.");
  if (releve < 1 || releve > 28 || !(maxi >= 0 && maxi < 100000)) return repondre(false, "Jour de relevé (1 à 28) ou puissance maximale impossible.");
  m.grille = g;
  m.puissanceMax = maxi;
  if (releve != m.jourReleve) {
    m.jourReleve = releve;
    m.compteurs.dateCycle = 0;                             // nouveau calendrier, sans effacer les kWh
    for (float& p : m.compteurs.prevu) p = 0;
  }
  if (serveur.arg("cycle").length()) {                     // kWh déjà consommés depuis le dernier relevé
    const float kwh = serveur.arg("cycle").toFloat();
    if (kwh >= 0 && kwh < 100000) m.compteurs.cycle = kwh;
  }
  sauvegarder();
  repondre(true, "");
}
void commandeApprendre() {
  lecon = Apprentissage{};
  nettoyerNom(serveur.arg("nom").c_str(), lecon.nom);
  lecon.resteS = 900;
  repondre(lecon.nom[0] || serveur.arg("nom").isEmpty(), "Nom impossible.");   // nom vide = annuler
}
void commandeAppareil() {
  const int n = serveur.arg("n").toInt();
  if (serveur.arg("n").isEmpty() || n < 0 || n >= NB_APPAREILS || !existe(m.appareils.liste[n])) return repondre(false, "Appareil inconnu.");
  if (serveur.hasArg("oublier")) m.appareils.liste[n] = Appareil{};
  else m.appareils.liste[n].dureeMaxMin = constrain(serveur.arg("max").toInt(), 0, 1440);
  sauvegarder();
  repondre(true, "");
}
void commandeHeure() {
  const int64_t t = atoll(serveur.arg("t").c_str());
  const bool ok = !MODE_SIMULATION && t > HEURE_PLAUSIBLE && t < HEURE_PLAUSIBLE + 70LL * 365 * 86400;
  if (ok) reglerHeure(t);
  repondre(ok, MODE_SIMULATION ? "En simulation, l'heure est inventée." : "Heure impossible.");
}
void envoyerFichier() {
  const String n = serveur.arg("n");
  const char* chemin = n == "jours" ? "/jours.csv" : n == "cycles" ? "/cycles.csv" : n == "evenements" ? "/evenements.csv" : nullptr;
  if (!chemin || MODE_SIMULATION || !fichiersOk || !LittleFS.exists(chemin)) {
    serveur.send(404, "text/plain; charset=utf-8", MODE_SIMULATION ? "En simulation, rien n'est enregistré." : "Pas encore de données.");
    return;
  }
  File f = LittleFS.open(chemin);
  serveur.sendHeader("Content-Disposition", "attachment; filename=" + n + ".csv");
  serveur.streamFile(f, "text/csv; charset=utf-8");
  f.close();
}

void connecterWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOM, WIFI_MOT_DE_PASSE);
  Serial.print("Connexion au Wi-Fi");
  const unsigned long debut = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - debut < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connecté. Ouvre sur ton téléphone : http://");
    Serial.println(WiFi.localIP());
    if (!MODE_SIMULATION) {                                // l'heure par internet, s'il y en a
      sntp_set_time_sync_notification_cb([](timeval*) { internetRecu = true; });
      configTime(0, 0, "pool.ntp.org");
    }
  } else {
    // Pas de Wi-Fi : le compteur crée son propre réseau.
    WiFi.mode(WIFI_AP);
    WiFi.softAP(RESEAU_BOITIER_NOM, RESEAU_BOITIER_MOT_DE_PASSE);
    Serial.print("Wi-Fi introuvable. Connecte-toi au réseau « " RESEAU_BOITIER_NOM " », puis ouvre http://");
    Serial.println(WiFi.softAPIP());
  }
  // Sur ordinateur (et iPhone), l'adresse http://compteur.local fonctionne aussi.
  if (MDNS.begin("compteur")) MDNS.addService("http", "tcp", 80);
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_BUZZER, OUTPUT);
  digitalWrite(BROCHE_BUZZER, LOW);
  Serial.begin(115200);
  delay(500);
  Serial.println(MODE_SIMULATION ? "Compteur d'énergie (SIMULATION : 1 minute par seconde, rien n'est enregistré)" : "Compteur d'énergie");
  relire();
  if (!MODE_SIMULATION) {
    fichiersOk = LittleFS.begin(true);
    if (!fichiersOk) Serial.println("!!! Fichiers indisponibles : pas d'historique.");
    Wire.begin(21, 22);
    Wire.setTimeOut(50);
    if (!lireModule()) Serial.println("Horloge DS3231 absente ou pas réglée : page web, Réglages.");
  }

  connecterWifi();
  const char* enTetes[] = {EN_TETE_COMMANDE};
  serveur.collectHeaders(enTetes, 1);
  serveur.on("/", []() { if (autorise(serveur)) serveur.send_P(200, "text/html; charset=utf-8", PAGE_TABLEAU); });
  serveur.on("/mesures", HTTP_GET, []() { if (autorise(serveur)) envoyerMesures(); });
  serveur.on("/etat", HTTP_GET, []() { if (autorise(serveur)) envoyerEtat(); });
  serveur.on("/fichier", HTTP_GET, []() { if (autorise(serveur)) envoyerFichier(); });
  serveur.on("/reglages", HTTP_POST, []() { if (commandeAutorisee(serveur)) commandeReglages(); });
  serveur.on("/apprendre", HTTP_POST, []() { if (commandeAutorisee(serveur)) commandeApprendre(); });
  serveur.on("/appareil", HTTP_POST, []() { if (commandeAutorisee(serveur)) commandeAppareil(); });
  serveur.on("/heure", HTTP_POST, []() { if (commandeAutorisee(serveur)) commandeHeure(); });
  serveur.begin();

  // Chien de garde : bloqué 20 s, l'ESP32 redémarre (les kWh des 10 dernières minutes au plus sont perdus).
  const esp_task_wdt_config_t garde = {.timeout_ms = 20000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static unsigned long derniere = millis(), sauvegarde = millis();
  static uint32_t secondes = 0;
  serveur.handleClient();

  const unsigned long ms = millis();
  if (ms - derniere >= 1000) {
    const float dureeS = (ms - derniere) / 1000.0f;
    derniere = ms;
    secondes++;
    if (lecon.nom[0] && --lecon.resteS <= 0) lecon = Apprentissage{};   // leçon oubliée : 15 min au plus

    if (MODE_SIMULATION) {
      for (int k = 0; k < 60; k++) {
        const Maison x = simulerMaison(heure = ++heureSimulee);
        const double s = sqrt(x.p * x.p + x.q * x.q);
        secteur = completer(TENSION_SECTEUR, s / TENSION_SECTEUR, x.p, true);
        traiter(1);
      }
    } else {
      mesurerReel();
      heure = lireHeure();
      traiter(dureeS);
      if (secondes % 10 == 0) Serial.printf("%.0f V  %.2f A  %.0f W  FP %.2f  %.3f kWh%s\n", secteur.tension, secteur.courant, secteur.active, secteur.facteur, m.compteurs.total, cadenceOk ? "" : "  !!! lecture trop lente");
    }
    const bool grave = alertes & ~HORLOGE;
    digitalWrite(BROCHE_LED, grave || secondes % 2);       // fixe = alerte
    digitalWrite(BROCHE_BUZZER, !MODE_SIMULATION && (alertes & (PUISSANCE | APPAREIL_LONG)) && secondes % 60 < 2);   // 2 s par minute
  }
  if (ms - sauvegarde >= 600000UL) {
    sauvegarde = ms;
    sauvegarder();
  }
  if (internetRecu) {                                      // environ chaque heure : corriger le module
    internetRecu = false;
    const int64_t internet = (int64_t)time(nullptr) + FUSEAU_S;
    if (internet > HEURE_PLAUSIBLE && llabs(internet - lireModule()) > 5) reglerHeure(internet);
  }
}
