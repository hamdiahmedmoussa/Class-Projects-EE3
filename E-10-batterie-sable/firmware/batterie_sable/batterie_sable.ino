/*
  LA BATTERIE DE SABLE (projet E-10) · ESP32 DevKit
  Chauffe 20 kg de sable, garde la chaleur, la rend par de l'air chaud, et mesure les énergies.

  Fichiers :
    sable.h, simulation.h    la logique, testée sans carte (tests/)
    config.h                 réglages, dont la consigne maximale acceptée

  ⚠️⚠️ Au-dessus de 150 °C : encadrant présent. Jamais de chauffe sans surveillance.
  ⚠️ Le thermostat REX-C100 et l'arrêt d'urgence coupent SANS ce programme. Les vérifier (E0) avant de brancher le fil.
  ⚠️ 10 kΩ vers la masse sur GPIO 21, 22 (relais) et 15 (soufflante) : tout reste coupé tant que le programme ne tourne pas.

  Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature.
  Moniteur série : 115200 bauds. Taper ? pour la liste des commandes.
*/
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Preferences.h>
#include <SD.h>
#include <SPI.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "sable.h"
#include "simulation.h"

const int BROCHES_TC[6] = {4, 13, 14, 25, 26, 27}, BROCHE_SD = 5, BROCHE_SONDES = 32;
const int BROCHE_RX = 16, BROCHE_TX = 17, BROCHE_SENS = 33, BROCHE_RELAIS_A = 22, BROCHE_RELAIS_B = 21;
const int BROCHE_SOUFFLANTE = 15, BROCHE_TACHY = 34, BROCHE_ARRET = 35, BROCHE_LED = 2, BROCHE_CONTACTEUR = 36;

Banc banc;
Entrees e;
SableSimule simule;
MesurePzem pzem;
Preferences memoire;
OneWire fil(BROCHE_SONDES);
DallasTemperature sondes(&fil);
float airEntree = ABSENT;
double fournieJ = 0, rendueJ = 0;
bool circuitA = true, circuitB = false, carteOk = false;
uint32_t demarrage = 0;
volatile uint32_t impulsions = 0;
float tachyHz = 0;
char fichier[16] = "/sable.csv";

// ================== SORTIES ==================
/** LA SEULE fonction qui touche aux relais statiques. Refuse tout hors de CHARGE et MAINTIEN. */
void commanderChauffe() {
  const bool ferme = chauffeEnCours(banc) && relaisFerme(banc.chauffe, millis());
  digitalWrite(BROCHE_LED, banc.etat == Etat::Defaut ? (millis() / 150) % 2 : banc.alerte != Alerte::Aucune ? (millis() / 1000) % 2 : ferme);
  if (MODE_SIMULATION) return;
  digitalWrite(BROCHE_RELAIS_A, ferme && circuitA);
  digitalWrite(BROCHE_RELAIS_B, ferme && circuitB);
}
void commanderSoufflante() {
  if (!MODE_SIMULATION) ledcWrite(BROCHE_SOUFFLANTE, (uint32_t)(constrain(banc.soufflante, 0.0f, 100.0f) * 2.55f));
}
void IRAM_ATTR surTachy() { impulsions = impulsions + 1; }

// ================== CAPTEURS ==================
uint32_t lireMax31855(int cs) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(cs, LOW);
  delayMicroseconds(1);
  const uint32_t v = SPI.transfer32(0);
  digitalWrite(cs, HIGH);
  SPI.endTransaction();
  return v;
}
void envoyerPzem(uint8_t fonction, uint16_t registre, uint16_t valeur) {
  uint8_t t[8] = {1, fonction, (uint8_t)(registre >> 8), (uint8_t)registre, (uint8_t)(valeur >> 8), (uint8_t)valeur, 0, 0};
  const uint16_t crc = crcModbus(t, 6);
  t[6] = crc & 0xFF;
  t[7] = crc >> 8;
  while (Serial2.available()) Serial2.read();
  digitalWrite(BROCHE_SENS, HIGH);                         // émission
  Serial2.write(t, 8);
  Serial2.flush();
  digitalWrite(BROCHE_SENS, LOW);                          // réception
}
/** Lit la réponse à la demande de la seconde d'avant, puis redemande : jamais d'attente. */
void lirePzem() {
  static int muet = 0;
  uint8_t r[32];
  size_t n = 0;
  while (Serial2.available() && n < sizeof(r)) r[n++] = Serial2.read();
  const MesurePzem m = decoderPzem017(r, n);
  if (mesure(m.volts)) {
    pzem = m;
    muet = 0;
  } else if (++muet >= 3) {
    pzem = MesurePzem{};
  }
  envoyerPzem(0x04, 0, 6);
}
void lireCapteurs(float dt) {                              // toutes les secondes
  if (MODE_SIMULATION) {
    avancer(simule, banc.chauffe, banc.soufflante, dt, CAPACITE_J_K);
    for (int i = 0; i < 4; i++) e.t[i] = simule.sable;
    e.t[4] = simule.fil;
    e.t[5] = simule.sortie;
    e.air = airEntree = AIR_SIMULE;
    e.paroi = AIR_SIMULE + (simule.sable - AIR_SIMULE) * 0.08f;
    pzem.watts = simule.puissanceW;
    pzem.volts = 29;
    pzem.amperes = simule.puissanceW / 29;
  } else {
    for (int i = 0; i < 6; i++) e.t[i] = thermocouple(lireMax31855(BROCHES_TC[i])) * GAIN[i] + DECALAGE[i];
    float d[3];
    for (int i = 0; i < 3; i++) {
      const float t = SONDES[i][0] ? sondes.getTempC(SONDES[i]) : ABSENT;
      d[i] = t < -50 || t == 85.0f ? ABSENT : t;
    }
    e.air = d[0];
    airEntree = d[1];
    e.paroi = d[2];
    sondes.requestTemperatures();
    lirePzem();
    tachyHz = impulsions / dt;
    impulsions = 0;
  }
  e.courantA = pzem.amperes;
  if (mesure(pzem.watts)) fournieJ += pzem.watts * dt;
  const float p = puissanceAir(debitAir(banc.soufflante, DEBIT_LS), airEntree, e.t[5]);
  if (banc.etat == Etat::Restitution && mesure(p)) rendueJ += p * dt;
}

// ================== JOURNAL ==================
void champ(String& s, float x, int decimales) {            // « ;valeur », vide si la mesure manque
  s += ';';
  if (!mesure(x)) return;
  String v(x, decimales);
  v.replace('.', SIGNE_DECIMAL);
  s += v;
}
const char ENTETE[] = "demarrage;temps_s;etat;T1;T2;T3;T4;T5;T6;T_air;T_entree;T_paroi;V;A;W;fournie_Wh;stockee_Wh;P_air_W;rendue_Wh;chauffe_pct;soufflante_pct;tachy_Hz;defaut";
void journal(bool auSerie) {
  String s = String(demarrage) + ";" + String(millis() / 1000) + ";" + nomEtat(banc.etat);
  for (int i = 0; i < 6; i++) champ(s, UTILE[i] ? e.t[i] : ABSENT, 1);
  champ(s, e.air, 1);
  champ(s, airEntree, 1);
  champ(s, e.paroi, 1);
  champ(s, pzem.volts, 2);
  champ(s, pzem.amperes, 2);
  champ(s, pzem.watts, 1);
  champ(s, fournieJ / 3600, 1);
  champ(s, stockeeWh(temperatureMoyenne(e), e.air, CAPACITE_J_K), 1);
  champ(s, puissanceAir(debitAir(banc.soufflante, DEBIT_LS), airEntree, e.t[5]), 1);
  champ(s, DEBIT_LS[3] > 0 ? rendueJ / 3600 : ABSENT, 1);
  champ(s, banc.chauffe * 100, 0);
  champ(s, banc.soufflante, 0);
  champ(s, tachyHz, 0);
  s += ';';
  s += banc.etat == Etat::Defaut ? nomRaison(banc.raison) : nomAlerte(banc.alerte);
  if (auSerie) Serial.println(s);
  if (!carteOk) {                                          // carte remise en place : on reprend tout seul
    carteOk = SD.begin(BROCHE_SD, SPI, 4000000);
    if (!carteOk) return;
  }
  const bool nouveau = !SD.exists(fichier);
  File f = SD.open(fichier, FILE_APPEND);
  if (f && nouveau) f.println(ENTETE);
  if (!f || !f.println(s)) {
    carteOk = false;
    Serial.println("!!! Carte SD absente ou pleine : rien n'est enregistré.");
  }
  if (f) f.close();
}

// ================== CLAVIER ==================
bool journalSerie = false;
void infos() {
  Serial.printf("%s | %s %s %s | consigne %.0f °C (maximum accepté %d) | chauffe %.0f %%, circuit %s%s\n", MODE_SIMULATION ? "SIMULATION" : "vrai montage", nomEtat(banc.etat), nomRaison(banc.raison),
                nomAlerte(banc.alerte), banc.consigne, CONSIGNE_MAX, banc.chauffe * 100, circuitA ? "A" : "", circuitB ? "B" : "");
  Serial.printf("cœur %.1f | mi-rayon %.1f | bord %.1f | haut %.1f | FIL %.1f | air sortie %.1f | ambiant %.1f | paroi %.1f °C\n", e.t[0], e.t[1], e.t[2], e.t[3], e.t[4], e.t[5], e.air, e.paroi);
  Serial.printf("%.2f V, %.2f A, %.0f W | fournie %.0f Wh, stockée %.0f Wh, rendue %.0f Wh | soufflante %.0f %% (%.0f Hz) | contacteur %s | carte SD %s\n", pzem.volts, pzem.amperes, pzem.watts, fournieJ / 3600,
                stockeeWh(temperatureMoyenne(e), e.air, CAPACITE_J_K), rendueJ / 3600, banc.soufflante, tachyHz, MODE_SIMULATION || digitalRead(BROCHE_CONTACTEUR) ? "fermé" : "OUVERT", carteOk ? "ok" : "ABSENTE");
}
void executer(const char* l) {
  float x = 0;
  const char* refus = nullptr;
  if (!strcmp(l, "reset")) {
    Serial.println(banc.etat != Etat::Defaut ? "Pas de défaut." : reinitialiser(banc, e) ? "Défaut effacé, chauffe coupée." : "Refusé : la cause est encore là.");
  } else if (sscanf(l, "c %f", &x) == 1) {
    refus = charger(banc, e, x, CONSIGNE_MAX);
    if (!refus) Serial.printf("CHARGE jusqu'à %.0f °C, circuit %s%s. Quelqu'un surveille ?\n", x, circuitA ? "A" : "", circuitB ? "B" : "");
  } else if (l[0] == 'm' && !l[1]) {
    if (!mesure(e.t[0])) refus = "T1 ne répond pas";
    else refus = charger(banc, e, chauffeEnCours(banc) ? min(e.t[0], banc.consigne) : e.t[0], CONSIGNE_MAX);
    if (!refus) Serial.printf("MAINTIEN à %.0f °C\n", banc.consigne);
  } else if (l[0] == 'f' && !l[1]) {
    if (banc.etat == Etat::Defaut) refus = "défaut : taper reset";
    else couper(banc, Etat::Refroidissement);
    if (!refus) Serial.println("REFROIDISSEMENT : chauffe coupée. Boucher le tube.");
  } else if (sscanf(l, "r %f", &x) == 1) {
    refus = restituer(banc, e, x > 0 ? x : 1, 0);
    if (!refus) Serial.printf("RESTITUTION, air à %.0f °C. Sortie d'air loin des personnes !\n", x);
  } else if (sscanf(l, "v %f", &x) == 1) {
    refus = restituer(banc, e, 0, x);
    if (!refus) Serial.printf("RESTITUTION, soufflante à %.0f %%\n", x);
  } else if (l[0] == 'x') {
    if (banc.etat != Etat::Defaut) couper(banc, Etat::Attente);
    Serial.println("Arrêt : chauffe et soufflante coupées.");
  } else if (l[0] == 'a' && l[1] == ' ') {
    if (chauffeEnCours(banc)) refus = "arrêter d'abord la chauffe (x)";
    else if (!strcmp(l, "a A") || !strcmp(l, "a B") || !strcmp(l, "a AB")) {
      circuitA = strchr(l + 2, 'A');
      circuitB = strchr(l + 2, 'B');
      Serial.println("Circuit choisi. T5 doit toucher un fil SOUS TENSION : couche 1 pour A, couche 2 pour B.");
    } else {
      refus = "a A, a B ou a AB";
    }
  } else if (l[0] == 'z') {
    fournieJ = rendueJ = 0;
    memoire.putDouble("fournie", 0);
    memoire.putDouble("rendue", 0);
    Serial.println("Compteurs d'énergie à zéro.");
  } else if (l[0] == 'p') {
    envoyerPzem(0x06, 0x0003, 1);
    Serial.println("PZEM-017 réglé pour un shunt de 50 A (à faire une seule fois).");
  } else if (l[0] == 'o') {
    uint8_t a[8];
    fil.reset_search();
    while (fil.search(a)) {
      Serial.print("Sonde {");
      for (int i = 0; i < 8; i++) Serial.printf("0x%02X%s", a[i], i < 7 ? ", " : "}\n");
    }
  } else if (l[0] == 'j') {
    journalSerie = !journalSerie;
    if (journalSerie) Serial.println(ENTETE);
  } else if (l[0] == 'i') {
    infos();
  } else if (MODE_SIMULATION && sscanf(l, "t %f", &x) == 1) {
    simule.sable = simule.fil = x;
  } else {
    Serial.println("c 150 charge | m maintien | f refroidissement | r 120 air à 120 °C | v 40 soufflante 40 % | x arrêt | reset | i infos");
    Serial.println("a A / a B / a AB circuits | z énergies à zéro | j journal ici | o sondes | p shunt 50 A du wattmètre");
    if (MODE_SIMULATION) Serial.println("Simulation : t 140 température du sable");
  }
  if (refus) Serial.printf("Refusé : %s\n", refus);
}
void lireClavier() {
  static char l[24];
  static size_t n = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      l[n] = '\0';
      if (n) executer(l);
      n = 0;
    } else if (n < sizeof(l) - 1) {
      l[n++] = c;
    }
  }
}

void setup() {
  for (int b : {BROCHE_RELAIS_A, BROCHE_RELAIS_B, BROCHE_SOUFFLANTE, BROCHE_SENS, BROCHE_LED}) {   // d'abord : tout coupé
    digitalWrite(b, LOW);
    pinMode(b, OUTPUT);
  }
  for (int b : BROCHES_TC) {
    pinMode(b, OUTPUT);
    digitalWrite(b, HIGH);
  }
  pinMode(BROCHE_ARRET, INPUT);
  pinMode(BROCHE_CONTACTEUR, INPUT);
  ledcAttach(BROCHE_SOUFFLANTE, 25000, 8);
  ledcWrite(BROCHE_SOUFFLANTE, 0);
  Serial.begin(115200);
  delay(300);
  for (int i = 0; i < 6; i++) e.utile[i] = UTILE[i];
  memoire.begin("sable", false);
  demarrage = memoire.getUInt("demarrage", 0) + 1;         // un nouveau numéro dans le journal = une coupure de courant
  memoire.putUInt("demarrage", demarrage);
  fournieJ = memoire.getDouble("fournie", 0);
  rendueJ = memoire.getDouble("rendue", 0);
  Serial.printf("Batterie de sable E-10 : %s. Démarrage n° %lu, en ATTENTE, chauffe coupée. Taper ?\n", MODE_SIMULATION ? "SIMULATION, relais jamais commandés" : "VRAI MONTAGE", (unsigned long)demarrage);
  SPI.begin(18, 19, 23, -1);
  carteOk = SD.begin(BROCHE_SD, SPI, 4000000);
  if (!MODE_SIMULATION) {
    Serial2.begin(9600, SERIAL_8N2, BROCHE_RX, BROCHE_TX);
    sondes.begin();
    sondes.setWaitForConversion(false);
    sondes.requestTemperatures();
    attachInterrupt(digitalPinToInterrupt(BROCHE_TACHY), surTachy, FALLING);
  }
  const esp_task_wdt_config_t garde = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);                        // bloqué 5 s → redémarrage, chauffe coupée
  enableLoopWDT();
}

void loop() {
  static uint32_t secondeMs = millis(), journalMs = 0, memoireMs = millis();
  static Etat avant = Etat::Attente;
  static Alerte alerteAvant = Alerte::Aucune;
  const uint32_t ms = millis();

  static int appui = 0;                                    // bouton d'arrêt : 3 lectures de suite, pour ignorer les parasites
  appui = !MODE_SIMULATION && digitalRead(BROCHE_ARRET) == LOW ? appui + 1 : 0;
  if (appui == 3 && banc.etat != Etat::Defaut) couper(banc, Etat::Attente);

  if (ms - secondeMs >= 1000) {
    const float dt = (ms - secondeMs) * 1e-3f;
    secondeMs = ms;
    lireCapteurs(dt);
    suivre(banc, e, dt);
  }
  commanderChauffe();
  commanderSoufflante();
  if (banc.etat != avant) {
    avant = banc.etat;
    Serial.printf("%s%s %s\n", banc.etat == Etat::Defaut ? "!!! " : "État : ", nomEtat(banc.etat), nomRaison(banc.raison));
    journal(journalSerie);                                 // chaque changement est daté
  }
  if (banc.alerte != alerteAvant) {
    alerteAvant = banc.alerte;
    if (alerteAvant != Alerte::Aucune) Serial.printf("Attention : %s\n", nomAlerte(alerteAvant));
  }
  if (ms - journalMs >= 10000) {
    journalMs = ms;
    journal(journalSerie);
  }
  if (ms - memoireMs >= 600000) {                          // énergies gardées toutes les 10 min
    memoireMs = ms;
    memoire.putDouble("fournie", fournieJ);
    memoire.putDouble("rendue", rendueJ);
  }
  lireClavier();
  delay(5);
}
