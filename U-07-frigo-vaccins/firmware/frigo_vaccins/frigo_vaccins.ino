/*
  LE RÉFRIGÉRATEUR À VACCINS SANS BATTERIE (projet U-07) · ESP32
  Le jour, le compresseur fabrique de la glace avec le panneau ; la nuit, la glace garde le froid.
  Ce programme surveille les températures, autorise ou interdit le compresseur, donne l'alarme et
  enregistre tout. La nuit, l'ESP32 dort et se réveille toutes les 5 minutes pour mesurer.

  Fichiers :
    froid.h, bilan.h, simulation.h      la logique, testée sans carte (tests/)
    materiel.h                          les capteurs
    journal.h, page.h, securite.h       fichiers CSV, page web, mots de passe
  Avant de téléverser : copie config.exemple.h en config.h et change les mots de passe.

  ⚠️ PROTOTYPE : aucun vrai vaccin, flacons témoins uniquement.
  ⚠️ Le thermostat mécanique reste EN SÉRIE avec le relais. Ce programme ne le remplace pas.

  Moniteur série (115200 bauds, fin de ligne « Nouvelle ligne ») :
    i = mesures   l = liste des sondes   p 3 1 = la sonde n° 3 est à la position 1   a = couper le son
    en simulation : s = plus de soleil, d = sonde LIMITE débranchée, g = produit à 1,5 °C, o = couvercle ouvert
*/
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <driver/rtc_io.h>
#include <esp_sntp.h>
#include <esp_task_wdt.h>
#include <sys/time.h>
#include "config.h"
#include "securite.h"
#include "froid.h"
#include "bilan.h"
#include "simulation.h"
#include "materiel.h"
#include "journal.h"
#include "page.h"

/** Tout ce qui doit survivre au sommeil (mémoire RTC) et aux coupures (mémoire flash, chaque heure). */
struct Etat {
  Compresseur compresseur;
  Alarmes alarmes;
  Glace glace;
  Bilan bilan;
  SansSoleil sansSoleil;
  Regime regime;
  time_t derniereMesure = 0;
  time_t derniereLigne = 0;
  time_t derniereSauvegarde = 0;
  bool couvercleAvant = false;
};
RTC_DATA_ATTR Etat etat;
RTC_DATA_ATTR uint8_t adresses[NB_SONDES][8];

WebServer serveur(80);
Preferences memoire;
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
bool ecranPresent = false, reseauActif = false;
Temperatures temperatures;
Simulation simu;
uint32_t simuS = 6 * 3600;
float panneauV = ABSENT, compresseurW = 0, celluleV = ABSENT;
volatile bool ntpRecu = false;
unsigned long boutonMs = 0;                    // dernier appui : on reste éveillé 60 s

// ================== L'HEURE ==================
bool heureConnue() { return MODE_SIMULATION || time(nullptr) > HEURE_PLAUSIBLE; }
time_t maintenant() { return MODE_SIMULATION ? HEURE_PLAUSIBLE - 3 * 3600 + simuS : time(nullptr); }   // 0 h à Djibouti
tm maintenantLocal() {
  tm d;
  const time_t t = maintenant();
  localtime_r(&t, &d);
  return d;
}
bool copierHorloge() {
  time_t t;
  if (!lireHorloge(t)) return false;
  const timeval tv = {t, 0};
  settimeofday(&tv, nullptr);
  return true;
}

// ================== RELAIS ==================
/** LA SEULE fonction qui touche au relais NF. Au repos, le compresseur est autorisé (thermostat mécanique seul). */
void commanderRelais(bool autorise) {
  const bool exciter = !autorise && !MODE_SIMULATION;
  digitalWrite(BROCHE_RELAIS, exciter == RELAIS_ACTIF_HAUT);
}

// ================== MÉMOIRE ==================
void sauver() {
  if (MODE_SIMULATION) return;
  memoire.putBytes("etat", &etat, sizeof(etat));
  etat.derniereSauvegarde = maintenant();
}
void restaurer() {
  if (memoire.getBytesLength("etat") == sizeof(etat)) memoire.getBytes("etat", &etat, sizeof(etat));
  if (memoire.getBytesLength("sondes") == sizeof(adresses)) memoire.getBytes("sondes", adresses, sizeof(adresses));
  etat.compresseur = Compresseur{};            // après une coupure : 5 min d'attente
}

void noterEvenement(const String& texte) {
  const tm d = maintenantLocal();
  char h[20];
  strftime(h, sizeof(h), "%Y-%m-%d;%H:%M", &d);
  Serial.println(String(h) + "  " + texte);
  if (!MODE_SIMULATION && heureConnue()) ajouterLigne("/evenements.csv", "date;heure;evenement;T_produit", String(h) + ";" + texte + caseCsv(temperatures.produit, 2));
}

// ================== JOURNAL ==================
void noterMesures() {
  if (MODE_SIMULATION || !heureConnue()) return;
  const tm d = maintenantLocal();
  char chemin[24], heure[8];
  strftime(chemin, sizeof(chemin), "/%Y-%m-%d.csv", &d);
  strftime(heure, sizeof(heure), "%H:%M", &d);
  const Temperatures& t = temperatures;
  String l = heure;
  for (float x : {t.produit, t.haut, t.bas, t.limite, t.fond, t.hautBain, t.coffre, t.exterieur, t.boitier}) l += caseCsv(x, 2);
  l += caseCsv(panneauV, 1) + caseCsv(compresseurW, 0) + caseCsv(etat.bilan.energieWh, 0) + caseCsv(etat.compresseur.autorise, 0);
  l += caseCsv((int)etat.compresseur.raison, 0) + caseCsv(etat.glace.kg, 1) + caseCsv(celluleV, 2) + caseCsv(etat.alarmes.actives, 0) + caseCsv(etat.regime.jour, 0);
  ajouterLigne(chemin, "heure;produit;compartiment_haut;compartiment_bas;limite;fond;haut_bain;coffre;exterieur;boitier;panneau_V;panneau_W;"
                       "energie_Wh;autorise;raison;glace_estimee_kg;cellule_V;alarmes;jour", l);
}

void verifierDate() {
  if (!heureConnue()) return;
  const tm d = maintenantLocal();
  const uint32_t date = (d.tm_year + 1900) * 10000u + (d.tm_mon + 1) * 100 + d.tm_mday;
  Bilan& b = etat.bilan;
  if (b.date == date) return;
  if (b.date != 0) {
    Serial.printf("Bilan %lu : produit %.1f à %.1f °C, %.0f min hors plage, %.0f Wh, %.1f h sans soleil entre 2 et 8 °C\n", (unsigned long)b.date,
                  b.produitMin, b.produitMax, (b.froidS + b.chaudS) / 60, b.energieWh, b.autonomieMaxS / 3600);
    if (!MODE_SIMULATION) {
      ecrireBilan(b, etat.glace);
      effacerVieuxJournaux();
    }
    b = Bilan{};
  }
  b.date = date;
}

// ================== UNE MESURE COMPLÈTE ==================
void mesurer() {
  float secondes = 10;
  bool ouvert;
  if (MODE_SIMULATION) {
    simuS += 10;
    avancerSimulation(simu, etat.compresseur.autorise, (simuS % 86400) / 3600.0f, 10);
    temperatures = mesurerSimulation(simu);
    panneauV = simu.panneauV;
    compresseurW = simu.compresseurW;
    etat.bilan.energieWh += compresseurW * 10 / 3600;
    celluleV = 3.3f;
    ouvert = simu.couvercleOuvert;
  } else {
    const time_t t = time(nullptr);            // l'horloge interne continue pendant le sommeil
    if (etat.derniereMesure && t > etat.derniereMesure && t - etat.derniereMesure < 7 * 86400) secondes = t - etat.derniereMesure;
    etat.derniereMesure = t;
    temperatures = lireTemperatures(adresses);
    celluleV = lireCellule();
    ouvert = couvercleOuvert();
  }

  const bool tourne = compresseurW > MARCHE_W;
  static bool tournaitAvant = false;
  if (tourne && !tournaitAvant) etat.bilan.demarrages++;
  tournaitAvant = tourne;
  if (tourne) etat.bilan.marcheS += secondes;
  if (ouvert && !etat.couvercleAvant) etat.bilan.ouvertures++;
  etat.couvercleAvant = ouvert;

  const bool autoriseAvant = etat.compresseur.autorise;
  etapeCompresseur(etat.compresseur, temperatures, secondes);
  commanderRelais(etat.compresseur.autorise);
  if (autoriseAvant != etat.compresseur.autorise) Serial.printf("Compresseur : %s\n", nomRaison(etat.compresseur.raison));

  estimerGlace(etat.glace, temperatures, compresseurW, secondes);
  suivreSansSoleil(etat.sansSoleil, tourne, temperatures.produit, secondes);
  suivreRegime(etat.regime, panneauV, secondes);
  const uint16_t avant = etat.alarmes.actives;
  etapeAlarmes(etat.alarmes, temperatures, ouvert, celluleV, partGlace(etat.glace), heureConnue(), secondes);
  const uint16_t nouvelles = etat.alarmes.actives & ~avant;
  for (int i = 0; i < NB_ALARMES; i++) if (nouvelles >> i & 1) noterEvenement(NOM_ALARME[i]);
  if (nouvelles & GRAVES) etat.bilan.alarmesGraves++;

  verifierDate();
  ajouterMesure(etat.bilan, temperatures, etat.sansSoleil, secondes);
  if (maintenant() - etat.derniereLigne >= 295 || nouvelles) {
    etat.derniereLigne = maintenant();
    noterMesures();
  }
  if (maintenant() - etat.derniereSauvegarde >= 3600) sauver();
}

/** Chaque seconde : la puissance du panneau varie vite (nuages). */
void mesurerEnergie(float dureeS) {
  if (MODE_SIMULATION) return;
  if (lirePanneau(panneauV, compresseurW)) etat.bilan.energieWh += compresseurW * dureeS / 3600;
  else compresseurW = 0;
}

// ================== SIGNAUX ==================
void signaler() {
  const uint16_t a = etat.alarmes.actives;
  const unsigned long m = millis();
  const bool sonner = doitSonner(etat.alarmes) && !MODE_SIMULATION;
  digitalWrite(BROCHE_BUZZER, sonner && m % 1000 < ((a & GEL) ? 500 : 150));
  digitalWrite(BROCHE_ROUGE, a & GRAVES ? HIGH : a && m % 1000 < 100);
  digitalWrite(BROCHE_VERTE, !a && m % 3000 < 50);
}

void afficherEcran() {
  if (!ecranPresent) return;
  ecran.clearDisplay();                        // la police de l'écran n'a pas d'accents
  ecran.setTextColor(SSD1306_WHITE);
  ecran.setCursor(0, 0);
  ecran.setTextSize(3);
  if (present(temperatures.produit)) ecran.printf("%.1f C\n", temperatures.produit);
  else ecran.println("SONDE ?");
  ecran.setTextSize(1);
  ecran.setCursor(0, 28);
  ecran.printf("Glace %.1f kg  %.0f h\n", etat.glace.kg, autonomieH(etat.glace, temperatures.exterieur));
  ecran.println(compresseurW > MARCHE_W ? "Compresseur en marche" : etat.compresseur.autorise ? "Attend le soleil" : "Compresseur arrete");
  const uint16_t a = etat.alarmes.actives;
  if (a & GEL) ecran.println("ALARME GEL");
  else if (a & CHAUD) ecran.println("ALARME CHAUD");
  else if (a & CAPTEUR) ecran.println("SONDE ABSENTE");
  else if (a) ecran.println("Attention");
  if (MODE_SIMULATION) ecran.println("(simulation)");
  ecran.display();
}

void couperSon() {
  if (!doitSonner(etat.alarmes)) return;
  acquitter(etat.alarmes);
  noterEvenement("alarme acquittee");
}

void suivreBouton() {
  static bool avant = HIGH;
  const bool lu = digitalRead(BROCHE_BOUTON);
  if (lu == LOW && avant == HIGH && (boutonMs == 0 || millis() - boutonMs > 300)) {
    boutonMs = max(1UL, millis());
    couperSon();
  }
  avant = lu;
}

// ================== CLAVIER ==================
void listerSondes() {
  const int nb = bus18b20.getDeviceCount();
  Serial.printf("%d sonde(s). Chauffe-en une avec la main pour la reconnaître.\n", nb);
  for (int i = 0; i < nb; i++) {
    DeviceAddress a;
    if (!bus18b20.getAddress(a, i)) continue;
    Serial.printf("  n° %d  %.2f °C", i + 1, bus18b20.getTempC(a));
    for (int k = 0; k < NB_SONDES; k++) if (memcmp(a, adresses[k], 8) == 0) Serial.printf("  position %d (%s)", k + 1, NOM_SONDE[k]);
    Serial.println();
  }
  for (int k = 0; k < NB_SONDES; k++) Serial.printf("%d=%s ", k + 1, NOM_SONDE[k]);
  Serial.println();
}

void executer(const char* ligne) {
  const char c = ligne[0];
  const Temperatures& t = temperatures;
  if (c == 'i') {
    Serial.printf("Produit %.2f | compartiment %.2f / %.2f | limite %.2f | fond %.2f | haut du bain %.2f | coffre %.2f | ext %.2f | boîtier %.2f\n",
                  t.produit, t.haut, t.bas, t.limite, t.fond, t.hautBain, t.coffre, t.exterieur, t.boitier);
    Serial.printf("Compresseur %s | panneau %.1f V %.1f W | cellule %.2f V | glace estimée %.1f kg | régime %s | « nan » = pas mesuré\n",
                  nomRaison(etat.compresseur.raison), panneauV, compresseurW, celluleV, etat.glace.kg, etat.regime.jour ? "jour" : "nuit");
    for (int i = 0; i < NB_ALARMES; i++) if (etat.alarmes.actives >> i & 1) Serial.printf("ALARME : %s\n", NOM_ALARME[i]);
  } else if (c == 'a') {
    couperSon();
  } else if (c == 'l' && !MODE_SIMULATION) {
    listerSondes();
  } else if (c == 'p' && !MODE_SIMULATION) {
    int n, p;
    DeviceAddress a;
    if (sscanf(ligne + 1, "%d %d", &n, &p) != 2 || n < 1 || p < 1 || p > NB_SONDES || !bus18b20.getAddress(a, n - 1)) {
      Serial.println("Exemple : p 3 1 (sonde n° 3 de la liste l, position 1)");
      return;
    }
    for (auto& s : adresses) if (memcmp(s, a, 8) == 0) memset(s, 0, 8);   // une sonde = une seule position
    memcpy(adresses[p - 1], a, 8);
    memoire.putBytes("sondes", adresses, sizeof(adresses));
    Serial.printf("Sonde %d : %s\n", n, NOM_SONDE[p - 1]);
  } else if (MODE_SIMULATION && strchr("sdgo", c)) {
    bool& panne = c == 's' ? simu.sansSoleil : c == 'd' ? simu.sondeLimiteAbsente : c == 'g' ? simu.produitGele : simu.couvercleOuvert;
    panne = !panne;
    Serial.println(panne ? "Panne simulée." : "Panne terminée.");
  } else {
    Serial.println("Commandes : i, a, l, p 3 1. En simulation : i, a, s, d, g, o");
  }
}

void lireClavier() {
  static char ligne[24];
  static size_t n = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (n) executer(ligne);
      n = 0;
    } else if (n < sizeof(ligne) - 1) {
      ligne[n++] = c;
    }
  }
}

// ================== PAGE WEB ==================
/** "nom":valeur, ou null si la mesure est absente. */
String champ(const char* nom, double x, int decimales) {
  return String("\"") + nom + "\":" + (present(x) ? String(x, (unsigned)decimales) : String("null")) + ",";
}

void envoyerEtat() {
  const tm d = maintenantLocal();
  char date[12] = "", heure[8] = "";
  if (heureConnue()) {
    strftime(date, sizeof(date), "%Y-%m-%d", &d);
    strftime(heure, sizeof(heure), "%H:%M", &d);
  }
  const Bilan& b = etat.bilan;
  String alarmes;
  for (int i = 0; i < NB_ALARMES; i++) if (etat.alarmes.actives >> i & 1) alarmes += (alarmes.isEmpty() ? "" : "\\n") + String(NOM_ALARME[i]);
  String j = "{";
  j.reserve(900);
  j += champ("simulation", MODE_SIMULATION, 0) + champ("produit", temperatures.produit, 2) + champ("glace", etat.glace.kg, 1);
  j += champ("autonomie", autonomieH(etat.glace, temperatures.exterieur), 0) + champ("sans", etat.sansSoleil.dureeS / 3600, 1);
  j += champ("marche", compresseurW > MARCHE_W, 0) + champ("watts", compresseurW, 0) + champ("min", b.produitMin, 1) + champ("max", b.produitMax, 1);
  j += champ("hors", (b.froidS + b.chaudS) / 60, 0) + champ("wh", b.energieWh, 0) + champ("ouvertures", b.ouvertures, 0);
  j += champ("sonne", doitSonner(etat.alarmes), 0);
  j += String("\"comp\":\"") + (etat.compresseur.autorise ? "attend le soleil" : nomRaison(etat.compresseur.raison)) + "\",\"alarmes\":\"" + alarmes + "\",";
  j += String("\"date\":\"") + date + "\",\"heure\":\"" + heure + "\"}";
  serveur.send(200, "application/json; charset=utf-8", j);
}

void refuser(const char* texte) { serveur.send(400, "text/plain; charset=utf-8", texte); }

void traiterCommande() {
  if (!commandeAutorisee(serveur)) return;
  const String action = serveur.arg("action"), valeur = serveur.arg("valeur");
  if (action == "acquitter") {
    couperSon();
  } else if (action == "jauge") {
    const float mm = valeur.toFloat();
    if (valeur.isEmpty() || mm < 0 || mm > 8) return refuser("La jauge va de 0 à 8 mm.");
    etat.glace.kg = min(mm / MM_PAR_KG, GLACE_MAX_KG);
    noterEvenement("jauge de glace lue");
  } else if (action == "heure" && !MODE_SIMULATION) {
    const long long t = strtoll(valeur.c_str(), nullptr, 10);
    if (t < HEURE_PLAUSIBLE || t > 4102444800LL) return refuser("Heure incorrecte.");
    ecrireHorloge(t);
    const timeval tv = {(time_t)t, 0};
    settimeofday(&tv, nullptr);
    etat.derniereMesure = etat.derniereLigne = etat.derniereSauvegarde = t;   // ce saut d'heure n'est pas une durée
  } else {
    return refuser("Commande inconnue.");
  }
  serveur.send(200, "text/plain", "ok");
}

void taches();

/** Envoie un fichier par morceaux, en continuant à surveiller pendant le téléchargement. */
void envoyerFichier(const String& chemin) {
  File f;
  if (!MODE_SIMULATION && LittleFS.exists(chemin)) f = LittleFS.open(chemin, "r");
  if (!f) {
    serveur.send(404, "text/plain; charset=utf-8", "Pas encore de données.");
    return;
  }
  size_t reste = f.size();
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

/** Le Wi-Fi consomme trop pour la pile : il ne démarre que le jour. */
void demarrerReseau() {
  reseauActif = true;
  bool connecte = false;
  if (strlen(WIFI_NOM)) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_NOM, WIFI_MOT_DE_PASSE);
    const unsigned long debut = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - debut < 10000) {
      delay(250);
      feedLoopWDT();
    }
    connecte = WiFi.status() == WL_CONNECTED;
  }
  if (connecte) {
    if (!MODE_SIMULATION) {
      sntp_set_time_sync_notification_cb([](timeval*) { ntpRecu = true; });
      configTzTime("<+03>-3", "pool.ntp.org");               // Djibouti : UTC+3
    }
    Serial.print("Page : http://");
    Serial.println(WiFi.localIP());
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(RESEAU_BOITIER_NOM, RESEAU_BOITIER_MOT_DE_PASSE);
    Serial.print("Réseau « " RESEAU_BOITIER_NOM " », page : http://");
    Serial.println(WiFi.softAPIP());
  }
  if (MDNS.begin("frigo")) MDNS.addService("http", "tcp", 80);
  static const char* entetes[] = {EN_TETE_COMMANDE};
  serveur.collectHeaders(entetes, 1);
  serveur.on("/", []() { if (autorise(serveur)) serveur.send_P(200, "text/html; charset=utf-8", PAGE_TABLEAU); });
  serveur.on("/etat", []() { if (autorise(serveur)) envoyerEtat(); });
  serveur.on("/commande", HTTP_POST, traiterCommande);
  serveur.on("/bilans", []() { if (autorise(serveur)) envoyerFichier("/bilans.csv"); });
  serveur.on("/evenements", []() { if (autorise(serveur)) envoyerFichier("/evenements.csv"); });
  serveur.on("/journal", []() {
    if (!autorise(serveur)) return;
    const String j = serveur.arg("jour");
    if (dateCorrecte(j)) envoyerFichier("/" + j + ".csv");
    else refuser("Date attendue : AAAA-MM-JJ");
  });
  serveur.begin();
}

// ================== SOMMEIL DE LA NUIT ==================
void dormir() {
  if (ecranPresent) ecran.ssd1306_command(SSD1306_DISPLAYOFF);
  commanderRelais(true);                       // relais au repos : seul le thermostat mécanique décide
  digitalWrite(BROCHE_BUZZER, LOW);
  digitalWrite(BROCHE_ROUGE, LOW);
  digitalWrite(BROCHE_VERTE, LOW);
  Serial.println("Nuit : je dors.");
  Serial.flush();
  esp_sleep_enable_timer_wakeup(sommeilS(etat.alarmes) * 1000000ULL);
  // Réveil aussi par le bouton (niveau bas) et par l'ouverture du couvercle (niveau haut).
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
  for (int b : {BROCHE_BOUTON, BROCHE_COUVERCLE}) {
    rtc_gpio_pullup_en((gpio_num_t)b);
    rtc_gpio_pulldown_dis((gpio_num_t)b);
  }
  esp_sleep_enable_ext0_wakeup((gpio_num_t)BROCHE_BOUTON, 0);
  if (!couvercleOuvert()) esp_sleep_enable_ext1_wakeup(1ULL << BROCHE_COUVERCLE, ESP_EXT1_WAKEUP_ANY_HIGH);
  esp_deep_sleep_start();
}

bool peutDormir() {
  if (MODE_SIMULATION || etat.regime.jour) return false;
  if (couvercleOuvert() && etat.alarmes.couvercleS < 600) return false;   // compter l'ouverture, et biper
  if (boutonMs && millis() - boutonMs < 60000) return false;
  return !doitSonner(etat.alarmes) || millis() > 20000;                  // une alarme sonne 20 s à chaque réveil
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  const esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  const bool reveil = cause != ESP_SLEEP_WAKEUP_UNDEFINED;
  rtc_gpio_deinit((gpio_num_t)BROCHE_BOUTON);
  rtc_gpio_deinit((gpio_num_t)BROCHE_COUVERCLE);
  commanderRelais(true);
  pinMode(BROCHE_RELAIS, OUTPUT);
  pinMode(BROCHE_BUZZER, OUTPUT);
  pinMode(BROCHE_ROUGE, OUTPUT);
  pinMode(BROCHE_VERTE, OUTPUT);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  pinMode(BROCHE_COUVERCLE, INPUT_PULLUP);

  Serial.begin(115200);
  if (!reveil) delay(300);
  setenv("TZ", "<+03>-3", 1);
  tzset();
  Wire.begin(21, 22);
  Wire.setTimeOut(50);

  if (!MODE_SIMULATION) {
    memoire.begin("frigo");
    if (!reveil) restaurer();
    copierHorloge();
    if (!LittleFS.begin(true)) Serial.println("Mémoire des journaux inutilisable");
    bus18b20.begin();
    bus18b20.setResolution(12);
    mesurerEnergie(0);                         // le premier appel règle le module
    delay(reveil ? 0 : 900);
    mesurerEnergie(0);
  }
  if (!reveil) Serial.println(MODE_SIMULATION ? "Réfrigérateur (SIMULATION, relais jamais commandé)" : "Réfrigérateur à vaccins, PROTOTYPE");
  if (cause == ESP_SLEEP_WAKEUP_EXT0) {        // réveillé par le bouton
    boutonMs = 1;
    couperSon();
  }
  mesurer();

  // L'écran ne s'allume pas à chaque réveil de la nuit, seulement si quelqu'un est là.
  if (!reveil || etat.regime.jour || cause != ESP_SLEEP_WAKEUP_TIMER || doitSonner(etat.alarmes)) {
    Wire.beginTransmission(0x3C);
    ecranPresent = Wire.endTransmission() == 0 && ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);
  }

  // Chien de garde : si la boucle se bloque 30 s, l'ESP32 redémarre.
  const esp_task_wdt_config_t garde = {.timeout_ms = 30000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void taches() {
  static unsigned long derniereSeconde = millis(), derniereMesure = millis(), dernierEcran = 0;
  const unsigned long m = millis();
  if (m - derniereSeconde >= 1000) {
    mesurerEnergie((m - derniereSeconde) / 1000.0f);
    derniereSeconde = m;
    if (MODE_SIMULATION) for (int i = 0; i < 6; i++) mesurer();    // une minute simulée par seconde
    if (ntpRecu) {
      ntpRecu = false;
      ecrireHorloge(time(nullptr));
    }
  }
  if (!MODE_SIMULATION && m - derniereMesure >= 10000) {
    derniereMesure = m;
    mesurer();
  }
  if (dernierEcran == 0 || m - dernierEcran >= 2000) {
    dernierEcran = max(1UL, m);
    afficherEcran();
  }
  suivreBouton();
  signaler();
}

void loop() {
  if (!reseauActif && (etat.regime.jour || MODE_SIMULATION)) demarrerReseau();
  if (reseauActif) serveur.handleClient();
  taches();
  lireClavier();
  if (peutDormir()) dormir();
  delay(2);
}
