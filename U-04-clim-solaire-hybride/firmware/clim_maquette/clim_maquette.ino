/*
  LA CLIM SOLAIRE, MAQUETTE 12 V (projet U-04) · ESP32
  Une glacière à compresseur refroidit une petite pièce et fabrique de la glace avec le soleil ;
  le soir, la glace refroidit la pièce. Le réseau ne sert qu'en appoint, et tout est mesuré.

  Fichiers :
    froid.h, energie.h, indicateurs.h, simulation.h   la logique, testée sans carte (tests/)
    materiel.h                                        les capteurs
    journal.h, page.h, securite.h                     fichiers CSV, page web, mots de passe
  Avant de téléverser : copie config.exemple.h en config.h et change les mots de passe.

  ⚠️ Partie 230 V : compartiment fermé, vérifié par un encadrant avant la première mise sous tension.
  ⚠️ On n'ouvre et on ne perce JAMAIS la glacière (fluide frigorigène).

  Moniteur série (115200 bauds, fin de ligne « Nouvelle ligne ») :
    i = mesures   l = liste des sondes DS18B20   p 3 1 = la sonde n° 3 est à la position 1
    en simulation : n = nuages, d = capteur de la pièce débranché, r = relais du réseau collé, + = vitesse 1× / 60×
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
#include "froid.h"
#include "energie.h"
#include "indicateurs.h"
#include "simulation.h"
#include "materiel.h"
#include "journal.h"
#include "page.h"

WebServer serveur(80);
Preferences memoire;
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
bool ecranPresent = false;

Froid froid;
EntreesFroid entrees;
Batterie batterie;
Glace glace;
Bilan bilan;
Simulation simu;
uint32_t simuS = 6 * 3600;                // la journée simulée commence à 6 h
int acceleration = 60;

MesureDC solaire, reseau, charges;
float tExt = ABSENT, hrPiece = ABSENT, hrExt = ABSENT, tSondes[NB_SONDES];
uint8_t adresses[NB_SONDES][8] = {};
uint32_t compteurPzem = 0;                // dernière valeur du compteur ajoutée au bilan (0 = jamais lu)
bool ntpRecu = false;
uint32_t secondes = 0;
bool silence = false;                     // bouton : buzzer coupé jusqu'à la prochaine alarme

// ================== L'HEURE ==================
bool heureConnue() { return MODE_SIMULATION || time(nullptr) > HEURE_PLAUSIBLE; }
tm maintenantLocal() {
  tm d = {};
  const time_t t = MODE_SIMULATION ? HEURE_PLAUSIBLE + simuS : time(nullptr);
  if (MODE_SIMULATION) gmtime_r(&t, &d);
  else localtime_r(&t, &d);
  return d;
}
bool copierHorloge() {
  time_t t;
  if (!lireHorloge(t)) return false;
  const timeval tv = {t, 0};
  settimeofday(&tv, nullptr);
  return true;
}

// ================== SORTIES (une seule fonction pour chacune) ==================
void commanderCompresseur(bool marche) { digitalWrite(BROCHE_COMPRESSEUR, marche && !MODE_SIMULATION); }
/** Relais NF : au repos, le réseau est autorisé. */
void autoriserReseau(bool autorise) { digitalWrite(BROCHE_RESEAU_INTERDIT, !autorise && !MODE_SIMULATION); }
void commanderPompeVentilateur(bool marche) {
  const bool oui = marche && !MODE_SIMULATION;
  ledcWrite(BROCHE_POMPE, oui ? VITESSE_POMPE * 255 / 100 : 0);
  ledcWrite(BROCHE_VENTILATEUR, oui ? VITESSE_VENTILATEUR * 255 / 100 : 0);
}
/** Chaleur simulée dans la pièce. Coupée si la pièce est trop chaude ou si on ne la mesure plus. */
void commanderResistance() {
  const float maximum = RESISTANCE_VOLTS * RESISTANCE_VOLTS / RESISTANCE_OHMS;
  const bool sure = entrees.tPiece < 45 && !MODE_SIMULATION;
  ledcWrite(BROCHE_RESISTANCE, sure ? (int)(255 * constrain(CHARGE_SIMULEE_W / maximum, 0.0f, 1.0f)) : 0);
}

/** L'ordre compte : pas de compresseur en marche au moment où le réseau devient autorisé. */
void appliquer() {
  if (!froid.compresseur) commanderCompresseur(false);
  autoriserReseau(froid.reseauAutorise);
  if (froid.compresseur) commanderCompresseur(true);
  commanderPompeVentilateur(froid.pompe);
  commanderResistance();
}

// ================== MESURES ==================
void mesurerSimulation() {
  const float heure = (simuS % 86400) / 3600.0f;
  avancerSimulation(simu, froid, heure, 1);
  simuS++;
  entrees = mesurerSimulation(simu, heure, entrees.choix);
  batterie.soc = simu.soc;
  tExt = simu.tExt;
  solaire.watts = simu.pSolaire;
  reseau.watts = simu.pReseau;
  charges.watts = simu.pCharges;
  tSondes[BAC] = simu.tBac;
}

/** Garde la dernière bonne valeur pendant 45 s : une lecture ratée ne met pas la clim en défaut. */
struct Memoire45s {
  float valeur = ABSENT;
  unsigned long ms = 0;
  float suivre(float x) {
    if (present(x)) {
      valeur = x;
      ms = millis();
    } else if (millis() - ms > 45000) {
      valeur = ABSENT;
    }
    return valeur;
  }
};

void mesurerReel(float dureeS) {
  static unsigned long energieMs = 0;
  static Memoire45s mPiece, mExt, mSondes[NB_SONDES];
  const MesureDC s = lireIna226(0x40), r = lireIna226(0x41), c = lireIna226(0x42);
  if (present(s.watts) && present(r.watts) && present(c.watts)) {
    solaire = s;
    reseau = r;
    charges = c;
    energieMs = millis();
  }
  entrees.energieValide = energieMs && millis() - energieMs < 5000;
  if (entrees.energieValide) {
    compterCharge(batterie, solaire.amperes + reseau.amperes - charges.amperes, charges.volts, dureeS);
    entrees.pSolaire = solaire.watts;
    entrees.iReseau = reseau.amperes;
    entrees.tensionBus = charges.volts;
  } else {
    solaire = reseau = charges = MesureDC{};
  }
  entrees.soc = batterie.soc;
  suivrePzem();

  if (secondes % 10 == 9) bus18b20.requestTemperatures();     // prêtes 0,75 s plus tard
  if (secondes % 10 == 0) {
    static const float CORRECTIONS[NB_SONDES] = CORRECTION_SONDES;
    float tp, te;
    lireSht31(0x44, tp, hrPiece);
    lireSht31(0x45, te, hrExt);
    entrees.tPiece = mPiece.suivre(tp + CORRECTION_PIECE);
    tExt = mExt.suivre(te + CORRECTION_EXTERIEUR);
    for (int i = 0; i < NB_SONDES; i++) tSondes[i] = mSondes[i].suivre(lireSonde(adresses[i]) + CORRECTIONS[i]);
    entrees.tBac = tSondes[BAC];
    entrees.tBatterie = tSondes[BATTERIE];
    entrees.tBoitier = tSondes[BOITIER];
  }
  entrees.heure = heureConnue() ? maintenantLocal().tm_hour : -1;
}

// ================== ALARMES ==================
String texteAlarmes() {
  String a;
  const auto ajouter = [&a](const char* t) { a += (a.isEmpty() ? "" : ". ") + String(t); };
  if (froid.defaut != Defaut::Aucun) ajouter(nomDefaut(froid.defaut));
  if (reseauColle(froid)) ajouter("le réseau fournit du courant alors qu'il est interdit (relais collé ?)");
  if (entrees.tBatterie > 45) ajouter("batterie au-dessus de 45 °C : couper les panneaux au disjoncteur");
  if (!MODE_SIMULATION && !pzemPresent()) ajouter("compteur PZEM absent : les kWh achetés ne sont pas comptés");
  if (!present(tExt)) ajouter("capteur extérieur absent");
  return a;
}

void suivreAlarmes() {
  if (secondes < 15) return;              // les sondes répondent après une dizaine de secondes
  static String avant;
  const String a = texteAlarmes();
  if (a != avant && !a.isEmpty()) {
    bilan.alarmes++;
    silence = false;
    Serial.println("!!! " + a);
  }
  avant = a;
  const bool sonner = !a.isEmpty() && !silence && !MODE_SIMULATION;
  digitalWrite(BROCHE_BUZZER, sonner && secondes % 10 == 0);   // un bip par 10 s
}

// ================== BILAN ==================
const char* nomChoix() {
  return entrees.choix == Choix::Reference ? "reference" : entrees.choix == Choix::Arret ? "arret" : "auto";
}

void verifierJour() {
  if (!heureConnue()) return;
  const tm d = maintenantLocal();
  const uint32_t date = (d.tm_year + 1900) * 10000u + (d.tm_mon + 1) * 100 + d.tm_mday;
  if (bilan.date == date) return;
  if (bilan.date != 0) {
    if (!MODE_SIMULATION) {
      ecrireBilan(bilan, nomChoix());
      effacerVieuxJournaux();
    }
    Serial.printf("Bilan %lu : charges %.0f Wh, réseau %.0f Wh, part solaire %.0f %%, confort %.0f %%, glace estimée %.1f kg\n",
                  (unsigned long)bilan.date, bilan.chargesWh, bilan.reseauWh, partSolaire(bilan),
                  pourcent(bilan.confortS, bilan.confortPossibleS), bilan.glaceMaxKg);
    bilan = Bilan{};
  }
  bilan.date = date;
}

/** kWh achetés depuis la dernière lecture ; compte aussi ce qui est passé pendant un redémarrage. */
void compterAchats() {
  uint32_t wh = 0;
  if (MODE_SIMULATION) wh = 1 + (uint32_t)simu.reseau230Wh;    // + 1 : 0 veut dire « jamais lu »
  else if (pzemPresent()) wh = pzem.wh;
  else return;
  if (compteurPzem && wh > compteurPzem) bilan.acheteWh += wh - compteurPzem;
  compteurPzem = wh;
}

void sauver() {
  if (MODE_SIMULATION) return;
  memoire.putBytes("bilan", &bilan, sizeof(bilan));
  memoire.putFloat("soc", batterie.soc);
  memoire.putFloat("glace", glace.kg);
  memoire.putUInt("pzem", compteurPzem);
}

void noter() {
  if (MODE_SIMULATION || !heureConnue()) return;
  const tm d = maintenantLocal();
  char chemin[24], heure[8];
  strftime(chemin, sizeof(chemin), "/%Y-%m-%d.csv", &d);
  strftime(heure, sizeof(heure), "%H:%M", &d);
  String l = heure;
  l += caseCsv((int)froid.mode, 0) + caseCsv(froid.compresseur, 0) + caseCsv(froid.pompe, 0) + caseCsv(froid.reseauAutorise, 0);
  l += caseCsv(entrees.tPiece, 1) + caseCsv(tExt, 1);
  for (float t : tSondes) l += caseCsv(t, 1);
  l += caseCsv(solaire.watts, 0) + caseCsv(reseau.watts, 1) + caseCsv(charges.watts, 1) + caseCsv(charges.volts, 2);
  l += caseCsv(batterie.soc, 0) + caseCsv(bilan.acheteWh, 0) + caseCsv(glace.kg, 2);
  ajouterLigne(chemin, "heure;mode;compresseur;pompe;reseau_autorise;T_piece;T_ext;T_bac;T_aller;T_retour;T_batterie;T_boitier;"
                       "solaire_W;reseau_W;charges_W;bus_V;batterie_pct;achete_Wh;glace_estimee_kg", l);
}

// ================== UNE SECONDE ==================
void uneSeconde(float dureeS) {
  secondes++;
  if (MODE_SIMULATION) mesurerSimulation();
  else mesurerReel(dureeS);

  const Mode modeAvant = froid.mode;
  const bool marcheAvant = froid.compresseur;
  etapeFroid(froid, entrees);
  appliquer();
  if (froid.mode != modeAvant) {
    const tm d = maintenantLocal();
    Serial.printf("%02d:%02d  %s  (pièce %.1f °C, bac %.1f °C, batterie %.0f %%)\n", d.tm_hour, d.tm_min, nomMode(froid.mode),
                  entrees.tPiece, entrees.tBac, batterie.soc);
  }

  // Le compresseur n'a pas son propre wattmètre : charges − électronique − pompe et ventilateur.
  const float pCompresseur = froid.compresseur && present(charges.watts) ? max(0.0f, charges.watts - 1.5f - (froid.pompe ? 7 : 0)) : 0;
  const float chaleur = froid.pompe && present(tExt) ? UA_PIECE * (tExt - entrees.tPiece) + CHARGE_SIMULEE_W + 2 + 8 : 0;
  estimerGlace(glace, entrees.tBac, tExt, pCompresseur, chaleur, dureeS);

  Instant i;
  i.heure = entrees.heure;
  i.pSolaire = solaire.watts;
  i.pReseau = reseau.watts;
  i.pCharges = charges.watts;
  i.tPiece = entrees.tPiece;
  i.tExt = tExt;
  i.soc = batterie.soc;
  i.glaceKg = glace.kg;
  i.compresseur = froid.compresseur;
  i.demarrage = froid.compresseur && !marcheAvant;
  ajouterInstant(bilan, i, dureeS);
  suivreAlarmes();

  if (secondes % 60 == 0) {
    if (!MODE_SIMULATION) {
      if (ntpRecu) {
        ntpRecu = false;
        ecrireHorloge(time(nullptr));
      } else if (secondes % 3600 == 0) {
        copierHorloge();                  // l'ESP32 dérive, le DS3231 presque pas
      }
    }
    compterAchats();
    verifierJour();
  }
  if (secondes % 120 == 0) noter();
  if (secondes % 600 == 0) sauver();
}

// ================== ÉCRAN, BOUTON, CLAVIER ==================
void afficherEcran() {
  if (!ecranPresent) return;
  static const char* const NOMS[] = {"Nuit", "Charge solaire", "Pre-refroidissement", "Glace du soir", "Appoint reseau", "Reference", "DEFAUT", "Arret"};
  ecran.clearDisplay();                   // la police de l'écran n'a pas d'accents
  ecran.setTextColor(SSD1306_WHITE);
  ecran.setCursor(0, 0);
  ecran.setTextSize(2);
  if (present(entrees.tPiece)) ecran.printf("%.1f C\n", entrees.tPiece);
  else ecran.println("Piece ?");
  ecran.setTextSize(1);
  ecran.setCursor(0, 20);
  ecran.println(NOMS[(int)froid.mode]);
  ecran.printf("Bac %.1f C  Bat %.0f%%\n", entrees.tBac, batterie.soc);
  ecran.printf("Sol %.0fW Res %.0fW\n", solaire.watts, reseau.watts);
  if (bilan.chargesWh > 1) ecran.printf("Part solaire %.0f%%\n", partSolaire(bilan));
  if (MODE_SIMULATION) ecran.println("(simulation)");
  ecran.display();
}

void listerSondes() {
  const int nb = bus18b20.getDeviceCount();
  Serial.printf("%d sonde(s). Chauffe-en une avec la main pour la reconnaître.\n", nb);
  for (int i = 0; i < nb; i++) {
    DeviceAddress a;
    if (!bus18b20.getAddress(a, i)) continue;
    Serial.printf("  n° %d  %.1f °C", i + 1, bus18b20.getTempC(a));
    for (int k = 0; k < NB_SONDES; k++) if (memcmp(a, adresses[k], 8) == 0) Serial.printf("  position %d (%s)", k + 1, NOM_SONDE[k]);
    Serial.println();
  }
  Serial.println("Positions : 1=bac 2=aller 3=retour 4=batterie 5=boitier");
}

void executer(const char* ligne) {
  const char c = ligne[0];
  int n = 0, p = 0;
  if (c == 'i') {
    Serial.printf("Pièce %.1f °C %.0f %% | dehors %.1f °C %.0f %%", entrees.tPiece, hrPiece, tExt, hrExt);
    for (int k = 0; k < NB_SONDES; k++) Serial.printf(" | %s %.1f", NOM_SONDE[k], tSondes[k]);
    Serial.printf("\nSolaire %.2f A %.1f W | réseau %.2f A %.1f W | charges %.2f A %.1f W | bus %.2f V | batterie %.0f %%\n",
                  solaire.amperes, solaire.watts, reseau.amperes, reseau.watts, charges.amperes, charges.watts, charges.volts, batterie.soc);
    Serial.printf("PZEM %s : %.1f V, %.1f W, compteur %lu Wh | « nan » = pas mesuré\n", pzemPresent() ? "ok" : "ABSENT", pzem.volts,
                  pzem.watts, (unsigned long)pzem.wh);
  } else if (c == 'l' && !MODE_SIMULATION) {
    listerSondes();
  } else if (c == 'p' && !MODE_SIMULATION) {
    DeviceAddress a;
    if (sscanf(ligne + 1, "%d %d", &n, &p) != 2 || n < 1 || p < 1 || p > NB_SONDES || !bus18b20.getAddress(a, n - 1)) {
      Serial.println("Exemple : p 3 1 (sonde n° 3 de la liste l, position 1)");
      return;
    }
    for (auto& s : adresses) if (memcmp(s, a, 8) == 0) memset(s, 0, 8);   // une sonde = une seule position
    memcpy(adresses[p - 1], a, 8);
    memoire.putBytes("sondes", adresses, sizeof(adresses));
    Serial.printf("Sonde %d : %s\n", n, NOM_SONDE[p - 1]);
  } else if (MODE_SIMULATION && strchr("ndr+", c)) {
    if (c == 'n') simu.nuage = !simu.nuage;
    if (c == 'd') simu.capteurPieceAbsent = !simu.capteurPieceAbsent;
    if (c == 'r') simu.relaisColle = !simu.relaisColle;
    if (c == '+') acceleration = acceleration == 60 ? 1 : 60;
    Serial.printf("nuages %d, capteur débranché %d, relais collé %d, vitesse %d×\n", simu.nuage, simu.capteurPieceAbsent, simu.relaisColle, acceleration);
  } else {
    Serial.println("Commandes : i, l, p 3 1. En simulation : i, n, d, r, +");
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
/** "nom":valeur, ou null si la mesure est absente (« nan » n'existe pas en JSON). */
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
  String j = "{";
  j.reserve(900);
  j += champ("simulation", MODE_SIMULATION, 0) + champ("piece", entrees.tPiece, 1) + champ("ext", tExt, 1) + champ("bac", entrees.tBac, 1);
  j += champ("comp", froid.compresseur, 0) + champ("pompe", froid.pompe, 0) + champ("reseau", froid.reseauAutorise, 0);
  j += champ("ps", solaire.watts, 0) + champ("pr", reseau.watts, 1) + champ("pc", charges.watts, 1) + champ("soc", batterie.soc, 0);
  j += champ("glace", glace.kg, 2) + champ("part", partSolaire(bilan), 1) + champ("achete", bilan.acheteWh / 1000.0, 3);
  j += champ("pzem", MODE_SIMULATION || pzemPresent(), 0) + champ("charges", bilan.chargesWh, 0) + champ("compH", bilan.compresseurS / 3600.0, 2);
  j += champ("confort", pourcent(bilan.confortS, bilan.confortPossibleS), 0) + champ("choix", (int)entrees.choix, 0);
  j += String("\"mode\":\"") + nomMode(froid.mode) + "\",\"alarmes\":\"" + texteAlarmes() + "\",";
  j += String("\"date\":\"") + date + "\",\"heure\":\"" + heure + "\"}";
  serveur.send(200, "application/json; charset=utf-8", j);
}

void traiterCommande() {
  if (!commandeAutorisee(serveur)) return;
  const String action = serveur.arg("action"), valeur = serveur.arg("valeur");
  if (action == "choix" && valeur.length() == 1 && valeur[0] >= '0' && valeur[0] <= '2') {
    entrees.choix = (Choix)(valeur[0] - '0');
    if (!MODE_SIMULATION) memoire.putUChar("choix", (uint8_t)entrees.choix);
  } else if (action == "heure" && !MODE_SIMULATION) {
    const long long t = strtoll(valeur.c_str(), nullptr, 10);
    if (t < HEURE_PLAUSIBLE || t > 4102444800LL) {
      serveur.send(400, "text/plain; charset=utf-8", "Heure incorrecte.");
      return;
    }
    ecrireHorloge(t);
    const timeval tv = {(time_t)t, 0};
    settimeofday(&tv, nullptr);
  } else {
    serveur.send(400, "text/plain; charset=utf-8", "Commande inconnue.");
    return;
  }
  serveur.send(200, "text/plain", "ok");
}

void taches();

/** Envoie un fichier par morceaux, en continuant à piloter la clim pendant le téléchargement. */
void envoyerFichier(const String& chemin) {
  File f;
  if (!MODE_SIMULATION && LittleFS.exists(chemin)) f = LittleFS.open(chemin, "r");
  if (!f) {
    serveur.send(404, "text/plain; charset=utf-8", "Pas encore de mesures.");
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
  if (MDNS.begin("clim")) MDNS.addService("http", "tcp", 80);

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
  pinMode(BROCHE_COMPRESSEUR, OUTPUT);    // d'abord : tout arrêté, réseau autorisé
  pinMode(BROCHE_RESEAU_INTERDIT, OUTPUT);
  commanderCompresseur(false);
  autoriserReseau(true);
  ledcAttach(BROCHE_POMPE, 1000, 8);
  ledcAttach(BROCHE_VENTILATEUR, 1000, 8);
  ledcAttach(BROCHE_RESISTANCE, 1000, 8);
  commanderPompeVentilateur(false);
  ledcWrite(BROCHE_RESISTANCE, 0);
  pinMode(BROCHE_BUZZER, OUTPUT);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  for (float& t : tSondes) t = ABSENT;

  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Clim solaire (SIMULATION, aucune sortie commandée)" : "Clim solaire");
  setenv("TZ", "<+03>-3", 1);
  tzset();
  Wire.begin(21, 22);
  Wire.setTimeOut(50);
  Wire.beginTransmission(0x3C);
  ecranPresent = Wire.endTransmission() == 0 && ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);

  if (!MODE_SIMULATION) {
    Serial2.begin(9600, SERIAL_8N1, BROCHE_PZEM_RX, BROCHE_PZEM_TX);
    bus18b20.begin();
    bus18b20.setWaitForConversion(false);
    if (!copierHorloge()) Serial.println("Horloge absente ou pas réglée : règle l'heure depuis la page.");
    if (!LittleFS.begin(true)) Serial.println("Mémoire des journaux inutilisable");
    memoire.begin("clim");
    // Compteur de démarrages : l'essai E7 vérifie que la bascule vers le réseau ne redémarre pas l'ESP32.
    const uint32_t demarrages = memoire.getUInt("demarrages", 0) + 1;
    memoire.putUInt("demarrages", demarrages);
    Serial.printf("Démarrage n° %lu\n", (unsigned long)demarrages);
    entrees.choix = (Choix)min<uint8_t>(memoire.getUChar("choix", 0), 2);
    batterie.soc = memoire.getFloat("soc", 50);
    glace.kg = memoire.getFloat("glace", 0);
    compteurPzem = memoire.getUInt("pzem", 0);
    if (memoire.getBytesLength("sondes") == sizeof(adresses)) memoire.getBytes("sondes", adresses, sizeof(adresses));
    if (memoire.getBytesLength("bilan") == sizeof(bilan)) memoire.getBytes("bilan", &bilan, sizeof(bilan));
  }
  preparerReseau();

  // Chien de garde : si la boucle se bloque 15 s, l'ESP32 redémarre (compresseur arrêté, réseau autorisé).
  const esp_task_wdt_config_t garde = {.timeout_ms = 15000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void taches() {
  static unsigned long derniereSeconde = millis(), dernierEcran = 0;
  const unsigned long m = millis();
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
  if (digitalRead(BROCHE_BOUTON) == LOW) silence = true;
}

void loop() {
  serveur.handleClient();
  taches();
  lireClavier();
  delay(2);
}
