/*
  LA MAIN BIONIQUE (projet E-03) · ESP32 + PCA9685
  Reçoit le geste et l'intensité du brassard par radio, bouge les doigts et dose la force.
  Relaie aussi vers le PC les données d'apprentissage (logiciel/enregistrer.py).

  Fichiers :
    doigts.h         la logique, testée sans carte (tests/)
    paquet_emg.h     les messages radio, copie identique dans brassard_emg/

  Bibliothèque à installer : Adafruit PWM Servo Driver Library.
  Repris de E-02 : canaux 0 à 4 du pouce à l'auriculaire, 5 réservé au poignet, impulsions de 500 à 2 500 µs.

  ⚠️ Premier essai des servos SANS tendon. Arrêt d'urgence à portée de main, sur le + 6 V.
  Moniteur série, 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour la liste.
*/
#include <Adafruit_PWMServoDriver.h>
#include <Preferences.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>
#include "doigts.h"
#include "paquet_emg.h"

// true = pas de servos ni de capteurs : les positions s'affichent, et les gestes se tapent au clavier.
#define MODE_SIMULATION true

const int BROCHE_FSR_POUCE = 34, BROCHE_FSR_INDEX = 35, BROCHE_HX_DT = 16, BROCHE_HX_SCK = 17;
const char* const NOM_DOIGT[NB_DOIGTS] = {"pouce", "index", "majeur", "annulaire", "auriculaire"};

struct Reglages {
  float ouvert[NB_DOIGTS] = {10, 10, 10, 10, 10};          // angles du servo, à calibrer en E4
  float ferme[NB_DOIGTS] = {160, 160, 160, 160, 160};
  float kFsr[2] = {0, 0};              // 0 = pas étalonné : la position dose la force
} reglages;

Preferences memoire;
Adafruit_PWMServoDriver pca(0x40);
MainBionique mainB;
Commande commande;
bool servosActifs = false, journal = false, clavier = false;
unsigned long clavierMs = 0;

// ================== SERVOS ==================
/** LA SEULE fonction qui parle au PCA9685. */
void ecrireServo(int doigt, float pourcent) {
  if (MODE_SIMULATION || !servosActifs) return;
  pca.writeMicroseconds(doigt, impulsionUs(pourcent, reglages.ouvert[doigt], reglages.ferme[doigt]));
}
void relacher() {
  servosActifs = false;
  if (!MODE_SIMULATION) for (int i = 0; i < NB_DOIGTS; i++) pca.setPWM(i, 0, 4096);
  Serial.println("Servos relâchés. Taper a pour les réactiver.");
}

// ================== RADIO ==================
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
PaquetEMG recu;
PaquetApprentissage appris;
volatile bool nouveauRecu = false, nouvelAppris = false;
volatile uint32_t recuMs = 0;
void surPaquet(const esp_now_recv_info_t*, const uint8_t* d, int n) {
  if (n == sizeof(PaquetEMG) && memcmp(d, "EMG", 3) == 0 && d[3] == GROUPE) {
    portENTER_CRITICAL(&verrou);
    memcpy(&recu, d, sizeof(recu));
    nouveauRecu = true;
    recuMs = millis();
    portEXIT_CRITICAL(&verrou);
  } else if (n == sizeof(PaquetApprentissage) && memcmp(d, "APP", 3) == 0 && d[3] == GROUPE) {
    portENTER_CRITICAL(&verrou);
    memcpy(&appris, d, sizeof(appris));
    nouvelAppris = true;
    portEXIT_CRITICAL(&verrou);
  }
}

uint32_t paquets = 0, perdus = 0;
void lireRadio() {
  if (nouveauRecu) {
    portENTER_CRITICAL(&verrou);
    const PaquetEMG p = recu;
    nouveauRecu = false;
    portEXIT_CRITICAL(&verrou);
    static uint16_t avant = 0;
    if (paquets++ && (uint16_t)(p.numero - avant) < 1000) perdus += (uint16_t)(p.numero - avant - 1);
    avant = p.numero;
    if (!clavier) {
      commande.geste = p.geste < NB_GESTES ? (Geste)p.geste : REPOS;
      commande.intensite = min<int>(p.intensite, 100) / 100.0f;
      commande.douteux = p.qualite != 0;
    }
    static uint8_t gesteAvant = 0, qualiteAvant = 0;
    if (p.geste != gesteAvant || p.qualite != qualiteAvant)
      Serial.printf("GESTE;%lu;%s;%u;%u;%u\n", millis(), NOM_GESTE[p.geste < NB_GESTES ? p.geste : 0], p.intensite, p.qualite, p.delaiMs);
    gesteAvant = p.geste;
    qualiteAvant = p.qualite;
  }
  if (nouvelAppris) {                      // une ligne par fenêtre, lue par logiciel/enregistrer.py (toujours avec un point décimal)
    portENTER_CRITICAL(&verrou);
    const PaquetApprentissage a = appris;
    nouvelAppris = false;
    portEXIT_CRITICAL(&verrou);
    float v[12], rms[3];                   // copie : les champs d'une structure « packed » peuvent être mal alignés
    memcpy(v, a.v, sizeof(v));
    memcpy(rms, a.rms, sizeof(rms));
    Serial.printf("APP;%u;%u", a.numero, a.qualite);
    for (float x : v) Serial.printf(";%.3f", x);
    for (float x : rms) Serial.printf(";%.2f", x);
    Serial.println();
  }
}

// ================== CAPTEURS ==================
/** INA219 à l'adresse 0x41, shunt de 0,01 Ω : 10 µV par unité = 1 mA. */
float lireCourant() {
  Wire.beginTransmission(0x41);
  Wire.write(0x01);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom((uint8_t)0x41, (uint8_t)2) != 2) return ABSENT;
  int16_t v = Wire.read() << 8;
  v |= Wire.read();
  return fabsf(v * 0.001f);
}
float simCourant = 0.3f;

void lireCapteurs() {
  if (MODE_SIMULATION) {
    commande.courant = simCourant;
    return;
  }
  commande.courant = lireCourant();
  const float a = forceFsr(analogReadMilliVolts(BROCHE_FSR_POUCE), reglages.kFsr[0]);
  const float b = forceFsr(analogReadMilliVolts(BROCHE_FSR_INDEX), reglages.kFsr[1]);
  commande.force = present(a) && present(b) ? max(a, b) : ABSENT;
}

// Cylindre dynamométrique (essais E5 et E7 seulement)
int32_t zeroHx = 0, brutHx = 0;
float newtonsParPoint = 0;
void suivreBalance() {
  if (digitalRead(BROCHE_HX_DT) == HIGH) return;
  uint32_t v = 0;
  portENTER_CRITICAL(&verrou);
  for (int k = 0; k < 25; k++) {
    digitalWrite(BROCHE_HX_SCK, HIGH);
    delayMicroseconds(1);
    if (k < 24) v = v << 1 | digitalRead(BROCHE_HX_DT);
    digitalWrite(BROCHE_HX_SCK, LOW);
    delayMicroseconds(1);
  }
  portEXIT_CRITICAL(&verrou);
  brutHx = v & 0x800000 ? (int32_t)v - 0x1000000 : v;
}
float forceCylindre() { return newtonsParPoint != 0 ? (brutHx - zeroHx) * newtonsParPoint : ABSENT; }

// ================== CLAVIER ==================
void garder() { if (!MODE_SIMULATION) memoire.putBytes("reglages", &reglages, sizeof(reglages)); }

void executer(const char* l) {
  int d = 0, p = 0;
  float x = 0;
  char quoi = 0;
  if (l[0] == 'x') {
    relacher();
  } else if (l[0] == 'a') {
    servosActifs = true;
    Serial.println("Servos actifs.");
  } else if (sscanf(l, "g %d %d", &d, &p) >= 1 && d >= 0 && d < NB_GESTES) {
    // Commande au clavier (S0, E4, E5) : valable 300 ms après la dernière frappe… sauf si on la tient avec « g » répété.
    clavier = true;
    clavierMs = millis();
    commande.geste = (Geste)d;
    commande.intensite = constrain(p, 0, 100) / 100.0f;
    commande.douteux = false;
    Serial.printf("Clavier : %s %d %%\n", NOM_GESTE[d], p);
  } else if (l[0] == 'b') {
    clavier = false;
    Serial.println("Commande par le brassard.");
  } else if (sscanf(l, "%c %d %f", &quoi, &d, &x) == 3 && (quoi == 'o' || quoi == 'f') && d >= 1 && d <= NB_DOIGTS && x >= 0 && x <= 180) {
    (quoi == 'o' ? reglages.ouvert : reglages.ferme)[d - 1] = x;
    garder();
    Serial.printf("%s : %s = %.0f degrés\n", NOM_DOIGT[d - 1], quoi == 'o' ? "tendu" : "plié", x);
  } else if (sscanf(l, "k %d %f", &d, &x) == 2 && d >= 1 && d <= 2 && x > 0) {
    // Essai E5 : on appuie sur le FSR avec une force connue x (N).
    const float mv = analogReadMilliVolts(d == 1 ? BROCHE_FSR_POUCE : BROCHE_FSR_INDEX);
    if (mv < 100 || mv > 3200) return (void)Serial.println("Le capteur ne voit rien, ou il est à fond.");
    reglages.kFsr[d - 1] = x * (3300 - mv) / mv;
    garder();
    Serial.println("Capteur de force étalonné.");
  } else if (l[0] == 't') {
    zeroHx = brutHx;
    Serial.println("Tare du cylindre faite.");
  } else if (sscanf(l, "n %f", &x) == 1 && x > 0) {
    if (abs(brutHx - zeroHx) < 1000) return (void)Serial.println("Faire la tare, puis poser une masse connue.");
    newtonsParPoint = x / (brutHx - zeroHx);
    memoire.putFloat("cylindre", newtonsParPoint);
    Serial.println("Cylindre étalonné.");
  } else if (l[0] == 'j') {
    journal = !journal;
    if (journal) Serial.println("MESURE;ms;geste;intensite;position_moyenne;courant_A;force_fsr_N;force_cylindre_N");
  } else if (MODE_SIMULATION && sscanf(l, "c %f", &x) == 1) {
    simCourant = x;
  } else if (l[0] == 'i') {
    Serial.printf("%s %.0f %% | %s | courant %.2f A%s | FSR %.1f N | cylindre %.1f N | paquets %lu, perdus %lu | « nan » = pas mesuré\n", NOM_GESTE[commande.geste],
                  100 * commande.intensite, obeir(commande) ? "obéit" : "garde sa position", commande.courant, mainB.limite ? " LIMITE" : "", commande.force,
                  forceCylindre(), (unsigned long)paquets, (unsigned long)perdus);
    for (int i = 0; i < NB_DOIGTS; i++) Serial.printf("  %s %.0f %% (%.0f à %.0f degrés)\n", NOM_DOIGT[i], mainB.position[i], reglages.ouvert[i], reglages.ferme[i]);
  } else {
    Serial.println(
      "x | a                relâcher | activer les servos\n"
      "g 2 50               geste au clavier : 0 repos, 1 ouvrir, 2 fermer, 3 pince, 4 pointer, et l'intensité\n"
      "b                    revenir à la commande par le brassard\n"
      "o 2 15 | f 2 150     index (2) : angle tendu, angle plié (essai E4)\n"
      "k 1 5                capteur de force du pouce (1) ou de l'index (2) : on appuie avec 5 N\n"
      "t | n 9.81           cylindre : tare, puis étalonnage avec 9,81 N (1 kg)\n"
      "i | j                infos | journal (10 lignes par seconde)");
    if (MODE_SIMULATION) Serial.println("c 5                  courant simulé (A)");
  }
}
void lireClavier() {
  static char ligne[32];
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

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("Main bionique%s. Taper ? pour la liste.\n", MODE_SIMULATION ? " (SIMULATION)" : "");
  memoire.begin("main");
  if (!MODE_SIMULATION) {
    if (memoire.getBytesLength("reglages") == sizeof(reglages)) memoire.getBytes("reglages", &reglages, sizeof(reglages));
    newtonsParPoint = memoire.getFloat("cylindre", 0);
    pinMode(BROCHE_HX_DT, INPUT_PULLUP);
    pinMode(BROCHE_HX_SCK, OUTPUT);
    digitalWrite(BROCHE_HX_SCK, LOW);
    Wire.begin(21, 22);
    Wire.setTimeOut(20);
    Wire.beginTransmission(0x40);
    if (Wire.endTransmission() != 0) Serial.println("PCA9685 absent : vérifier SDA, SCL et VCC.");
    pca.begin();
    pca.setOscillatorFrequency(27000000);
    pca.setPWMFreq(50);
    if (!present(lireCourant())) Serial.println("INA219 absent : la limite de courant ne protège PAS les servos.");
    Serial.println("Servos au repos. Main vide et tendue, puis taper a.");
  }
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK || esp_now_register_recv_cb(surPaquet) != ESP_OK) Serial.println("ESP-NOW ne démarre pas.");
}

void loop() {
  static unsigned long t20 = 0, t100 = 0;
  lireRadio();
  lireClavier();
  if (!MODE_SIMULATION) suivreBalance();
  if (millis() - t20 >= 20) {
    t20 = millis();
    lireCapteurs();
    const uint32_t depuis = clavier ? millis() - clavierMs : recuMs ? millis() - recuMs : 100000;
    commande.silenceMs = clavier && depuis < 5000 ? 0 : depuis;   // une commande au clavier tient 5 s
    const bool limiteAvant = mainB.limite;
    etapeMain(mainB, commande, 20);
    if (mainB.limite && !limiteAvant) Serial.println("!!! Courant trop fort : la main a relâché un peu.");
    for (int i = 0; i < NB_DOIGTS; i++) ecrireServo(i, mainB.position[i]);
  }
  if (journal && millis() - t100 >= 100) {
    t100 = millis();
    float m = 0;
    for (float p : mainB.position) m += p / NB_DOIGTS;
    Serial.printf("MESURE;%lu;%s;%.0f;%.0f;%.2f;%.2f;%.2f\n", millis(), NOM_GESTE[commande.geste], 100 * commande.intensite, m, commande.courant, commande.force,
                  forceCylindre());
  }
}
