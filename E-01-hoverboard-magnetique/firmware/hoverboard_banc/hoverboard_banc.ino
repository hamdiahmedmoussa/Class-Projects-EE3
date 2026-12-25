/*
  LE HOVERBOARD MAGNÉTIQUE (projet E-01) · ESP32
  Fait tourner les rotors d'aimants, mesure vitesse, portance, hauteur et puissance, et coupe tout à la
  moindre anomalie. Le même programme sert sur le banc et sur la planche (MODE_PLANCHE dans config.h).

  Fichiers :
    rotors.h, simulation.h     la logique, testée sans carte (tests/)
    config.h                   réglages

  ⚠️ Rotor en mouvement : encadrant présent, carter fermé, lunettes, personne dans le plan du rotor.
  ⚠️ Pas d'aimants avant l'essai E1. Essai de survitesse E2 avant toute mesure.
  ⚠️ Le coupe-batterie reste à portée de main : ce programme ne le remplace pas.

  Moniteur série, 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour la liste.
  Une ligne VIDE (touche Entrée) arrête tout, comme x.
*/
#include <Adafruit_VL6180X.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Preferences.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "rotors.h"
#include "simulation.h"

const int BROCHE_ESC[2] = {25, 26}, BROCHE_TACHY[2] = {34, 35};
const int BROCHE_SONDES = 4, BROCHE_HX_DT = 16, BROCHE_HX_SCK = 17, BROCHE_ARRET = 27, BROCHE_LED = 2, BROCHE_BUZZER = 23;

const PointEsc TABLE[] = TABLE_ESC;
const int NB_POINTS = sizeof(TABLE) / sizeof(TABLE[0]);
const Reglages REGLAGES = {MODE_PLANCHE, LIMITE_TOURS_MIN};
const int NB_ROTORS = MODE_PLANCHE ? 2 : 1;

Rotors rotors;
Entrees entrees;
Balayage balayage;
Lacet lacet;
Simulation simu;
Preferences memoire;
float force = ABSENT, hauteur = ABSENT, rotation = ABSENT;   // N, mm, °/s
double energieWh = 0;
bool journal = false;

// ================== ESC ==================
/** LA SEULE fonction qui parle aux ESC. 50 Hz, 16 bits : 20 000 µs = 65 536. */
void ecrireESC(int i, int us) { ledcWrite(BROCHE_ESC[i], (uint32_t)borner(MODE_SIMULATION ? US_ARRET : us) * 65536 / 20000); }
void appliquer() { for (int i = 0; i < 2; i++) ecrireESC(i, impulsion(rotors, i, REGLAGES, TABLE, NB_POINTS)); }

// ================== TACHYMÈTRES ==================
volatile uint32_t dernierPassage[2] = {0, 0}, periode[2] = {0, 0};
void IRAM_ATTR passage(int i) {
  const uint32_t t = micros(), d = t - dernierPassage[i];
  if (d < 4000) return;                    // plus de 15 000 tr/min : c'est un rebond
  periode[i] = d;
  dernierPassage[i] = t;
}
void IRAM_ATTR surTachy1() { passage(0); }
void IRAM_ATTR surTachy2() { passage(1); }

// ================== TÉLÉCOMMANDE (ESP-NOW) ==================
struct __attribute__((packed)) PaquetTelecommande {   // la même structure dans telecommande.ino
  char marque[3];                          // « HOV »
  uint8_t groupe;
  uint8_t hommeMort, armer;
  uint16_t tours;
};
volatile uint32_t dernierPaquetMs = 0;
volatile bool hommeMort = false, demandeArmer = false;
volatile uint16_t toursDemandes = 0;
void surPaquet(const esp_now_recv_info_t*, const uint8_t* d, int n) {
  PaquetTelecommande p;
  if (n != sizeof(p)) return;
  memcpy(&p, d, sizeof(p));
  if (memcmp(p.marque, "HOV", 3) != 0 || p.groupe != GROUPE) return;
  static bool armerAvant = false;
  if (p.armer && !armerAvant) demandeArmer = true;
  armerAvant = p.armer;
  hommeMort = p.hommeMort;
  toursDemandes = p.tours;
  dernierPaquetMs = millis();
}

// ================== CAPTEURS ==================
bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* r, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (int i = 0; i < n; i++) r[i] = Wire.read();
  return true;
}

/** INA226, sans moyenne : une surintensité doit se voir tout de suite. */
void lirePuissance() {
  uint8_t s[2], b[2];
  if (!lireI2C(0x40, 0x01, s, 2) || !lireI2C(0x40, 0x02, b, 2)) {
    entrees.courantA = entrees.tensionV = ABSENT;
    return;
  }
  entrees.courantA = fabsf((int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / SHUNT_OHMS);
  entrees.tensionV = (b[0] << 8 | b[1]) * 1.25e-3f;
}

int32_t zeroBalance = 0, brutBalance = 0;
float grammesParPoint = 0;                 // 0 = pas étalonnée : force absente
unsigned long balanceMs = 0;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
/** HX711 : lu seulement quand une valeur est prête (moins de 0,1 ms). */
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
  if (v == 0x7FFFFF || v == 0x800000 || v == 0 || v == 0xFFFFFF) return;   // cellule débranchée
  brutBalance = v & 0x800000 ? (int32_t)v - 0x1000000 : v;
  balanceMs = millis();
}

OneWire fil(BROCHE_SONDES);
DallasTemperature bus18b20(&fil);
uint8_t adresses[3][8] = {};               // 1 plaque, 2 moteur 1, 3 moteur 2
float lireSonde(int i) {
  if (adresses[i][0] == 0) return ABSENT;
  const float t = bus18b20.getTempC(adresses[i]);
  return t > -55 && t < 125 && t != 85 ? t : ABSENT;
}

Adafruit_VL6180X telemetre;
bool telemetreOk = false;
void suivreHauteur() {                     // une mesure en cours, une lecture au passage suivant : jamais d'attente
  static bool enCours = false;
  if (!telemetreOk) return;
  if (enCours) {
    if (!telemetre.isRangeComplete()) return;
    const uint8_t mm = telemetre.readRangeResult();
    hauteur = telemetre.readRangeStatus() == VL6180X_ERROR_NONE ? mm : ABSENT;
  }
  enCours = telemetre.startRange();
}

float zeroGyro = 0;
void lireGyro() {                          // MPU-6050, axe vertical, ± 250 °/s
  uint8_t r[2];
  rotation = lireI2C(0x68, 0x47, r, 2) ? (int16_t)(r[0] << 8 | r[1]) / 131.0f - zeroGyro : ABSENT;
}

// ================== TÂCHES ==================
void chaque5ms() {
  const uint32_t t = millis();
  static uint32_t avant = t;
  const uint32_t pas = t - avant;          // durée réelle : une lecture lente ne fausse pas les délais
  avant = t;
  if (MODE_SIMULATION) {
    int us[2];
    for (int i = 0; i < 2; i++) us[i] = impulsion(rotors, i, REGLAGES, TABLE, NB_POINTS);
    avancerSimulation(simu, us, pas / 1000.0f);
    entrees = mesurerSimulation(simu);
    force = simu.force;
  } else {
    entrees.boutonOk = digitalRead(BROCHE_ARRET) == LOW;
    entrees.silenceLiaisonMs = dernierPaquetMs ? t - dernierPaquetMs : 100000;
    entrees.hommeMort = hommeMort;
    for (int i = 0; i < 2; i++) {
      noInterrupts();
      const uint32_t p = periode[i], d = dernierPassage[i];
      interrupts();
      entrees.tours[i] = toursMin(p, micros() - d);
    }
    suivreBalance();
    force = grammesParPoint != 0 && t - balanceMs < 1000 ? (brutBalance - zeroBalance) * grammesParPoint * 9.81f / 1000 : ABSENT;
  }

  const Etat etatAvant = rotors.etat;
  etapeRotors(rotors, entrees, REGLAGES, t, pas);
  appliquer();
  if (rotors.etat != etatAvant) {
    if (rotors.etat == Etat::Arret) Serial.printf("!!! ARRÊT : %s. Quand c'est réglé et que tout est immobile : r\n", nomRaison(rotors.raison));
    else Serial.println(nomEtat(rotors.etat));
  }
}

void chaque100ms() {
  if (!MODE_SIMULATION) {
    lirePuissance();
    if (MODE_PLANCHE) {
      suivreHauteur();
      lireGyro();
      rotors.ecartLacet = rotors.etat == Etat::Marche && rotors.consigne > 1500 ? regulerLacet(lacet, rotation, LACET_KP, LACET_KI, 0.1f) : 0;
      if (rotors.etat != Etat::Marche) lacet = Lacet{};
      demanderVitesse(rotors, toursDemandes, REGLAGES);
      if (demandeArmer) {
        demandeArmer = false;
        if (toursDemandes > 100) Serial.println("Potentiomètre à zéro d'abord.");
        else if (rotors.etat == Etat::Arret) rearmer(rotors, entrees, REGLAGES);
        else armer(rotors, entrees, REGLAGES, millis());
      }
    }
  }
  const float watts = entrees.tensionV * entrees.courantA;
  if (present(watts)) energieWh += watts * 0.1 / 3600;
  if (etapeBalayage(balayage, rotors, REGLAGES, millis(), entrees.tours[0], force, watts, entrees.tensionV)) {
    String l = "PALIER;" + String(balayage.palier) + ";" + String(balayage.tours / balayage.n, 0) + ";" + (balayage.nForce ? String(balayage.force / balayage.nForce, 2) : String("")) +
               ";" + String(balayage.watts / balayage.n, 1) + ";" + String(balayage.volts / balayage.n, 2) + ";" + String(entrees.plaqueC, 1);
    l.replace('.', SIGNE_DECIMAL);
    Serial.println(l);
    palierSuivant(balayage, rotors, REGLAGES);
    if (!balayage.palier) Serial.println("Balayage fini : copier les lignes PALIER dans un tableur.");
  }
}

void caseCsv(String& l, double x, int decimales) {
  l += ";";
  if (present(x)) l += String(x, (unsigned)decimales);   // mesure absente : case vide
}
void chaqueSeconde() {
  if (!MODE_SIMULATION) {
    entrees.plaqueC = lireSonde(0);        // conversion lancée une seconde plus tôt
    entrees.moteurC[0] = lireSonde(1);
    entrees.moteurC[1] = lireSonde(2);
    bus18b20.requestTemperatures();
  }
  if (!journal) return;
  String l = String(millis());
  for (float x : entrees.tours) caseCsv(l, x, 0);
  caseCsv(l, entrees.tensionV, 2);
  caseCsv(l, entrees.courantA, 2);
  caseCsv(l, entrees.tensionV * entrees.courantA, 1);
  caseCsv(l, energieWh, 3);
  caseCsv(l, force, 2);
  caseCsv(l, hauteur, 0);
  caseCsv(l, rotation, 1);
  caseCsv(l, entrees.plaqueC, 1);
  for (float x : entrees.moteurC) caseCsv(l, x, 1);
  l.replace('.', SIGNE_DECIMAL);
  Serial.println(l);
}

// ================== CLAVIER ==================
void stop() {
  if (rotors.etat != Etat::Arret && rotors.etat != Etat::Desarme) arreter(rotors, Raison::Demande, millis());
  appliquer();
  balayage = Balayage{};
  Serial.println("ARRÊT demandé.");
}

void executer(const char* l) {
  int n = 0, p = 0;
  float x = 0;
  if (l[0] == '\0' || l[0] == 'x') return stop();
  if (l[0] == 'i') {
    Serial.printf("%s %s | consigne %.0f tr/min | mesuré %.0f / %.0f | %.2f V %.2f A | portance %.2f N | hauteur %.0f mm | rotation %.1f °/s\n", nomEtat(rotors.etat),
                  nomRaison(rotors.raison), rotors.consigne, entrees.tours[0], entrees.tours[1], entrees.tensionV, entrees.courantA, force, hauteur, rotation);
    Serial.printf("Plaque %.1f °C, moteurs %.1f / %.1f °C | bouton %s | télécommande %s | « nan » = pas mesuré\n", entrees.plaqueC, entrees.moteurC[0],
                  entrees.moteurC[1], entrees.boutonOk ? "ok" : "ARRÊT", entrees.silenceLiaisonMs < LIAISON_MAX_MS ? "ok" : "absente");
  } else if (l[0] == 'j') {
    journal = !journal;
    if (journal) Serial.println("temps_ms;tr_min_1;tr_min_2;tension_V;courant_A;puissance_W;energie_Wh;force_N;hauteur_mm;rotation_deg_s;T_plaque;T_m1;T_m2");
  } else if (l[0] == 'r') {
    Serial.println(rearmer(rotors, entrees, REGLAGES) ? "Désarmé. Taper a pour armer." : "Refusé : rotors pas immobiles, ou cause toujours présente.");
  } else if (MODE_SIMULATION && sscanf(l, "z %d", &n) == 1 && n >= 1 && n <= 4) {
    bool* panne[] = {&simu.boutonAppuye, &simu.tachyCoupe, &simu.plaqueChaude, &simu.survitesse};
    *panne[n - 1] = !*panne[n - 1];
    Serial.println(*panne[n - 1] ? "Panne simulée." : "Panne terminée.");
  } else if (sscanf(l, "p %d %d", &n, &p) == 2 && !MODE_SIMULATION && n >= 1 && p >= 1 && p <= 3) {
    DeviceAddress a;
    if (!bus18b20.getAddress(a, n - 1)) return (void)Serial.println("Pas de sonde avec ce numéro.");
    memcpy(adresses[p - 1], a, 8);
    memoire.putBytes("sondes", adresses, sizeof(adresses));
    Serial.println("Enregistré.");
  } else if (l[0] == 'l' && !MODE_SIMULATION) {
    for (int i = 0; i < bus18b20.getDeviceCount(); i++) Serial.printf("  n° %d  %.1f °C\n", i + 1, bus18b20.getTempCByIndex(i));
    Serial.println("Positions : 1 plaque, 2 moteur 1, 3 moteur 2");
  } else if (l[0] == 't' && !MODE_SIMULATION) {
    if (entrees.tours[0] > 0 || millis() - balanceMs > 1000) return (void)Serial.println("Refusé : rotor en marche, ou balance absente.");
    zeroBalance = brutBalance;
    memoire.putInt("zero", zeroBalance);
    Serial.println("Tare faite.");
  } else if (sscanf(l, "c %f", &x) == 1 && !MODE_SIMULATION && x >= 50) {
    const int32_t d = brutBalance - zeroBalance;
    if (abs(d) < 1000 || millis() - balanceMs > 1000) return (void)Serial.println("Refusé : faire la tare, poser la masse, attendre 1 s.");
    grammesParPoint = x / d;
    memoire.putFloat("facteur", grammesParPoint);
    Serial.println("Balance étalonnée.");
  } else if (MODE_PLANCHE) {
    Serial.println("Planche : seule la télécommande fait tourner les rotors. x arrêt, i infos, j journal, r réarmer, l et p sondes.");
  } else if (l[0] == 'a') {
    const Raison refus = armer(rotors, entrees, REGLAGES, millis());
    if (refus != Raison::Aucune) Serial.printf("Armement refusé : %s\n", nomRaison(refus));
    else Serial.println(nomEtat(rotors.etat));
  } else if (sscanf(l, "v %f", &x) == 1) {
    balayage = Balayage{};
    demanderVitesse(rotors, x, REGLAGES);
    Serial.printf("Cible : %.0f tr/min\n", rotors.cible);
  } else if (l[0] == '+' || l[0] == '-') {
    balayage = Balayage{};
    demanderVitesse(rotors, rotors.cible + (l[0] == '+' ? 500 : -500), REGLAGES);
    Serial.printf("Cible : %.0f tr/min\n", rotors.cible);
  } else if (l[0] == 'b' && rotors.etat == Etat::Marche) {
    balayage = Balayage{};
    balayage.palier = 1;
    Serial.println("PALIER;numero;tr_min;portance_N;puissance_W;tension_V;T_plaque");
  } else if (sscanf(l, "u %d", &n) == 1 && rotors.etat == Etat::Marche && n >= US_ARRET && n <= US_MAX) {
    // Essais E1 et E2 : impulsion imposée, par pas de 100 µs au plus vers le haut.
    const int actuelle = rotors.direct ? rotors.direct : US_ARRET;
    if (n > actuelle + 100) return (void)Serial.println("Monter par pas de 100 µs au plus.");
    balayage = Balayage{};
    demanderVitesse(rotors, 0, REGLAGES);
    rotors.direct = n == US_ARRET ? 0 : n;
    Serial.printf("Impulsion : %d µs\n", n);
  } else {
    Serial.println(
      "Entrée ou x          ARRÊT\n"
      "a                    armer            r     après un arrêt : réarmer\n"
      "v 3000 | + | -       vitesse (tr/min) b     balayage de la courbe (6 paliers, ≈ 100 s)\n"
      "u 1200               impulsion imposée, essais E1 et E2\n"
      "t | c 500            tare de la balance | étalonnage avec 500 g\n"
      "l | p 2 1            sondes : liste | la sonde n° 2 est sur la plaque (1), le moteur 1 (2), le moteur 2 (3)\n"
      "i | j                infos | journal chaque seconde");
    if (MODE_SIMULATION) Serial.println("z 1 | 2 | 3 | 4      bouton d'arrêt | tachymètre coupé | plaque chaude | survitesse");
  }
}

void lireClavier() {
  static char ligne[32];
  static size_t n = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n') {
      ligne[n] = '\0';
      n = 0;
      executer(ligne);
    } else if (c != '\r' && n < sizeof(ligne) - 1) {
      ligne[n++] = c;
    }
  }
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  for (int i = 0; i < 2; i++) {            // d'abord : 1 000 µs sur les deux ESC
    ledcAttach(BROCHE_ESC[i], 50, 16);
    ecrireESC(i, US_ARRET);
  }
  pinMode(BROCHE_ARRET, INPUT_PULLUP);
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_BUZZER, OUTPUT);
  Serial.begin(115200);
  delay(300);
  Serial.printf("Hoverboard : %s%s, coupure à %d tr/min. Taper ? pour la liste.\n", MODE_PLANCHE ? "PLANCHE" : "BANC",
                MODE_SIMULATION ? " (SIMULATION, ESC à l'arrêt)" : "", LIMITE_TOURS_MIN);
  if (LIMITE_TOURS_MIN > 6000) Serial.println("⚠️ LIMITE RELEVÉE : essai de survitesse E2 seulement, carter fermé, encadrant présent.");
  if (!MODE_SIMULATION) {
    memoire.begin("hoverboard");
    zeroBalance = memoire.getInt("zero", 0);
    grammesParPoint = memoire.getFloat("facteur", 0);
    if (memoire.getBytesLength("sondes") == sizeof(adresses)) memoire.getBytes("sondes", adresses, sizeof(adresses));
    pinMode(BROCHE_HX_DT, INPUT_PULLUP);
    pinMode(BROCHE_HX_SCK, OUTPUT);
    digitalWrite(BROCHE_HX_SCK, LOW);
    for (int i = 0; i < 2; i++) pinMode(BROCHE_TACHY[i], INPUT);
    attachInterrupt(digitalPinToInterrupt(BROCHE_TACHY[0]), surTachy1, FALLING);
    attachInterrupt(digitalPinToInterrupt(BROCHE_TACHY[1]), surTachy2, FALLING);
    Wire.begin(21, 22);
    Wire.setClock(400000);
    Wire.setTimeOut(20);
    bus18b20.begin();
    bus18b20.setWaitForConversion(false);
    bus18b20.requestTemperatures();
    if (MODE_PLANCHE) {
      telemetreOk = telemetre.begin();
      if (!telemetreOk) Serial.println("Capteur de hauteur VL6180X absent.");
      Wire.beginTransmission(0x68);        // réveil du MPU-6050
      Wire.write(0x6B);
      Wire.write(0x00);
      Wire.endTransmission();
      delay(100);
      float somme = 0;                     // zéro du gyroscope : la planche doit être immobile
      for (int i = 0; i < 50; i++) {
        lireGyro();
        somme += rotation;
        delay(5);
      }
      zeroGyro = present(somme) ? somme / 50 : 0;
      WiFi.mode(WIFI_STA);
      if (esp_now_init() != ESP_OK || esp_now_register_recv_cb(surPaquet) != ESP_OK) Serial.println("ESP-NOW ne démarre pas.");
    }
  }
  // Chien de garde : bloqué 1 s, l'ESP32 redémarre. Sans signal, les ESC s'arrêtent.
  const esp_task_wdt_config_t garde = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static unsigned long t5 = 0, t100 = 0, t1000 = 0;
  const unsigned long m = millis();
  if (m - t5 >= 5) {
    t5 = m;
    chaque5ms();
  }
  if (m - t100 >= 100) {
    t100 = m;
    chaque100ms();
  }
  if (m - t1000 >= 1000) {
    t1000 = m;
    chaqueSeconde();
  }
  lireClavier();
  const bool actif = rotors.etat == Etat::Armement || rotors.etat == Etat::Marche;
  digitalWrite(BROCHE_LED, actif ? m % 200 < 100 : rotors.etat == Etat::Arret);
  digitalWrite(BROCHE_BUZZER, !MODE_SIMULATION && rotors.etat == Etat::Armement && m % 500 < 100);
}
