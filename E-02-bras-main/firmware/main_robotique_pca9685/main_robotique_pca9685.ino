// =====================================================================
//  Main robotique - 5 doigts a tendons (phase 1 du bras robotique)
//  ESP32 + PCA9685 + 5 servos + 5 potentiometres ou gant sans fil
//
//  Bibliotheque a installer : "Adafruit PWM Servo Driver Library"
//  (Preferences, Wire, WiFi et esp_now sont deja fournies avec l'ESP32)
//
//  Commandes (moniteur serie, 115200 bauds) :
//    m : mode manuel (potentiometres)
//    g : mode gant (recoit le gant par ESP-NOW, voir firmware/gant_esp_now)
//    o : ouverte   f : poing   p : pointer   v : paix   r : rock
//    + / - : vitesse
//    c : calibration          i : afficher la calibration
//    x : relacher tous les servos (arret logiciel, a tout moment)
// =====================================================================
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Preferences.h>
#include <WiFi.h>
#include <esp_now.h>

// ================== CONFIGURATION ==================
const int NB_DOIGTS = 5;
// Table commune a tout le bras (README 10.5, identique a bras_gestes/limites.h) :
// 0-4 doigts, 5 poignet, 6 coude, 7 epaule, 8 base (9 et 10 libres)
const int CANAL[NB_DOIGTS]   = { 0,  1,  2,  3,  4};
const int PIN_POT[NB_DOIGTS] = {32, 33, 34, 35, 36};   // ADC1 uniquement
const char* NOM[NB_DOIGTS]   = {"Pouce", "Index", "Majeur", "Annulaire", "Auriculaire"};

// Calibration par defaut, volontairement prudente (pas de butee a 0 ou 180).
// Elle est remplacee au demarrage par celle enregistree en memoire (touche c puis w).
int angleOuvert[NB_DOIGTS] = { 30,  30,  30,  30,  30};
int angleFerme[NB_DOIGTS]  = {150, 150, 150, 150, 150};

// Servos diymore 15 kg : 500-2500 us pour 180 degres
const int US_MIN = 500;
const int US_MAX = 2500;
const uint8_t PCA_ADRESSE = 0x40;

// Potentiometres : l'ADC de l'ESP32 est peu fiable tout pres de 0 V et de 3,3 V,
// on ignore donc les extremites.
const int   POT_MIN    = 100;
const int   POT_MAX    = 3995;
const float LISSAGE    = 0.2;   // 0.1 = tres lisse mais lent, 0.5 = reactif mais nerveux
const int   ZONE_MORTE = 2;     // en % : variations ignorees (anti-tremblement)

// Mouvement fluide
const unsigned long PERIODE_MS = 20;  // mise a jour toutes les 20 ms (50 Hz)
float vitesse = 2.0;                  // % par pas -> 100 % en 1 seconde

// ================== GESTES (en %) ==================
//                                  Pouce Index Majeur Annul. Auric.
const int MAIN_OUVERTE[NB_DOIGTS] = {   0,    0,     0,     0,     0};
const int POING[NB_DOIGTS]        = { 100,  100,   100,   100,   100};
const int POINTER[NB_DOIGTS]      = { 100,    0,   100,   100,   100};
const int PAIX[NB_DOIGTS]         = { 100,    0,     0,   100,   100};
const int ROCK[NB_DOIGTS]         = { 100,    0,   100,   100,     0};

// ================== GANT (ESP-NOW) ==================
// Meme numero de groupe que dans le programme du gant.
const uint8_t GROUPE = 1;
// Sans paquet du gant pendant ce temps, la main garde sa position (elle ne lache pas l'objet).
const unsigned long GANT_PERDU_MS = 300;

// Meme structure, au caractere pres, dans le programme du gant.
struct __attribute__((packed)) PaquetGant {
  uint8_t magique[2];          // 'G', 'T'
  uint8_t groupe;
  uint8_t numero;              // compteur 0-255
  uint8_t doigt[NB_DOIGTS];    // flexion en % (0-100)
};

// Rempli par la fonction de reception (qui tourne dans la tache Wi-Fi),
// lu dans loop(). Le verrou evite de lire un paquet a moitie copie.
portMUX_TYPE verrouGant = portMUX_INITIALIZER_UNLOCKED;
volatile bool  gantNouveau = false;
PaquetGant     gantDernier;
unsigned long  gantRecu = 0;          // millis() du dernier paquet valide
unsigned long  gantPaquets = 0;       // paquets recus
unsigned long  gantPerdus = 0;        // paquets manquants (d'apres le compteur)
bool           gantSignale = false;   // message « gant perdu » deja affiche

// ================== ETAT ==================
enum Mode { MANUEL, GESTE, CALIBRATION, GANT };
Mode mode = GESTE;                    // demarre main ouverte, pas en manuel

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(PCA_ADRESSE);
Preferences memoire;

float position[NB_DOIGTS];    // ou est le doigt (%)
int   cible[NB_DOIGTS];       // ou il doit aller (%)
float potFiltre[NB_DOIGTS];   // valeur lissee des potentiometres (%)
bool  servosActifs = true;
int   doigtCalib = 0;         // doigt en cours de calibration
int   angleCalib = 90;        // angle actuel du doigt en calibration
unsigned long dernierPas = 0;

// ================== COUCHE MATERIEL ==================
// Les deux seules fonctions qui parlent aux servos.
void ecrireAngle(int n, float angle) {
  angle = constrain(angle, 0, 180);
  int us = US_MIN + (int)(angle / 180.0 * (US_MAX - US_MIN) + 0.5);
  pca.writeMicroseconds(CANAL[n], us);
}

void ecrireServo(int n, float pourcent) {
  float angle = angleOuvert[n] + (angleFerme[n] - angleOuvert[n]) * pourcent / 100.0;
  ecrireAngle(n, angle);
}

// Coupe le signal : les servos ne forcent plus (le doigt devient libre).
void relacherServos() {
  for (int n = 0; n < NB_DOIGTS; n++) pca.setPWM(CANAL[n], 0, 4096);
  servosActifs = false;
  Serial.println("Servos relaches. Une commande de mouvement les reactive.");
}

void activerServos() {
  if (!servosActifs) {
    servosActifs = true;
    Serial.println("Servos actifs");
  }
}

// ================== LOGIQUE DE LA MAIN ==================
void setFinger(int n, int pourcent) {
  cible[n] = constrain(pourcent, 0, 100);
}

void geste(const int positions[NB_DOIGTS], const char* nom) {
  activerServos();
  mode = GESTE;
  for (int n = 0; n < NB_DOIGTS; n++) setFinger(n, positions[n]);
  Serial.print("Geste : ");
  Serial.println(nom);
}

// Fait avancer chaque doigt d'un pas vers sa cible
void mettreAJourDoigts() {
  if (!servosActifs) return;
  for (int n = 0; n < NB_DOIGTS; n++) {
    float ecart = cible[n] - position[n];
    if (fabs(ecart) <= vitesse) {
      position[n] = cible[n];
    } else {
      position[n] += (ecart > 0) ? vitesse : -vitesse;
    }
    ecrireServo(n, position[n]);
  }
}

// ================== POTENTIOMETRES / GANT ==================
float lirePotPourcent(int n) {
  int v = constrain(analogRead(PIN_POT[n]), POT_MIN, POT_MAX);
  return (v - POT_MIN) * 100.0 / (POT_MAX - POT_MIN);
}

void lirePotentiometres() {
  for (int n = 0; n < NB_DOIGTS; n++) {
    potFiltre[n] += LISSAGE * (lirePotPourcent(n) - potFiltre[n]);   // filtre passe-bas
    int p = (int)(potFiltre[n] + 0.5);
    if (abs(p - cible[n]) >= ZONE_MORTE || p == 0 || p == 100) setFinger(n, p);
  }
}

// ================== GANT (ESP-NOW) ==================
// Appelee a chaque message ESP-NOW recu. Elle doit rester tres courte.
void traiterPaquet(const uint8_t* donnees, int taille) {
  if (taille != sizeof(PaquetGant)) return;
  const PaquetGant* p = (const PaquetGant*)donnees;
  if (p->magique[0] != 'G' || p->magique[1] != 'T' || p->groupe != GROUPE) return;
  portENTER_CRITICAL(&verrouGant);
  gantDernier = *p;
  gantNouveau = true;
  portEXIT_CRITICAL(&verrouGant);
}

// La forme de la fonction de reception a change avec la version 3 de la carte ESP32.
#if ESP_ARDUINO_VERSION_MAJOR >= 3
void recevoirGant(const esp_now_recv_info_t* info, const uint8_t* donnees, int taille) {
  traiterPaquet(donnees, taille);
}
#else
void recevoirGant(const uint8_t* mac, const uint8_t* donnees, int taille) {
  traiterPaquet(donnees, taille);
}
#endif

void demarrerEspNow() {
  WiFi.mode(WIFI_STA);   // Wi-Fi allume sans connexion : necessaire pour ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ERREUR : ESP-NOW n'a pas demarre. Le mode gant ne marchera pas.");
    return;
  }
  esp_now_register_recv_cb(recevoirGant);
  Serial.print("ESP-NOW pret. Groupe ");
  Serial.print(GROUPE);
  Serial.print(", adresse MAC de la main : ");
  Serial.println(WiFi.macAddress());
}

// Appelee toutes les 20 ms en mode gant.
void appliquerGant() {
  PaquetGant p;
  bool nouveau = false;
  portENTER_CRITICAL(&verrouGant);
  if (gantNouveau) {
    p = gantDernier;
    gantNouveau = false;
    nouveau = true;
  }
  portEXIT_CRITICAL(&verrouGant);

  if (nouveau) {
    static uint8_t numeroPrecedent = 0;
    if (gantPaquets > 0) gantPerdus += (uint8_t)(p.numero - numeroPrecedent - 1);
    numeroPrecedent = p.numero;
    gantPaquets++;
    gantRecu = millis();
    if (gantSignale) {
      Serial.println("Gant retrouve.");
      gantSignale = false;
    }
    // Le gant a deja lisse ses mesures : on applique seulement la zone morte.
    for (int n = 0; n < NB_DOIGTS; n++) {
      int v = constrain(p.doigt[n], 0, 100);
      if (abs(v - cible[n]) >= ZONE_MORTE || v == 0 || v == 100) setFinger(n, v);
    }
  } else if (!gantSignale && millis() - gantRecu > GANT_PERDU_MS) {
    // Plus de nouvelles du gant : les cibles ne changent plus, la main reste ou elle est.
    Serial.println("Gant perdu : la main garde sa position (x pour relacher).");
    gantSignale = true;
  }
}

void afficherInfosGant() {
  Serial.print("Gant : ");
  Serial.print(gantPaquets);
  Serial.print(" paquets recus, ");
  Serial.print(gantPerdus);
  Serial.print(" perdus");
  if (gantPaquets > 0) {
    Serial.print(", dernier il y a ");
    Serial.print(millis() - gantRecu);
    Serial.print(" ms");
  }
  Serial.println();
}

// ================== CALIBRATION ==================
void afficherCalibration() {
  Serial.println("--- Calibration actuelle (angles en degres) ---");
  Serial.print("int angleOuvert[NB_DOIGTS] = {");
  for (int n = 0; n < NB_DOIGTS; n++) {
    Serial.print(angleOuvert[n]);
    Serial.print(n < NB_DOIGTS - 1 ? ", " : "};\n");
  }
  Serial.print("int angleFerme[NB_DOIGTS]  = {");
  for (int n = 0; n < NB_DOIGTS; n++) {
    Serial.print(angleFerme[n]);
    Serial.print(n < NB_DOIGTS - 1 ? ", " : "};\n");
  }
}

void chargerCalibration() {
  memoire.begin("main", true);   // lecture seule
  if (memoire.getBytesLength("ouvert") == sizeof(angleOuvert) &&
      memoire.getBytesLength("ferme")  == sizeof(angleFerme)) {
    memoire.getBytes("ouvert", angleOuvert, sizeof(angleOuvert));
    memoire.getBytes("ferme",  angleFerme,  sizeof(angleFerme));
    Serial.println("Calibration chargee depuis la memoire.");
  } else {
    Serial.println("Pas de calibration en memoire : valeurs par defaut (prudentes).");
  }
  memoire.end();
}

void enregistrerCalibration() {
  memoire.begin("main", false);
  memoire.putBytes("ouvert", angleOuvert, sizeof(angleOuvert));
  memoire.putBytes("ferme",  angleFerme,  sizeof(angleFerme));
  memoire.end();
  Serial.println("Calibration enregistree (elle restera apres extinction).");
  afficherCalibration();
}

void afficherAideCalibration() {
  Serial.println("--- Mode calibration ---");
  Serial.println("0 a 4 : choisir le doigt (0 = pouce ... 4 = auriculaire)");
  Serial.println("a : -5 deg   z : -1 deg   e : +1 deg   r : +5 deg");
  Serial.println("o : cet angle = doigt OUVERT   f : cet angle = doigt FERME");
  Serial.println("w : enregistrer en memoire     q : quitter la calibration");
  Serial.println("x : relacher les servos");
  Serial.println("Conseil : avancer de 1 deg pres des butees, et s'arreter des que le fil est tendu.");
}

void choisirDoigtCalib(int n) {
  doigtCalib = n;
  angleCalib = (int)(angleOuvert[n] + (angleFerme[n] - angleOuvert[n]) * position[n] / 100.0 + 0.5);
  Serial.print("Doigt ");
  Serial.print(n);
  Serial.print(" (");
  Serial.print(NOM[n]);
  Serial.print(") - angle actuel : ");
  Serial.println(angleCalib);
}

void bougerCalib(int pas) {
  activerServos();
  angleCalib = constrain(angleCalib + pas, 0, 180);
  ecrireAngle(doigtCalib, angleCalib);
  Serial.print(NOM[doigtCalib]);
  Serial.print(" : ");
  Serial.print(angleCalib);
  Serial.println(" deg");
}

void entrerCalibration() {
  mode = CALIBRATION;
  activerServos();
  afficherAideCalibration();
  choisirDoigtCalib(0);
}

// En sortant, on recalcule la position (%) du doigt calibre pour eviter un saut.
void quitterCalibration() {
  int ecart = angleFerme[doigtCalib] - angleOuvert[doigtCalib];
  if (ecart != 0) {
    float p = (angleCalib - angleOuvert[doigtCalib]) * 100.0 / ecart;
    position[doigtCalib] = constrain(p, 0, 100);
  }
  cible[doigtCalib] = (int)(position[doigtCalib] + 0.5);
  mode = GESTE;
  Serial.println("Fin de la calibration.");
  geste(MAIN_OUVERTE, "main ouverte");
}

void toucheCalibration(char c) {
  switch (c) {
    case '0': case '1': case '2': case '3': case '4':
      choisirDoigtCalib(c - '0'); break;
    case 'a': bougerCalib(-5); break;
    case 'z': bougerCalib(-1); break;
    case 'e': bougerCalib(+1); break;
    case 'r': bougerCalib(+5); break;
    case 'o':
      angleOuvert[doigtCalib] = angleCalib;
      Serial.print(NOM[doigtCalib]); Serial.print(" OUVERT = "); Serial.println(angleCalib);
      break;
    case 'f':
      angleFerme[doigtCalib] = angleCalib;
      Serial.print(NOM[doigtCalib]); Serial.print(" FERME = "); Serial.println(angleCalib);
      break;
    case 'w': enregistrerCalibration(); break;
    case 'q': quitterCalibration(); break;
    case 'x': relacherServos(); break;
    case '\n': case '\r': case ' ': break;
    default: afficherAideCalibration(); break;
  }
}

// ================== CLAVIER ==================
void afficherAide() {
  Serial.println("--- Commandes ---");
  Serial.println("m : manuel (potentiometres)   g : gant");
  Serial.println("o : ouverte   f : poing");
  Serial.println("p : pointer  v : paix      r : rock");
  Serial.println("+ / - : vitesse   c : calibration   i : infos calibration");
  Serial.println("x : relacher tous les servos");
}

void toucheNormale(char c) {
  switch (c) {
    case 'm':
      activerServos();
      for (int n = 0; n < NB_DOIGTS; n++) potFiltre[n] = lirePotPourcent(n);
      mode = MANUEL;
      Serial.println("Mode manuel");
      break;
    case 'g':
      activerServos();
      mode = GANT;
      gantRecu = millis();      // laisse 300 ms au gant avant de le dire perdu
      gantSignale = false;
      Serial.println("Mode gant");
      break;
    case 'o': geste(MAIN_OUVERTE, "main ouverte"); break;
    case 'f': geste(POING, "poing"); break;
    case 'p': geste(POINTER, "pointer"); break;
    case 'v': geste(PAIX, "paix"); break;
    case 'r': geste(ROCK, "rock"); break;
    case '+': vitesse = min(vitesse + 0.5f, 10.0f);
              Serial.print("Vitesse : "); Serial.println(vitesse); break;
    case '-': vitesse = max(vitesse - 0.5f, 0.5f);
              Serial.print("Vitesse : "); Serial.println(vitesse); break;
    case 'c': entrerCalibration(); break;
    case 'i': afficherCalibration(); afficherInfosGant(); break;
    case 'x': relacherServos(); break;
    case '\n': case '\r': case ' ': break;
    default: afficherAide(); break;
  }
}

void lireClavier() {
  while (Serial.available()) {
    char c = Serial.read();
    if (mode == CALIBRATION) toucheCalibration(c);
    else                     toucheNormale(c);
  }
}

// ================== PROGRAMME ==================
void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(21, 22);   // SDA = D21, SCL = D22
  Wire.beginTransmission(PCA_ADRESSE);
  if (Wire.endTransmission() != 0) {
    Serial.println("ERREUR : PCA9685 introuvable. Verifier SDA/SCL, VCC (3V3) et GND.");
  }
  pca.begin();
  pca.setOscillatorFrequency(27000000);
  pca.setPWMFreq(50);

  chargerCalibration();
  demarrerEspNow();

  for (int n = 0; n < NB_DOIGTS; n++) {
    potFiltre[n] = lirePotPourcent(n);
    position[n]  = 0;
    cible[n]     = 0;
    ecrireServo(n, 0);   // main ouverte au demarrage
  }

  afficherAide();
  dernierPas = millis();
}

void loop() {
  lireClavier();

  if (millis() - dernierPas >= PERIODE_MS) {
    dernierPas += PERIODE_MS;
    if (mode == MANUEL) lirePotentiometres();
    if (mode == GANT)   appliquerGant();
    if (mode != CALIBRATION) mettreAJourDoigts();
  }
}
