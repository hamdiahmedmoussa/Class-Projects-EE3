// =====================================================================
//  Gant qui appelle le robot P-00
//  Repris de E-02 (firmware/gant_esp_now, 28/12/2026). Ajoute : un module UWB RYUW122
//  (RX 16, TX 17, 3,3 V), pour que le robot mesure sa distance au gant.
//
//  Gestes : pouce et auriculaire tendus, autres doigts plies, 1 s = « viens »
//           main grande ouverte = « stop »
//
//  Programme d'origine :
//  2e ESP32 + 5 capteurs de flexion -> envoi sans fil (ESP-NOW) a la main
//
//  Aucune bibliotheque a installer (WiFi, esp_now et Preferences sont
//  fournies avec la carte ESP32).
//
//  Chaque capteur de flexion forme un pont diviseur avec une resistance
//  fixe (15 kOhm pour les capteurs 4,5", 47 kOhm pour le 2,2" du pouce :
//  voir docs/gant.md). Le gant envoie 50 fois par seconde
//  la flexion de chaque doigt en % (0 % = tendu, 100 % = plie).
//
//  Calibration (a refaire en mettant le gant) :
//    - bouton BOOT de la carte, ou touche c du moniteur serie
//    - pendant 5 secondes : ouvrir et fermer la main plusieurs fois
//    - le gant retient le minimum et le maximum de chaque capteur
//
//  Commandes (moniteur serie, 115200 bauds) :
//    c : calibration    i : infos    s : afficher les mesures (oui / non)
// =====================================================================
#include <WiFi.h>
#include <esp_now.h>
#include <Preferences.h>
#include "config.h"

constexpr bool cleValable(const char* c) {
  int n = 0;
  bool toutZero = true;
  for (; c[n]; n++) {
    if (!((c[n] >= '0' && c[n] <= '9') || (c[n] >= 'A' && c[n] <= 'F'))) return false;
    if (c[n] != '0') toutZero = false;
  }
  return n == 32 && !toutZero;
}
static_assert(cleValable(CLE_UWB), "Change CLE_UWB dans config.h : la meme cle que dans robot_balises.");

// ================== CONFIGURATION ==================
const int NB_DOIGTS = 5;
const int PIN_FLEX[NB_DOIGTS] = {32, 33, 34, 35, 36};   // ADC1 uniquement (ADC2 inutilisable avec le Wi-Fi)
const char* NOM[NB_DOIGTS]    = {"Pouce", "Index", "Majeur", "Annulaire", "Auriculaire"};

// Numero du groupe : le MEME dans le gant et dans la main.
// Si deux gants fonctionnent dans la meme salle, donner un numero different a chaque binome.
// (GROUPE est dans config.h)

const int PIN_BOUTON = 0;    // bouton BOOT de la carte (appuye = LOW)
const int PIN_LED    = 2;    // LED bleue de la carte (absente sur certaines cartes : sans importance)

const unsigned long PERIODE_MS      = 20;     // 50 envois par seconde
const unsigned long DUREE_CALIB_MS  = 5000;   // duree de la calibration
const int           ECART_MIN       = 200;    // ecart min-max minimal (points ADC) pour accepter un capteur
const float         LISSAGE         = 0.3;    // filtre passe-bas : 0.1 = tres lisse, 0.5 = reactif

// ================== PAQUET ENVOYE ==================
// Meme structure, au caractere pres, dans le programme de la main.
struct __attribute__((packed)) PaquetGant {
  uint8_t magique[2];          // 'G', 'T' : pour ignorer les autres messages ESP-NOW
  uint8_t groupe;              // numero du binome
  uint8_t numero;              // compteur 0-255 : permet de voir les paquets perdus
  uint8_t doigt[NB_DOIGTS];    // flexion de chaque doigt en % (0-100)
};

// Adresse « tout le monde » : la main n'a pas besoin de connaitre l'adresse MAC du gant
// et inversement. Le numero de groupe fait le tri.
const uint8_t ADRESSE_DIFFUSION[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// ================== ETAT ==================
Preferences memoire;
int   brutOuvert[NB_DOIGTS];   // valeur ADC main ouverte
int   brutFerme[NB_DOIGTS];    // valeur ADC main fermee
float filtre[NB_DOIGTS];       // flexion lissee (%)
bool  calibre = false;
bool  afficherMesures = false;
uint8_t numero = 0;
unsigned long dernierEnvoi = 0;
unsigned long dernierAffichage = 0;
unsigned long envoisRates = 0;

// ================== CAPTEURS ==================
// Moyenne de 4 lectures : reduit le bruit de l'ADC de l'ESP32.
int lireBrut(int n) {
  long somme = 0;
  for (int k = 0; k < 4; k++) somme += analogRead(PIN_FLEX[n]);
  return somme / 4;
}

// Convertit une lecture brute en % de flexion grace a la calibration.
// Marche quel que soit le sens du capteur (la tension peut monter ou descendre en pliant).
float brutVersPourcent(int n, int brut) {
  int ecart = brutFerme[n] - brutOuvert[n];
  if (ecart == 0) return 0;
  float p = (brut - brutOuvert[n]) * 100.0 / ecart;
  return constrain(p, 0, 100);
}

// ================== CALIBRATION ==================
void afficherCalibration() {
  Serial.println("--- Calibration du gant (valeurs ADC 0-4095) ---");
  for (int n = 0; n < NB_DOIGTS; n++) {
    Serial.printf("%-12s ouvert = %4d   ferme = %4d   ecart = %4d\n",
                  NOM[n], brutOuvert[n], brutFerme[n], abs(brutFerme[n] - brutOuvert[n]));
  }
}

void chargerCalibration() {
  memoire.begin("gant", true);
  if (memoire.getBytesLength("ouvert") == sizeof(brutOuvert) &&
      memoire.getBytesLength("ferme")  == sizeof(brutFerme)) {
    memoire.getBytes("ouvert", brutOuvert, sizeof(brutOuvert));
    memoire.getBytes("ferme",  brutFerme,  sizeof(brutFerme));
    calibre = true;
    Serial.println("Calibration du gant chargee depuis la memoire.");
    afficherCalibration();
  } else {
    Serial.println("Gant pas encore calibre : appuyer sur BOOT (ou taper c).");
  }
  memoire.end();
}

void enregistrerCalibration() {
  memoire.begin("gant", false);
  memoire.putBytes("ouvert", brutOuvert, sizeof(brutOuvert));
  memoire.putBytes("ferme",  brutFerme,  sizeof(brutFerme));
  memoire.end();
}

// Pendant 5 s, on note le minimum et le maximum de chaque capteur.
// La main doit commencer OUVERTE : la premiere valeur lue sert a savoir
// de quel cote est la position « ouverte ».
void calibrer() {
  Serial.println("=== Calibration : main OUVERTE, puis ouvrir / fermer pendant 5 s ===");
  int depart[NB_DOIGTS], mini[NB_DOIGTS], maxi[NB_DOIGTS];
  for (int n = 0; n < NB_DOIGTS; n++) {
    depart[n] = mini[n] = maxi[n] = lireBrut(n);
  }

  unsigned long debut = millis();
  while (millis() - debut < DUREE_CALIB_MS) {
    for (int n = 0; n < NB_DOIGTS; n++) {
      int v = lireBrut(n);
      mini[n] = min(mini[n], v);
      maxi[n] = max(maxi[n], v);
    }
    digitalWrite(PIN_LED, (millis() / 100) % 2);   // LED qui clignote vite
    delay(5);   // seul delay() du programme : rien d'autre a faire pendant la calibration
  }
  digitalWrite(PIN_LED, LOW);

  bool toutBon = true;
  for (int n = 0; n < NB_DOIGTS; n++) {
    if (maxi[n] - mini[n] < ECART_MIN) {
      Serial.printf("ATTENTION : %s a peu bouge (ecart %d). Capteur mal colle ou mal branche ?\n",
                    NOM[n], maxi[n] - mini[n]);
      toutBon = false;
    }
    // La valeur « ouvert » est l'extremite la plus proche de la valeur de depart.
    if (abs(depart[n] - mini[n]) <= abs(depart[n] - maxi[n])) {
      brutOuvert[n] = mini[n];  brutFerme[n] = maxi[n];
    } else {
      brutOuvert[n] = maxi[n];  brutFerme[n] = mini[n];
    }
    filtre[n] = 0;
  }

  if (toutBon) {
    enregistrerCalibration();
    calibre = true;
    Serial.println("Calibration enregistree.");
  } else {
    Serial.println("Calibration NON enregistree : recommencer (BOOT ou c).");
  }
  afficherCalibration();
}

// ================== ENVOI ==================
void envoyer() {
  PaquetGant p;
  p.magique[0] = 'G';
  p.magique[1] = 'T';
  p.groupe = GROUPE;
  p.numero = numero++;
  for (int n = 0; n < NB_DOIGTS; n++) p.doigt[n] = (uint8_t)(filtre[n] + 0.5);

  if (esp_now_send(ADRESSE_DIFFUSION, (uint8_t*)&p, sizeof(p)) != ESP_OK) envoisRates++;
}

void lireEtEnvoyer() {
  for (int n = 0; n < NB_DOIGTS; n++) {
    float p = brutVersPourcent(n, lireBrut(n));
    filtre[n] += LISSAGE * (p - filtre[n]);
  }
  // Pas d'envoi tant que le gant n'est pas calibre : la main ne recoit rien et ne bouge pas.
  if (calibre) envoyer();
  digitalWrite(PIN_LED, calibre ? HIGH : LOW);   // LED allumee = le gant envoie
}

void afficher() {
  for (int n = 0; n < NB_DOIGTS; n++) {
    Serial.printf("%s %3d%%  ", NOM[n], (int)(filtre[n] + 0.5));
  }
  Serial.printf("(envois rates : %lu)\n", envoisRates);
}

// ================== MODULE UWB (mode TAG : il repond aux balises du robot) ==================
bool uwbPret = false;

bool commanderUwb(const char* commande) {
  while (Serial2.available()) Serial2.read();
  Serial2.printf("%s\r\n", commande);
  Serial2.setTimeout(300);
  return Serial2.find("+OK");
}
void demarrerUwb() {
  if (MODE_SIMULATION) return;
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  delay(300);
  uwbPret = commanderUwb("AT") && commanderUwb("AT+MODE=0") && commanderUwb("AT+NETWORKID=" RESEAU_UWB) &&
            commanderUwb("AT+ADDRESS=" ADRESSE_GANT) && commanderUwb("AT+CPIN=" CLE_UWB) && commanderUwb("AT+TAG_SEND=1,G");
  Serial.println(uwbPret ? "Module UWB pret." : "Module UWB absent : le robot ne pourra pas venir.");
}
/** Apres chaque question d'une balise (+TAG_RCV), on prepare la reponse suivante. */
void entretenirUwb() {
  static char ligne[48];
  static size_t n = 0;
  while (uwbPret && Serial2.available()) {
    const char c = Serial2.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (strstr(ligne, "+TAG_RCV")) Serial2.print("AT+TAG_SEND=1,G\r\n");
      n = 0;
    } else if (n < sizeof(ligne) - 1) ligne[n++] = c;
    else n = 0;
  }
}

// ================== CLAVIER ==================
void afficherAide() {
  Serial.println("--- Gant : commandes ---");
  Serial.println("c : calibration (ou bouton BOOT)");
  Serial.println("i : infos calibration   s : afficher les mesures (oui / non)");
}

void lireClavier() {
  while (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case 'c': calibrer(); break;
      case 'i': afficherCalibration();
                Serial.printf("Groupe : %d   Adresse MAC du gant : %s\n", GROUPE, WiFi.macAddress().c_str());
                break;
      case 's': afficherMesures = !afficherMesures; break;
      case '\n': case '\r': case ' ': break;
      default: afficherAide(); break;
    }
  }
}

// ================== PROGRAMME ==================
void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(PIN_BOUTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  analogReadResolution(12);   // 0-4095 ; attenuation par defaut = mesure jusqu'a ~3,1 V

  WiFi.mode(WIFI_STA);        // ESP-NOW a besoin du Wi-Fi allume, sans connexion a un reseau
  if (esp_now_init() != ESP_OK) {
    Serial.println("ERREUR : ESP-NOW n'a pas demarre. Redemarrer la carte.");
  }
  esp_now_peer_info_t pair = {};
  memcpy(pair.peer_addr, ADRESSE_DIFFUSION, 6);
  pair.channel = 0;           // canal Wi-Fi actuel
  pair.encrypt = false;
  if (esp_now_add_peer(&pair) != ESP_OK) {
    Serial.println("ERREUR : impossible d'ajouter l'adresse de diffusion.");
  }

  demarrerUwb();
  chargerCalibration();
  for (int n = 0; n < NB_DOIGTS; n++) filtre[n] = calibre ? brutVersPourcent(n, lireBrut(n)) : 0;

  Serial.printf("Gant pret. Groupe %d.\n", GROUPE);
  afficherAide();
  dernierEnvoi = millis();
}

void loop() {
  lireClavier();
  entretenirUwb();

  if (digitalRead(PIN_BOUTON) == LOW) {
    calibrer();
    while (digitalRead(PIN_BOUTON) == LOW) {}   // attendre que le bouton soit relache
    dernierEnvoi = millis();
  }

  if (millis() - dernierEnvoi >= PERIODE_MS) {
    dernierEnvoi += PERIODE_MS;
    lireEtEnvoyer();
  }

  if (afficherMesures && millis() - dernierAffichage >= 200) {
    dernierAffichage = millis();
    afficher();
  }
}
