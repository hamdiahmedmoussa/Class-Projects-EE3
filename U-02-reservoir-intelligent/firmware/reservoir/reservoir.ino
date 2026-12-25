/*
  LE RÉSERVOIR INTELLIGENT (projet U-02) · ESP32
  Une pompe solaire sans batterie remplit un réservoir en hauteur. Ce programme décide quand
  pomper, compte l'eau et l'énergie, cherche les fuites et affiche tout sur le téléphone.

  Fichiers :
    pompe.h, fuite.h, niveau.h, simulation.h   la logique, testée sans carte (tests/)
    materiel.h                                 les capteurs
    journal.h, page.h, securite.h              fichiers CSV, page web, mots de passe
  Avant de téléverser : copie config.exemple.h en config.h et change les mots de passe.

  ⚠️ Les deux flotteurs coupent le relais par le CÂBLAGE. Ce programme ne les remplace pas.

  Moniteur série (115200 bauds) : i = mesures brutes, a = acquitter, x = arrêt / reprise de la pompe.
  En simulation : f = fuite 5 L/h, r = rupture, v = cuve basse vide, b = vanne bouchée, n = nuages,
                  o = robinet ouvert, + = vitesse 1× / 60×.
*/
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <esp_sntp.h>
#include <esp_task_wdt.h>
#include <sys/time.h>
#include "config.h"
#include "securite.h"
#include "materiel.h"
#include "pompe.h"
#include "fuite.h"
#include "simulation.h"
#include "journal.h"
#include "page.h"

const ReglagesPompe REGLAGES = {TENSION_DEMARRAGE_V, PUISSANCE_MIN_W, DEBIT_MIN_LMIN, NIVEAU_ARRET_PCT, NIVEAU_REPRISE_PCT, 15, 10, 600, 3};
const ReglagesFuite REGLAGES_FUITE = {SEUIL_FUITE_L, SEUIL_RUPTURE_L, 0.05f};
const PointEtalonnage TABLE[] = TABLE_ETALONNAGE;
const int NB_POINTS = sizeof(TABLE) / sizeof(TABLE[0]);

WebServer serveur(80);
Preferences memoire;
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
bool ecranPresent = false;

Pompe pompe;
EntreesPompe entrees = {};
SurveillanceFuite fuites;
BilanJour jour;
Simulation simu;
uint32_t simuS = 5 * 3600;            // l'heure simulée commence à 5 h du matin
int acceleration = 60;

float litres = 0, debitDistribue = 0, batterieV = 0;
double pompeL = 0, distribueL = 0;    // depuis le démarrage de l'ESP32
uint32_t secondes = 0;                // secondes de fonctionnement (simulées ou réelles)
unsigned long dernierNiveauMs = 0, derniereEnergieMs = 0;
volatile bool heureInternetRecue = false;

// ================== L'HEURE ==================
bool heureConnue() { return MODE_SIMULATION || time(nullptr) > HEURE_PLAUSIBLE; }

tm maintenantLocal() {
  tm d = {};
  if (MODE_SIMULATION) {              // jours fictifs : 1er janvier 2026, 2 janvier…
    const time_t t = HEURE_PLAUSIBLE + simuS;
    gmtime_r(&t, &d);
  } else {
    const time_t t = time(nullptr);
    localtime_r(&t, &d);
  }
  return d;
}
int heureActuelle() { return heureConnue() ? maintenantLocal().tm_hour : -1; }

/** L'ESP32 dérive de plusieurs secondes par jour, le DS3231 presque pas : on recopie son heure. */
bool copierHorloge() {
  time_t t;
  if (!lireHorloge(t)) return false;
  const timeval tv = {t, 0};
  settimeofday(&tv, nullptr);
  return true;
}

// ================== RELAIS ==================
/** LA SEULE fonction qui touche au relais. En simulation, il reste toujours ouvert. */
void commanderRelais(bool ferme) { digitalWrite(BROCHE_RELAIS, ferme && !MODE_SIMULATION ? HIGH : LOW); }

bool enAlarme() { return pompe.etat == Etat::Defaut || fuites.alerte != Fuite::Aucune; }

bool toutAcquitter() {
  if (fuites.alerte != Fuite::Aucune) acquitterFuite(fuites);
  return acquitter(pompe, entrees);
}

void forcerArret(bool arret) {
  entrees.arretForce = arret;
  if (!MODE_SIMULATION) memoire.putBool("arret", arret);   // reste arrêtée après une coupure de courant
}

// ================== TÂCHES ==================
void mesurerSimulation() {
  avancerSimulation(simu, relaisFerme(pompe), (simuS % 86400) / 3600.0f);
  simuS++;
  litres = simu.litres;
  pompeL = simu.pompeL;
  distribueL = simu.distribueL;
  debitDistribue = simu.debitDistribue;
  const bool haut = simu.litres < 0.97f * simu.capaciteL;
  entrees = {true, 100 * litres / simu.capaciteL, haut, haut && !simu.cuveVide, true,
             simu.tensionV, simu.puissanceW, simu.debitPompe, entrees.arretForce};
}

void mesurerReel(float dureeS) {
  static uint32_t avant1 = 0, avant2 = 0;
  const uint32_t n1 = impulsions1, n2 = impulsions2;
  entrees.debitLmin = (n1 - avant1) / IMPULSIONS_PAR_LITRE_1 / dureeS * 60;
  debitDistribue = (n2 - avant2) / IMPULSIONS_PAR_LITRE_2 / dureeS * 60;
  avant1 = n1;
  avant2 = n2;
  pompeL = n1 / IMPULSIONS_PAR_LITRE_1;
  distribueL = n2 / IMPULSIONS_PAR_LITRE_2;

  float v, a;
  if (lireIna(v, a)) {
    entrees.tensionV = v;
    entrees.puissanceW = a > 0 ? v * a : 0;
    derniereEnergieMs = millis();
  }
  // Une lecture ratée est tolérée ; un capteur muet ne l'est pas.
  entrees.energieValide = derniereEnergieMs && millis() - derniereEnergieMs < 5000;
  entrees.niveauValide = dernierNiveauMs && millis() - dernierNiveauMs < 45000;
  entrees.noeudA = digitalRead(BROCHE_NOEUD_A);
  entrees.noeudB = digitalRead(BROCHE_NOEUD_B);
  batterieV = lireBatterie();
  if (secondes % 10 == 0) {
    lireTemperature();
    lancerSerieNiveau();
  }
}

/** Fin d'une série de 7 échos : la hauteur devient des litres. */
void mesurerNiveau() {
  float hauteurCm;
  if (!tirerEcho(hauteurCm)) return;
  litres = hauteurVersLitres(hauteurCm, TABLE, NB_POINTS);
  entrees.niveauPct = 100 * litres / CAPACITE_L;
  dernierNiveauMs = millis();
}

/** Nouveau jour : le bilan de la veille part dans bilans.csv. Marche aussi après une coupure à minuit. */
void verifierJour() {
  if (!heureConnue()) return;
  const tm d = maintenantLocal();
  const uint32_t date = (d.tm_year + 1900) * 10000u + (d.tm_mon + 1) * 100 + d.tm_mday;
  if (jour.date == date) return;
  if (jour.date != 0) {
    if (!MODE_SIMULATION) {
      ecrireBilan(jour);
      effacerVieuxJournaux();
    }
    Serial.printf("Bilan %lu : %.0f L pompés, %.0f Wh, %.0f L/kWh, %.1f h à vide évitées\n", (unsigned long)jour.date,
                  jour.pompeL, jour.energieWh, litresParKwh(jour), jour.eviteS / 3600.0);
    jour = BilanJour{};
  }
  jour.date = date;
}

void chaqueMinute() {
  if (!MODE_SIMULATION) {
    if (heureInternetRecue) {
      heureInternetRecue = false;
      ecrireHorloge(time(nullptr));
    } else if (secondes % 3600 == 0) {
      copierHorloge();
    }
  }
  verifierJour();
  if (entrees.niveauValide) {
    const Fuite avant = fuites.alerte;
    surveillerFuite(fuites, REGLAGES_FUITE, pompeL, distribueL, litres, relaisFerme(pompe), heureActuelle());
    if (fuites.alerte != avant) {
      jour.alarmes++;
      Serial.printf("ALERTE : %s\n", nomFuite(fuites.alerte));
    }
  }
  if (MODE_SIMULATION) return;        // pas d'écriture en mémoire flash avec des valeurs inventées

  if (heureConnue()) {
    const tm d = maintenantLocal();
    char chemin[24], ligne[120];
    strftime(chemin, sizeof(chemin), "/%Y-%m-%d.csv", &d);
    // Niveau inconnu : case vide, jamais une vieille valeur.
    char niveau[12] = "";
    if (entrees.niveauValide) snprintf(niveau, sizeof(niveau), "%.1f", litres);
    snprintf(ligne, sizeof(ligne), "%02d:%02d;%s;%.1f;%.1f;%.1f;%.1f;%.1f;%.1f;%d", d.tm_hour, d.tm_min, niveau,
             entrees.debitLmin, debitDistribue, entrees.tensionV, entrees.puissanceW, jour.energieWh, temperatureC, (int)pompe.etat);
    ajouterLigne(chemin, "heure;litres;L_min_pompe;L_min_distribue;V;W;Wh_jour;temp_air;etat", ligne);
  }
  if (secondes % 600 == 0) memoire.putBytes("jour", &jour, sizeof(jour));
}

/** Une seconde de fonctionnement : mesurer, décider, agir, compter. */
void uneSeconde(float dureeS) {
  secondes++;
  const double pompeAvant = pompeL, distribueAvant = distribueL;
  if (MODE_SIMULATION) mesurerSimulation();
  else mesurerReel(dureeS);

  const Etat avant = pompe.etat;
  etapePompe(pompe, entrees, REGLAGES);
  commanderRelais(relaisFerme(pompe));
  if (pompe.etat != avant) {
    if (pompe.etat == Etat::Defaut) jour.alarmes++;
    const tm d = maintenantLocal();
    Serial.printf("%02d:%02d  %s%s%s  (%.0f L)\n", d.tm_hour, d.tm_min, nomEtat(pompe.etat),
                  pompe.cause == Cause::Aucune ? "" : " : ", nomCause(pompe.cause), litres);
  }

  jour.pompeL += pompeL - pompeAvant;
  jour.distribueL += distribueL - distribueAvant;
  if (relaisFerme(pompe)) {
    jour.energieWh += entrees.puissanceW * dureeS / 3600;
    jour.pompageS += lround(dureeS);
  }
  if (marcheAVideEvitee(pompe, entrees, heureActuelle())) jour.eviteS += lround(dureeS);
  if (secondes % 60 == 0) chaqueMinute();
}

// ================== ÉCRAN, BUZZER, BOUTON ==================
void afficherEcran() {
  if (!ecranPresent) return;
  ecran.clearDisplay();               // la police de l'écran n'a pas d'accents
  ecran.setTextColor(SSD1306_WHITE);
  ecran.setCursor(0, 0);
  ecran.setTextSize(2);
  if (entrees.niveauValide) ecran.printf("%.0f L %.0f%%\n", litres, entrees.niveauPct);
  else ecran.println("Niveau ?");
  ecran.setTextSize(1);
  const char* noms[] = {"Attente du soleil", "Essai demarrage", "POMPAGE", "Pause", "DEFAUT"};
  ecran.setCursor(0, 22);
  ecran.println(noms[(int)pompe.etat]);
  ecran.printf("%.1f L/min  %.0f W\n", entrees.debitLmin, entrees.puissanceW);
  ecran.printf("Jour: %.0f L\n", jour.pompeL);
  if (fuites.alerte != Fuite::Aucune) ecran.println("ALERTE FUITE");
  if (MODE_SIMULATION) ecran.println("(simulation)");
  ecran.display();
}

void buzzerEtBouton() {
  digitalWrite(BROCHE_BUZZER, enAlarme() && millis() % 5000 < 200);
  static bool avant = HIGH;
  static unsigned long changement = 0;
  const bool lu = digitalRead(BROCHE_BOUTON);
  if (lu != avant && millis() - changement > 50) {
    avant = lu;
    changement = millis();
    if (lu == LOW && !toutAcquitter()) Serial.println("Acquittement refusé : la cause est toujours là.");
  }
}

void lireClavier() {
  if (!Serial.available()) return;
  const char c = Serial.read();
  if (c == 'a') Serial.println(toutAcquitter() ? "Acquitté" : "Refusé : la cause est toujours là.");
  if (c == 'x') {
    forcerArret(!entrees.arretForce);
    Serial.println(entrees.arretForce ? "Pompe arrêtée" : "Pompe en automatique");
  }
  if (c == 'i') {
    Serial.printf("Niveau %s %.1f L | distance %.1f cm | air %.1f °C%s\n", entrees.niveauValide ? "ok" : "INVALIDE", litres,
                  derniereDistanceCm, temperatureC, temperatureValide ? "" : " (sonde absente, valeur de repli)");
    Serial.printf("Impulsions : %lu et %lu | %.2f V  %.1f W %s | noeuds A=%d B=%d | batterie %.2f V\n", (unsigned long)impulsions1,
                  (unsigned long)impulsions2, entrees.tensionV, entrees.puissanceW, entrees.energieValide ? "" : "(INA226 ABSENT)",
                  entrees.noeudA, entrees.noeudB, batterieV);
  }
  if (!MODE_SIMULATION) return;
  if (c == 'f') simu.fuiteLh = simu.fuiteLh ? 0 : 5;
  if (c == 'r') simu.fuiteLh = simu.fuiteLh ? 0 : 600;
  if (c == 'v') simu.cuveVide = !simu.cuveVide;
  if (c == 'b') simu.vanneFermee = !simu.vanneFermee;
  if (c == 'n') simu.nuages = !simu.nuages;
  if (c == 'o') simu.robinetOuvert = !simu.robinetOuvert;
  if (c == '+') acceleration = acceleration == 60 ? 1 : 60;
  if (c && strchr("frvbno+", c))
    Serial.printf("fuite %.0f L/h, cuve vide %d, vanne bouchée %d, nuages %d, robinet %d, vitesse %d×\n", simu.fuiteLh,
                  simu.cuveVide, simu.vanneFermee, simu.nuages, simu.robinetOuvert, acceleration);
}

// ================== PAGE WEB ==================
void envoyerEtat() {
  const tm d = maintenantLocal();
  char date[12] = "", heure[8] = "", niveau[48] = "\"litres\":null,\"pct\":null";
  if (heureConnue()) {
    strftime(date, sizeof(date), "%Y-%m-%d", &d);
    strftime(heure, sizeof(heure), "%H:%M", &d);
  }
  if (entrees.niveauValide) snprintf(niveau, sizeof(niveau), "\"litres\":%.1f,\"pct\":%.1f", litres, entrees.niveauPct);
  char json[900];
  snprintf(json, sizeof(json),
           "{\"simulation\":%s,%s,\"etat\":\"%s\",\"cause\":\"%s\",\"defaut\":%s,\"fuite\":\"%s\",\"fuiteLh\":%.1f,"
           "\"qp\":%.2f,\"qd\":%.2f,\"v\":%.2f,\"w\":%.1f,\"bat\":%.2f,\"batBasse\":%s,\"force\":%s,"
           "\"jp\":%.1f,\"jd\":%.1f,\"je\":%.1f,\"jr\":%.0f,\"jv\":%lu,\"date\":\"%s\",\"heure\":\"%s\"}",
           MODE_SIMULATION ? "true" : "false", niveau, nomEtat(pompe.etat), nomCause(pompe.cause),
           pompe.etat == Etat::Defaut ? "true" : "false", nomFuite(fuites.alerte), fuites.estimationLh, entrees.debitLmin,
           debitDistribue, entrees.tensionV, entrees.puissanceW, batterieV,
           !MODE_SIMULATION && batterieV < BATTERIE_BASSE_V ? "true" : "false", entrees.arretForce ? "true" : "false",
           jour.pompeL, jour.distribueL, jour.energieWh, litresParKwh(jour), (unsigned long)jour.eviteS, date, heure);
  serveur.send(200, "application/json; charset=utf-8", json);
}

void traiterCommande() {
  if (!commandeAutorisee(serveur)) return;
  const String action = serveur.arg("action");
  if (action == "acquitter") {
    if (!toutAcquitter()) {
      serveur.send(409, "text/plain; charset=utf-8", String("Impossible : ") + nomCause(causeDefaut(entrees)) + ".");
      return;
    }
  } else if (action == "arret") {
    forcerArret(true);
  } else if (action == "reprise") {
    forcerArret(false);
  } else if (action == "heure" && !MODE_SIMULATION) {
    const long long t = strtoll(serveur.arg("valeur").c_str(), nullptr, 10);
    if (t < HEURE_PLAUSIBLE || t > 4102444800LL) {   // entre 2026 et 2100
      serveur.send(400, "text/plain; charset=utf-8", "Heure incorrecte.");
      return;
    }
    ecrireHorloge(t);
    const timeval tv = {(time_t)t, 0};               // l'heure marche même sans DS3231 (jusqu'à la prochaine coupure)
    settimeofday(&tv, nullptr);
  } else {
    serveur.send(400, "text/plain; charset=utf-8", "Commande inconnue.");
    return;
  }
  serveur.send(200, "text/plain", "ok");
}

void taches();

/** Envoie un fichier par morceaux, en continuant à surveiller la pompe pendant le téléchargement. */
void envoyerFichier(const String& chemin) {
  File f;
  if (!MODE_SIMULATION && LittleFS.exists(chemin)) f = LittleFS.open(chemin, "r");
  if (!f) {
    serveur.send(404, "text/plain; charset=utf-8", "Pas encore de mesures.");
    return;
  }
  size_t reste = f.size();            // la taille annoncée : le fichier peut grandir pendant l'envoi
  serveur.setContentLength(reste);
  serveur.send(200, "text/csv; charset=utf-8", "");
  static uint8_t tampon[1024];
  while (reste && serveur.client().connected()) {
    const size_t n = f.read(tampon, min(reste, sizeof(tampon)));
    if (!n || serveur.client().write(tampon, n) != n) break;
    reste -= n;
    taches();
    feedLoopWDT();
  }
}

void preparerReseau() {
  bool connecte = false;
  if (strlen(WIFI_NOM)) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_NOM, WIFI_MOT_DE_PASSE);
    const unsigned long debut = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - debut < 15000) delay(250);
    connecte = WiFi.status() == WL_CONNECTED;
  }
  if (connecte) {
    if (!MODE_SIMULATION) {
      sntp_set_time_sync_notification_cb([](timeval*) { heureInternetRecue = true; });
      configTzTime("<+03>-3", "pool.ntp.org");       // Djibouti : UTC+3, sans heure d'été
    }
    Serial.print("Page : http://");
    Serial.println(WiFi.localIP());
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(RESEAU_BOITIER_NOM, RESEAU_BOITIER_MOT_DE_PASSE);
    Serial.print("Réseau « " RESEAU_BOITIER_NOM " », page : http://");
    Serial.println(WiFi.softAPIP());
  }
  if (MDNS.begin("reservoir")) MDNS.addService("http", "tcp", 80);

  static const char* entetes[] = {EN_TETE_COMMANDE};
  serveur.collectHeaders(entetes, 1);
  serveur.on("/", []() { if (autorise(serveur)) serveur.send_P(200, "text/html; charset=utf-8", PAGE_TABLEAU); });
  serveur.on("/etat", []() { if (autorise(serveur)) envoyerEtat(); });
  serveur.on("/commande", HTTP_POST, traiterCommande);
  serveur.on("/bilans", []() { if (autorise(serveur)) envoyerFichier("/bilans.csv"); });
  serveur.on("/journal", []() {
    if (!autorise(serveur)) return;
    const String j = serveur.arg("jour");
    if (dateCorrecte(j)) envoyerFichier("/" + j + ".csv");
    else serveur.send(400, "text/plain; charset=utf-8", "Date attendue : AAAA-MM-JJ");
  });
  serveur.begin();
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  pinMode(BROCHE_RELAIS, OUTPUT);     // d'abord : pompe arrêtée
  commanderRelais(false);
  pinMode(BROCHE_BUZZER, OUTPUT);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);

  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Réservoir intelligent (SIMULATION, relais jamais commandé)" : "Réservoir intelligent");
  setenv("TZ", "<+03>-3", 1);
  tzset();

  Wire.begin(21, 22);
  Wire.setTimeOut(50);
  Wire.beginTransmission(0x3C);
  ecranPresent = Wire.endTransmission() == 0 && ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);

  if (!MODE_SIMULATION) {
    preparerMateriel();
    if (!copierHorloge()) Serial.println("Horloge absente ou pas réglée : règle l'heure depuis la page.");
    if (!LittleFS.begin(true)) Serial.println("Mémoire des journaux inutilisable");
    memoire.begin("reservoir");
    entrees.arretForce = memoire.getBool("arret", false);
    if (memoire.getBytesLength("jour") == sizeof(jour)) memoire.getBytes("jour", &jour, sizeof(jour));
  }
  preparerReseau();

  // Première mesure de niveau tout de suite, pour ne pas partir en défaut « capteur absent ».
  if (!MODE_SIMULATION) {
    lancerSerieNiveau();
    while (serieEnCours) {
      mesurerNiveau();
      delay(100);
    }
  }

  // Chien de garde : si la boucle se bloque 15 s, l'ESP32 redémarre, donc le relais s'ouvre.
  const esp_task_wdt_config_t garde = {.timeout_ms = 15000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void taches() {
  static unsigned long derniereSeconde = millis(), dernierTir = 0, dernierEcran = 0;
  const unsigned long m = millis();
  if (serieEnCours && m - dernierTir >= 100) {
    dernierTir = m;
    mesurerNiveau();
  }
  if (m - derniereSeconde >= 1000) {
    const float duree = (m - derniereSeconde) / 1000.0f;
    derniereSeconde = m;
    if (MODE_SIMULATION) {
      for (int i = 0; i < acceleration; i++) uneSeconde(1);
    } else {
      uneSeconde(duree);
    }
  }
  if (m - dernierEcran >= 2000) {
    dernierEcran = m;
    afficherEcran();
  }
  buzzerEtBouton();
}

void loop() {
  serveur.handleClient();
  taches();
  lireClavier();
  delay(2);
}
