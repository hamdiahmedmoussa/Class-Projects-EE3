/*
  COUPURE INTELLIGENTE DE CLIMATISEUR · ESP32 + infrarouge + radar de présence + DHT22

  Le boîtier parle à la clim EN INFRAROUGE, comme sa télécommande : aucun fil 220 V.
  Il écoute aussi la vraie télécommande, pour toujours savoir si la clim est allumée et à combien.

  Chaque seconde, il applique les règles de regles.h :
    pièce vide depuis 15 min → éteindre ; trop froid → remonter à 24 °C ;
    pièce encore très chaude après 45 min → alerte.
  Et celles de salle.h : arrêt à heure fixe avec un préavis de 10 min, bouton « prolonger » (30 min de plus),
  cumul par mois en heures, kWh et francs, gardé en mémoire.
  MODE OBSERVATION : le boîtier note tout mais n'éteint rien (semaine de référence, essai T11).

  Bibliothèques (Outils → Gérer les bibliothèques) : « IRremoteESP8266 », « DHT sensor library » (Adafruit).
  Avant de téléverser : copie config.exemple.h en config.h et remplis-le (voir README).
  ⚠️ Outils → Partition Scheme → « Minimal SPIFFS (1.9MB APP with OTA) » : trop gros pour le réglage par défaut.
*/
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <time.h>
#include <stdarg.h>
#include <IRremoteESP8266.h>
#include <IRac.h>
#include <IRrecv.h>
#include <IRutils.h>
#include <DHT.h>
#include "config.h"
#include "securite.h"
#include "regles.h"
#include "salle.h"
#include "page.h"

// En simulation, une « minute » dure une seconde : on voit les règles agir sans attendre.
const unsigned long UNITE_MS = MODE_SIMULATION ? 1000UL : 60000UL;

IRac emetteur(BROCHE_IR_LED);
IRrecv recepteur(BROCHE_IR_RECEPTEUR, 1024, 50, true);
decode_results signalRecu;
DHT dht(BROCHE_DHT, DHT22);
WebServer serveur(80);

// Début = fin : pas de plage protégée.
const int NUIT_DEBUT = PLAGE_PROTEGEE_ACTIVE ? NUIT_DEBUT_H * 60 : 0, NUIT_FIN = PLAGE_PROTEGEE_ACTIVE ? NUIT_FIN_H * 60 : 0;
const Reglages REGLES{DELAI_SANS_PRESENCE_MIN, NUIT_DEBUT, NUIT_FIN, CONSIGNE_MIN,
                      SEUIL_SURCHAUFFE_C, DELAI_SURCHAUFFE_MIN};

// --- Ce que l'on sait de la clim ---
stdAc::state_t clim;            // état connu (allumée ? consigne ? mode ?)
unsigned long allumageMs = 0;   // quand elle a été allumée
bool ecoApplique = false;       // consigne déjà remontée depuis cet allumage
bool alerte = false;

// --- La pièce ---
bool presence = true;
unsigned long dernierePresenceMs = 0;
float temperature = NAN, humidite = NAN;

// --- La salle : réglages et cumuls gardés en mémoire (changer VERSION si la structure change) ---
const uint32_t VERSION = 1;
struct Memoire {
  uint32_t version = VERSION;
  char salle[TAILLE_SALLE] = NOM_SALLE;
  int arretMin = ARRET_H < 0 ? -1 : ARRET_H * 60;
  bool observation = MODE_OBSERVATION;
  Cumuls cumuls;
};
Memoire memoire;
Preferences flash;
Arret arret;
Evite evite;                       // extinction automatique en cours : temps évité
uint32_t eviteJourS = 0;
int jourEnCours = -1;
bool observationNotee = false;     // en observation : une seule ligne par salle vide

ReglagesArret reglagesArret() { return {memoire.arretMin, PREAVIS_MIN, PROLONGER_MIN}; }
void sauvegarder() {
  if (!MODE_SIMULATION && flash.putBytes("salle", &memoire, sizeof(memoire)) != sizeof(memoire)) Serial.println("!!! Sauvegarde impossible.");
}

// --- Le journal : les 12 derniers événements, affichés sur le téléphone ---
struct Evenement {
  time_t heure;          // heure exacte (0 si inconnue)
  unsigned long depuisS; // secondes depuis le démarrage
  char texte[96];
};
const int TAILLE_JOURNAL = 12;
Evenement journal[TAILLE_JOURNAL];
int nbEvenements = 0, prochainEvenement = 0;

bool heureConnue() { return time(nullptr) > 1700000000; }

/** Ajoute une ligne au journal (et l'écrit dans le Moniteur série). Pas de guillemets dans les textes. */
void noter(const char* format, ...) {
  Evenement& e = journal[prochainEvenement];
  va_list args;
  va_start(args, format);
  vsnprintf(e.texte, sizeof(e.texte), format, args);
  va_end(args);
  e.heure = heureConnue() ? time(nullptr) : 0;
  e.depuisS = millis() / 1000;
  prochainEvenement = (prochainEvenement + 1) % TAILLE_JOURNAL;
  if (nbEvenements < TAILLE_JOURNAL) nbEvenements++;
  Serial.println(e.texte);
}

/** Met à jour ce que l'on sait de la clim (après un envoi, ou en écoutant la télécommande). */
void changerEtat(const stdAc::state_t& nouvel) {
  const unsigned long maintenant = millis();
  if (nouvel.power && !clim.power) {
    allumageMs = maintenant;
    ecoApplique = false;
    alerte = false;
    evite = Evite{};  // rallumée : le temps évité s'arrête là
  }
  clim = nouvel;
}

/** Envoie un nouvel état à la clim par infrarouge, puis le retient. */
void envoyer(const stdAc::state_t& nouvel) {
  if (!MODE_SIMULATION) emetteur.sendAc(nouvel, &clim);
  changerEtat(nouvel);
}

stdAc::state_t eteinte() {
  stdAc::state_t e = clim;
  e.power = false;
  return e;
}

stdAc::state_t allumeeA(float degres) {
  stdAc::state_t e = clim;
  e.power = true;
  e.mode = stdAc::opmode_t::kCool;
  e.degrees = degres;
  return e;
}

/** La vraie télécommande a été utilisée : on lit son message pour connaître le nouvel état. */
void ecouterTelecommande() {
  if (!recepteur.decode(&signalRecu)) return;
  const decode_type_t protocole = signalRecu.decode_type;
  if (IRac::isProtocolSupported(protocole)) {
    stdAc::state_t lu;
    if (IRAcUtils::decodeToState(&signalRecu, &lu, &clim)) {
      const bool etaitAllumee = clim.power;
      changerEtat(lu);
      if (lu.power && !etaitAllumee) noter("Télécommande : allumée à %.0f °C", lu.degrees);
      else if (!lu.power && etaitAllumee) noter("Télécommande : éteinte");
      else if (lu.power) noter("Télécommande : réglée sur %.0f °C", lu.degrees);
    }
  }
  // Utile à la première installation : le nom du protocole à mettre dans config.h.
  Serial.print("Signal infrarouge reçu, protocole : ");
  Serial.println(typeToString(protocole));
  recepteur.resume();
}

void lirePresence() {
  if (MODE_SIMULATION) {
    // Quelqu'un est là 50 s sur 180 ; en revenant, il rallume la clim (trop froid, pour voir le mode éco).
    presence = (millis() / 1000) % 180 < 50;
    if (presence && !clim.power && evite.actif) {
      changerEtat(allumeeA(20));
      noter("Télécommande : allumée à 20 °C (simulation)");
    }
  } else {
    presence = digitalRead(BROCHE_PRESENCE) == HIGH;
  }
  if (presence) dernierePresenceMs = millis();
}

void lireTemperature() {
  if (MODE_SIMULATION) {
    const float minutesAllumee = clim.power ? (millis() - allumageMs) / (float)UNITE_MS : 0;
    temperature = clim.power ? fmaxf(clim.degrees + 1, 31 - minutesAllumee * 0.3f) : 31;
    humidite = 60;
    return;
  }
  temperature = dht.readTemperature();
  humidite = dht.readHumidity();
}

/** Change à minuit ; -1 si l'heure est inconnue. */
int numeroJour() {
  if (MODE_SIMULATION) return (15 * 60 + millis() / UNITE_MS) / 1440;
  return heureConnue() ? (int)((time(nullptr) + DECALAGE_UTC_S) / 86400) : -1;
}
int heureEnMinutes() {
  if (MODE_SIMULATION) return (15 * 60 + millis() / UNITE_MS) % 1440;   // la simulation commence à 15 h
  if (!heureConnue()) return -1;
  struct tm t;
  time_t maintenant = time(nullptr);
  localtime_r(&maintenant, &t);
  return t.tm_hour * 60 + t.tm_min;
}

// ---------- Bouton et buzzer ----------
unsigned long bipJusque = 0;
void biper(unsigned long ms) { bipJusque = millis() + ms; }

/** Pendant un préavis : 30 min de plus. Sinon, si la salle est vide : l'attente repart de zéro. */
bool prolonger(const char* qui) {
  if (prolongerArret(arret, reglagesArret(), heureEnMinutes())) {
    memoire.cumuls.liste[0].prolongations++;
    const int h = memoire.arretMin + arret.report;
    noter("Prolongé (%s) : arrêt à %d h %02d", qui, h / 60, h % 60);
  } else if (clim.power && !presence) {
    dernierePresenceMs = millis();
    noter("Prolongé (%s) : l'attente de %d min recommence", qui, DELAI_SANS_PRESENCE_MIN);
  } else {
    return false;
  }
  biper(80);
  return true;
}
void lireBouton() {
  static unsigned long changement = 0;
  static bool avant = false;
  const bool appuye = digitalRead(BROCHE_BOUTON) == LOW;
  if (appuye == avant || millis() - changement < 50) return;
  changement = millis();
  avant = appuye;
  if (appuye) prolonger("bouton");
}

/** Extinction décidée par le boîtier. En observation, on note seulement ce qui se serait passé. */
void eteindreAuto(bool programmee, const char* raison) {
  if (memoire.observation) {
    if (!observationNotee || programmee) noter("Observation : aurait éteint (%s)", raison);
    observationNotee = true;
    return;
  }
  envoyer(eteinte());
  evite = Evite{};
  evite.actif = true;
  Mois& m = memoire.cumuls.liste[0];
  (programmee ? m.arrets : m.extinctions)++;
  noter("Éteinte automatiquement : %s", raison);
}

void appliquerRegles(float dureeS) {
  const unsigned long maintenant = millis();
  Situation s;
  s.climAllumee = clim.power;
  s.consigne = (int)clim.degrees;
  s.presence = presence;
  s.minutesSansPresence = presence ? 0 : (maintenant - dernierePresenceMs) / UNITE_MS;
  s.minutesDepuisAllumage = (maintenant - allumageMs) / UNITE_MS;
  s.heureMin = heureEnMinutes();
  s.temperaturePiece = temperature;
  s.ecoDejaApplique = ecoApplique;
  if (presence || !clim.power) observationNotee = false;

  // 1. L'arrêt à heure fixe.
  const EvenementArret e = etapeArret(arret, reglagesArret(), numeroJour(), s.heureMin, clim.power, dureeS);
  if (e == EvenementArret::DebutPreavis) {
    noter(memoire.observation ? "Observation : préavis de %d min" : "Arrêt programmé dans %d min : appuyer sur Prolonger pour garder la clim", PREAVIS_MIN);
    if (!memoire.observation) biper(1500);
  } else if (e == EvenementArret::Eteindre) {
    eteindreAuto(true, "arrêt programmé");
    return;
  }
  if (arret.preavis && !memoire.observation && minutesAvantArret(arret, reglagesArret(), s.heureMin) <= 1 && millis() / 1000 % 10 == 0) biper(200);

  // 2. Les règles de présence et de température.
  const Decision d = decider(s, REGLES);
  if (d.action == Action::Eteindre) {
    char raison[48];
    snprintf(raison, sizeof(raison), "personne depuis %d min", s.minutesSansPresence);
    eteindreAuto(false, raison);
  } else if (d.action == Action::RemonterConsigne) {
    if (!memoire.observation) envoyer(allumeeA(CONSIGNE_MIN));
    ecoApplique = true;
    noter(memoire.observation ? "Observation : aurait remonté de %d à %d °C" : "Mode éco : consigne remontée de %d à %d °C", s.consigne, CONSIGNE_MIN);
  }
  if (d.alerteSurchauffe && !alerte) {
    noter("Alerte : encore %.0f °C après %d min de clim", temperature, s.minutesDepuisAllumage);
  }
  alerte = d.alerteSurchauffe;
}

/** Les heures du jour et du mois. Sans heure connue, le mois en cours continue. */
void compter(uint32_t dureeS) {
  const int jour = numeroJour();
  if (jour >= 0 && jour != jourEnCours) {
    if (jourEnCours != -1) eviteJourS = 0;
    jourEnCours = jour;
  }
  if (!MODE_SIMULATION && heureConnue()) {
    struct tm t;
    const time_t maintenant = time(nullptr);
    localtime_r(&maintenant, &t);
    if (suivreMois(memoire.cumuls, t.tm_year + 1900, t.tm_mon + 1)) sauvegarder();
  }
  const uint32_t evitees = compterEvite(evite, dureeS);
  eviteJourS += evitees;
  ajouterTemps(memoire.cumuls.liste[0], clim.power, presence, evitees, dureeS);
}

// ---------- Le serveur web ----------

String nombreOuNull(float v) { return isnan(v) ? String("null") : String(v, 1); }

void envoyerEtat() {
  const unsigned long maintenant = millis();
  const int h = heureEnMinutes();
  String json;
  json.reserve(3200);
  json += "{\"allumee\":" + String(clim.power ? "true" : "false");
  json += ",\"consigne\":" + String(clim.degrees, 0);
  json += ",\"temperature\":" + nombreOuNull(temperature);
  json += ",\"humidite\":" + nombreOuNull(humidite);
  json += ",\"presence\":" + String(presence ? "true" : "false");
  json += ",\"sansPresence\":" + String(presence ? 0UL : (maintenant - dernierePresenceMs) / UNITE_MS);
  json += ",\"delai\":" + String(DELAI_SANS_PRESENCE_MIN);
  json += ",\"nuit\":" + String(estLaNuit(h, NUIT_DEBUT, NUIT_FIN) ? "true" : "false");
  json += ",\"nuitDebut\":" + String(NUIT_DEBUT / 60) + ",\"nuitFin\":" + String(NUIT_FIN / 60);
  json += ",\"salle\":\"" + String(memoire.salle) + "\",\"arret\":" + memoire.arretMin + ",\"report\":" + arret.report;
  json += ",\"avantArret\":" + String(minutesAvantArret(arret, reglagesArret(), h)) + ",\"prolonger\":" + PROLONGER_MIN;
  json += ",\"observation\":" + String(memoire.observation ? "true" : "false");
  json += ",\"prix\":" + String(PRIX_KWH_FDJ, 1) + ",\"taux\":" + String(TAUX_COMPRESSEUR, 2) + ",\"mois\":[";
  for (int i = 0; i < NB_MOIS; i++) {
    const Mois& m = memoire.cumuls.liste[i];
    if (i && !m.annee) break;
    char x[176];
    snprintf(x, sizeof(x), "%s{\"a\":%d,\"m\":%d,\"allumee\":%lu,\"vide\":%lu,\"evite\":%lu,\"extinctions\":%u,\"arrets\":%u,\"prolongations\":%u}", i ? "," : "", m.annee,
             m.mois, (unsigned long)m.allumeeS, (unsigned long)m.videS, (unsigned long)m.eviteS, m.extinctions, m.arrets, m.prolongations);
    json += x;
  }
  json += "]";
  json += ",\"eco\":" + String(CONSIGNE_MIN);
  json += ",\"allumage\":" + String(CONSIGNE_ALLUMAGE);
  json += ",\"alerte\":" + String(alerte ? "true" : "false");
  json += ",\"evite\":" + String((unsigned long)eviteJourS);
  json += ",\"puissanceClim\":" + String(PUISSANCE_CLIM_W);
  json += ",\"heure\":" + String(heureConnue() ? (unsigned long)time(nullptr) : 0UL);
  json += ",\"depuis\":" + String(maintenant / 1000);
  json += ",\"simulation\":" + String(MODE_SIMULATION ? "true" : "false");
  json += ",\"journal\":[";
  for (int i = 0; i < nbEvenements; i++) {  // du plus récent au plus ancien
    const Evenement& e = journal[(prochainEvenement - 1 - i + TAILLE_JOURNAL) % TAILLE_JOURNAL];
    if (i) json += ",";
    json += "{\"h\":" + String((unsigned long)e.heure) + ",\"d\":" + String(e.depuisS) + ",\"t\":\"" + e.texte + "\"}";
  }
  json += "]}";
  serveur.send(200, "application/json", json);
}

void recevoirCommande() {
  const String action = serveur.arg("action");
  if (action == "eteindre") {
    envoyer(eteinte());
    evite = Evite{};  // éteinte volontairement : ce n'est pas du temps « évité » par le boîtier
    noter("Éteinte depuis le téléphone");
  } else if (action == "allumer") {
    envoyer(allumeeA(CONSIGNE_ALLUMAGE));
    noter("Allumée depuis le téléphone à %d °C", CONSIGNE_ALLUMAGE);
  } else if (action == "prolonger") {
    if (!prolonger("téléphone")) {
      serveur.send(409, "text/plain; charset=utf-8", "Rien à prolonger pour l'instant.");
      return;
    }
  } else {
    serveur.send(400, "text/plain", "action inconnue");
    return;
  }
  serveur.send(204);
}

void recevoirReglages() {
  const int a = serveur.arg("arret").toInt();
  if (!serveur.hasArg("arret") || a < -1 || a > 1430) {
    serveur.send(400, "text/plain; charset=utf-8", "Heure d'arrêt impossible.");
    return;
  }
  if (a != memoire.arretMin) arret = Arret{};              // nouvelle heure : on oublie les reports d'aujourd'hui
  memoire.arretMin = a;
  const bool observation = serveur.arg("observation") == "1";
  if (observation != memoire.observation) noter(observation ? "Mode observation : rien ne sera éteint" : "Mode actif");
  memoire.observation = observation;
  char nom[TAILLE_SALLE];
  nettoyerSalle(serveur.arg("salle").c_str(), nom);
  if (nom[0]) memcpy(memoire.salle, nom, sizeof(nom));
  sauvegarder();
  serveur.send(204);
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
    configTime(DECALAGE_UTC_S, 0, "pool.ntp.org");
    Serial.print("Connecté. Ouvre sur ton téléphone : http://");
    Serial.println(WiFi.localIP());
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(RESEAU_BOITIER_NOM, RESEAU_BOITIER_MOT_DE_PASSE);
    Serial.print("Wi-Fi introuvable. Connecte-toi au réseau « " RESEAU_BOITIER_NOM " », puis ouvre http://");
    Serial.println(WiFi.softAPIP());
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(MODE_SIMULATION ? "Coupure clim (MODE SIMULATION : 1 minute = 1 seconde, il est 15 h, rien n'est enregistré)" : "Coupure clim");

  pinMode(BROCHE_BUZZER, OUTPUT);
  digitalWrite(BROCHE_BUZZER, LOW);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  if (!MODE_SIMULATION) {
    flash.begin("coupure");
    Memoire lue;
    if (flash.getBytesLength("salle") == sizeof(lue) && flash.getBytes("salle", &lue, sizeof(lue)) == sizeof(lue) && lue.version == VERSION) memoire = lue;
  }

  // État de départ : la marque de la clim, en mode froid.
  clim.protocol = strToDecodeType(PROTOCOLE_CLIM);
  clim.mode = stdAc::opmode_t::kCool;
  clim.celsius = true;
  clim.degrees = CONSIGNE_ALLUMAGE;
  clim.fanspeed = stdAc::fanspeed_t::kAuto;
  clim.power = false;
  if (!IRac::isProtocolSupported(clim.protocol)) {
    Serial.println("Protocole de clim inconnu : vérifie PROTOCOLE_CLIM dans config.h (étape B du README).");
  }

  if (MODE_SIMULATION) {
    changerEtat(allumeeA(18));  // la clim simulée démarre allumée, réglée trop froid
  } else {
    pinMode(BROCHE_PRESENCE, INPUT_PULLUP);                // radar débranché = « quelqu'un » : jamais de coupure devant des étudiants
    dht.begin();
    recepteur.enableIRIn();
  }
  dernierePresenceMs = millis();

  connecterWifi();
  serveur.on("/", []() { if (autorise(serveur)) serveur.send_P(200, "text/html; charset=utf-8", PAGE_CLIM); });
  serveur.on("/etat", []() { if (autorise(serveur)) envoyerEtat(); });
  serveur.on("/commande", HTTP_POST, []() { if (commandeAutorisee(serveur)) recevoirCommande(); });
  serveur.on("/reglages", HTTP_POST, []() { if (commandeAutorisee(serveur)) recevoirReglages(); });
  const char* enTetes[] = {EN_TETE_COMMANDE};
  serveur.collectHeaders(enTetes, 1);  // pour pouvoir lire l'en-tête X-Tableau
  serveur.begin();
  noter("Boîtier démarré");
}

unsigned long derniereSeconde = 0, derniereTemperature = 0, derniereSauvegarde = 0;

void loop() {
  serveur.handleClient();
  if (!MODE_SIMULATION) ecouterTelecommande();

  const unsigned long maintenant = millis();
  if (maintenant - derniereTemperature >= 5000 || derniereTemperature == 0) {
    derniereTemperature = maintenant;
    lireTemperature();
  }
  if (maintenant - derniereSeconde >= 1000) {
    static unsigned long resteMs = 0;                      // aucune milliseconde perdue dans les cumuls
    resteMs += derniereSeconde ? maintenant - derniereSeconde : 0;
    derniereSeconde = maintenant;
    const uint32_t s = resteMs / 1000;
    resteMs %= 1000;
    const uint32_t vecues = MODE_SIMULATION ? s * 60 : s;  // en simulation, une seconde vaut une minute
    lirePresence();
    compter(vecues);
    appliquerRegles(vecues);
  }
  lireBouton();
  digitalWrite(BROCHE_BUZZER, (long)(bipJusque - millis()) > 0);
  if (maintenant - derniereSauvegarde >= 600000UL) {       // toutes les 10 min : une coupure ne coûte que 10 min de cumul
    derniereSauvegarde = maintenant;
    sauvegarder();
  }
}
