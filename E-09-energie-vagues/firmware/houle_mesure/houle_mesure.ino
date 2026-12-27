/*
  LA MESURE DE LA HOULE (projet E-09) · ESP32 DevKit
  Mesure la puissance du générateur linéaire selon la hauteur des vagues : au banc, en bassin, puis en mer.

  Fichiers :
    vagues.h      la logique, testée sans carte (tests/)
    config.h      réglages

  ⚠️ L'ESP32 est alimenté par sa batterie USB, JAMAIS par le générateur.
  ⚠️ En mer : règles du README, rubrique 13 (gilets, 3 personnes, personne dans l'eau). Le moteur est interdit en mode MER.
  ⚠️ 10 kΩ entre GPIO 13 (EN du BTS7960) et la masse : moteur coupé tant que le programme ne tourne pas.

  Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature (et VL53L1X de Pololu si AVEC_VL53L1X).
  Moniteur série : 115200 bauds. Taper ? pour la liste des commandes.
*/
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Preferences.h>
#include <SD.h>
#include <SPI.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "vagues.h"
#if AVEC_VL53L1X
#include <VL53L1X.h>
VL53L1X laser;
#endif

const int BROCHE_SD = 5, BROCHE_TRIG = 26, BROCHE_ECHO = 27, BROCHE_SONDE = 4, BROCHE_HX_DATA = 32, BROCHE_HX_SCK = 33;
const int BROCHE_RPWM = 25, BROCHE_LPWM = 14, BROCHE_EN = 13, BROCHE_HALL = 34, BROCHE_REPERE = 35, BROCHE_LED = 2;
const uint8_t INA = 0x40, HORLOGE = 0x68;

enum Mode : uint8_t { BANC, BASSIN, MER };
const char* const NOM_MODE[] = {"BANC", "BASSIN", "MER"};
Mode mode = BANC;
Moteur moteur;
Analyse analyse;
Energie total, vagueEnCours;                               // séance, vague en cours
Classes classes;
Preferences memoire;
OneWire fil(BROCHE_SONDE);
DallasTemperature sondes(&fil);

float volts = ABSENT, amperes = ABSENT, distance = ABSENT, positionMm = ABSENT, forceN = ABSENT, temperature = ABSENT;
float resistance = ABSENT, pointsParN = HX711_PAR_N;
long tare = 0, dernierHx = 0;
bool carteOk = false, repere = false;
char fichier[16] = "";

// ================== MOTEUR ==================
/** LA SEULE fonction qui commande le moteur. */
void appliquerMoteur() {
  if (mode == MER && moteur.marche) arreter(moteur, Arret::Clavier);
  digitalWrite(BROCHE_LED, moteur.marche);
  if (MODE_SIMULATION) return;
  if (!moteur.marche) digitalWrite(BROCHE_EN, LOW);
  ledcWrite(BROCHE_RPWM, (uint32_t)(moteur.pourcent * 2.55f));
  if (moteur.marche) digitalWrite(BROCHE_EN, HIGH);
}
volatile uint32_t toursVus = 0, tourVuMs = 0;
void IRAM_ATTR surHall() {
  const uint32_t ms = millis();
  if (ms - tourVuMs < 200) return;
  tourVuMs = ms;
  toursVus = toursVus + 1;
}

// ================== CAPTEURS ==================
bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* d, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (uint8_t i = 0; i < n; i++) d[i] = Wire.read();
  return true;
}
void lireIna226() {                                        // moyenne de 4 × 2 × 1,1 ms = 8,8 ms : une valeur neuve toutes les 10 ms
  uint8_t c[2], s[2], b[2];
  volts = amperes = ABSENT;
  if (!lireI2C(INA, 0, c, 2)) return;
  if ((c[0] << 8 | c[1]) != 0x4327) {
    Wire.beginTransmission(INA);
    Wire.write(0);
    Wire.write(0x43);
    Wire.write(0x27);
    Wire.endTransmission();
    return;
  }
  if (!lireI2C(INA, 1, s, 2) || !lireI2C(INA, 2, b, 2)) return;
  amperes = (int16_t)(s[0] << 8 | s[1]) * 2.5e-6f / SHUNT_OHM;
  volts = (b[0] << 8 | b[1]) * 1.25e-3f;
}

volatile uint32_t echoDebut = 0, echoUs = 0;
volatile bool echoRecu = false;
void IRAM_ATTR surEcho() {
  if (digitalRead(BROCHE_ECHO)) {
    echoDebut = micros();
  } else {
    echoUs = micros() - echoDebut;
    echoRecu = true;
  }
}
void declencherSonar() {
  echoRecu = false;
  digitalWrite(BROCHE_TRIG, HIGH);
  delayMicroseconds(15);
  digitalWrite(BROCHE_TRIG, LOW);
}

/** HX711 : lit la valeur si elle est prête (80 par seconde). */
void lireForce() {
  static uint32_t derniereMs = 0;
  if (digitalRead(BROCHE_HX_DATA) == HIGH) {
    if (millis() - derniereMs > 500) forceN = ABSENT;
    return;
  }
  static portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
  uint32_t v = 0;
  portENTER_CRITICAL(&verrou);                             // une impulsion de plus de 60 µs endort le HX711
  for (int i = 0; i < 25; i++) {                           // 24 bits + 1 : gain 128
    digitalWrite(BROCHE_HX_SCK, HIGH);
    delayMicroseconds(1);
    if (i < 24) v = v << 1 | digitalRead(BROCHE_HX_DATA);
    digitalWrite(BROCHE_HX_SCK, LOW);
    delayMicroseconds(1);
  }
  portEXIT_CRITICAL(&verrou);
  dernierHx = (int32_t)(v << 8) >> 8;
  derniereMs = millis();
  forceN = (dernierHx - tare) / pointsParN;
}

String horodatage() {                                      // « 2027-02-14 07:30:05 », vide sans DS3231
  uint8_t d[7];
  if (MODE_SIMULATION || !lireI2C(HORLOGE, 0, d, 7)) return "";
  const auto bcd = [](uint8_t x) { return (x >> 4) * 10 + (x & 15); };
  char t[24];
  snprintf(t, sizeof(t), "20%02d-%02d-%02d %02d:%02d:%02d", bcd(d[6]), bcd(d[5] & 0x1F), bcd(d[4]), bcd(d[2] & 0x3F), bcd(d[1]), bcd(d[0]));
  return t;
}
void reglerHorloge(const char* l) {
  int a, mo, j, h, mi;
  if (sscanf(l, "h %d-%d-%d %d:%d", &a, &mo, &j, &h, &mi) != 5 || a < 2026 || a > 2099 || mo < 1 || mo > 12 || j < 1 || j > 31 || h < 0 || h > 23 || mi < 0 || mi > 59) return (void)Serial.println("Exemple : h 2027-02-14 07:30");
  const auto bcd = [](int x) { return (uint8_t)((x / 10) << 4 | x % 10); };
  Wire.beginTransmission(HORLOGE);
  for (int v : {0, 0, (int)bcd(mi), (int)bcd(h), 1, (int)bcd(j), (int)bcd(mo), (int)bcd(a - 2000)}) Wire.write((uint8_t)v);
  Serial.println(Wire.endTransmission() == 0 ? "Horloge réglée : " + horodatage() : String("DS3231 muet."));
}

// ================== CARTE SD : écrite par une tâche à part ==================
/*
  Une écriture sur carte SD peut bloquer 200 ms : la mesure à 100 Hz ne doit pas attendre.
*/
QueueHandle_t blocs;
String tampon;
void ecrireCarte(void*) {
  String* bloc;
  while (true) {
    if (xQueueReceive(blocs, &bloc, portMAX_DELAY) != pdTRUE) continue;
    if (carteOk) {
      File f = SD.open(fichier, FILE_APPEND);
      if (!f || f.print(*bloc) != bloc->length()) {
        carteOk = false;
        Serial.println("!!! Carte SD perdue : la séance n'est plus enregistrée.");
      }
      if (f) f.close();
    }
    delete bloc;
  }
}
void envoyerTampon() {
  if (!tampon.length() || !fichier[0]) return;
  String* bloc = new String(tampon);
  tampon = "";
  if (xQueueSend(blocs, &bloc, 0) != pdTRUE) {
    delete bloc;
    Serial.println("Carte SD trop lente : 1 s perdue.");
  }
}
void champ(float x, int decimales) {                       // « ;valeur », vide si la mesure manque
  tampon += ';';
  if (!mesure(x)) return;
  String v(x, decimales);
  v.replace('.', SIGNE_DECIMAL);
  tampon += v;
}

// ================== SÉANCE ==================
void nouvelleSeance() {
  envoyerTampon();
  delay(300);                                              // la tâche finit d'écrire l'ancien fichier
  total = vagueEnCours = Energie{};
  analyse = Analyse{};
  classes = Classes{};
  classes.largeur = mode == MER ? 0.05f : 0.01f;           // classes de 5 cm en mer, 1 cm en bassin
  if (!carteOk) carteOk = SD.begin(BROCHE_SD, SPI, 4000000);
  fichier[0] = '\0';
  if (carteOk) {
    for (int k = 0; k < 1000; k++) {
      snprintf(fichier, sizeof(fichier), "/houle%03d.csv", k);
      if (!SD.exists(fichier)) break;
    }
  }
  char r[12] = "?";
  if (mesure(resistance)) snprintf(r, sizeof(r), "%.0f", resistance);
  tampon = "# mode " + String(NOM_MODE[mode]) + " ; R = " + r + " ohms ; debut " + horodatage() + "\ntemps_ms;V;I_A;P_W;E_J;distance_eau_m;position_mm;force_N;frequence_Hz;moteur_pct;T_C;repere\n";
  Serial.printf("Nouvelle séance, mode %s, R = %s ohms, %s\n", NOM_MODE[mode], r, carteOk ? fichier : "PAS DE CARTE SD");
}
void bilan() {
  const ResumeVagues v = resumer(analyse);
  Serial.printf("SÉANCE %s : %.0f s, %.3f W en moyenne, %.2f W au plus, %.1f J, %.2f V efficaces\n", NOM_MODE[mode], total.secondes, moyenneW(total), total.pMax, total.joules, tensionEfficace(total));
  if (mesure(volts) && mesure(resistance) && mesure(amperes) && amperes > 0.02f && fabsf(volts / amperes / resistance - 1) > 0.15f)
    Serial.printf("  Attention : V/I = %.0f ohms, mais R annoncée = %.0f. Taper r avec la bonne valeur.\n", volts / amperes, resistance);
  if (mode == BANC || !v.n) return;
  const float transportee = mode == MER ? vagueMer(v.tiers, v.periode) : vagueReguliere(v.moyenne, v.periode);
  Serial.printf("  %d vagues : H moyenne %.1f cm, H1/3 %.1f cm, période %.2f s ; vague : %.1f W par mètre (formule)\n", v.n, v.moyenne * 100, v.tiers * 100, v.periode, transportee);
  Serial.println("  hauteur_cm;vagues;P_moyenne_W");
  for (int k = 0; k < NB_CLASSES; k++)
    if (classes.vagues[k]) Serial.printf("  %.0f-%.0f%s;%d;%.3f\n", k * classes.largeur * 100, (k + 1) * classes.largeur * 100, k == NB_CLASSES - 1 ? " et plus" : "", classes.vagues[k], classes.joules[k] / classes.secondes[k]);
}

// ================== CLAVIER ==================
void executer(const char* l) {
  float x = 0;
  if ((l[0] == 'b' || l[0] == 's' || l[0] == 'm') && !l[1]) {
    arreter(moteur, Arret::Clavier);
    mode = l[0] == 'b' ? BANC : l[0] == 's' ? BASSIN : MER;
    nouvelleSeance();
  } else if (sscanf(l, "f %f", &x) == 1) {
    if (mode == MER) Serial.println("Pas de moteur en mode MER.");
    else if (demarrer(moteur, x, millis())) Serial.printf("Moteur : %.2f Hz. x pour arrêter.\n", x);
    else Serial.println("De 0.2 à 1.0 Hz.");
  } else if (l[0] == 'x') {
    arreter(moteur, Arret::Clavier);
    Serial.println("Moteur arrêté.");
  } else if (sscanf(l, "r %f", &x) == 1 && x > 0) {
    resistance = x;
    nouvelleSeance();                                      // une résistance = une séance : pas de mélange dans les moyennes
  } else if (l[0] == 'n') {
    bilan();
    nouvelleSeance();
  } else if (l[0] == 't') {
    tare = dernierHx;
    Serial.println("Force remise à zéro.");
  } else if (sscanf(l, "e %f", &x) == 1 && x > 0) {        // masse connue accrochée, après t
    if (abs(dernierHx - tare) < 1000) return (void)Serial.println("Taper t à vide, accrocher la masse, puis e et sa valeur en kg.");
    pointsParN = (dernierHx - tare) / (x * 9.81f);
    memoire.putFloat("hx", pointsParN);
    Serial.printf("Étalonnage : %.0f points par newton\n", pointsParN);
  } else if (l[0] == 'h') {
    reglerHorloge(l);
  } else if (l[0] == 'i') {
    const auto dit = [](float v) { return mesure(v) ? "ok" : "ABSENT"; };
    Serial.printf("%s, mode %s | INA226 %s, sonar %s, laser %s, force %s, sonde %s, carte SD %s | %s\n", MODE_SIMULATION ? "SIMULATION" : "vrai montage", NOM_MODE[mode], dit(volts), dit(distance),
                  AVEC_VL53L1X ? dit(positionMm) : "non installé", dit(forceN), dit(temperature), carteOk ? "ok" : "ABSENTE", horodatage().c_str());
    Serial.printf("%.2f V, %.3f A | eau à %.3f m | force %.1f N | moteur %.0f %%, %.2f Hz (demandé %.2f) %s\n", volts, amperes, distance, forceN, moteur.pourcent, moteur.frequence, moteur.cible, nomArret(moteur.raison));
    bilan();
  } else {
    Serial.println("b banc | s bassin | m mer | f 0.7 moteur (Hz) | x arrêt | r 47 résistance (ohms) | n nouvelle séance | i infos et bilan");
    Serial.println("t tare de la force | e 2.0 étalonner avec 2 kg | h 2027-02-14 07:30 régler l'horloge");
  }
}
void lireClavier() {
  static char l[32];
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

// ================== SIMULATION ==================
void simuler(float dt) {                                   // vagues de 7 cm, 1 s ; générateur de 0,8 W sur 42 ohms
  static float phase = 0, manivelle = 0;
  const float t = millis() / 1000.0f;
  distance = 0.8f - 0.035f * sinf(6.2832f * t);
  manivelle += moteur.pourcent / 100 * FREQUENCE_PLEINE * 0.9f * dt;
  if (manivelle >= 1) {
    manivelle -= 1;
    toursVus = toursVus + 1;
    tourVuMs = millis();
  }
  phase = mode == BANC ? manivelle : t;
  const float amplitude = mode == BANC ? moteur.pourcent / 100 * 11 : 5;
  volts = amplitude * fabsf(sinf(6.2832f * phase));
  amperes = volts / (mesure(resistance) ? resistance : 42);
  forceN = 14 * cosf(6.2832f * phase);
  temperature = 30;
}

void setup() {
  digitalWrite(BROCHE_EN, LOW);                            // d'abord : moteur coupé
  pinMode(BROCHE_EN, OUTPUT);
  pinMode(BROCHE_LPWM, OUTPUT);
  digitalWrite(BROCHE_LPWM, LOW);
  ledcAttach(BROCHE_RPWM, 20000, 8);
  ledcWrite(BROCHE_RPWM, 0);
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_TRIG, OUTPUT);
  pinMode(BROCHE_ECHO, INPUT);
  pinMode(BROCHE_HX_DATA, INPUT_PULLUP);                   // absent = jamais prêt
  pinMode(BROCHE_HX_SCK, OUTPUT);
  digitalWrite(BROCHE_HX_SCK, LOW);
  pinMode(BROCHE_REPERE, INPUT);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Houle E-09 : SIMULATION, moteur jamais commandé." : "Houle E-09 : vrai montage.");
  memoire.begin("houle", false);
  pointsParN = memoire.getFloat("hx", HX711_PAR_N);
  Wire.begin(21, 22, 400000);
  Wire.setTimeOut(5);
  SPI.begin(18, 19, 23, -1);
  blocs = xQueueCreate(4, sizeof(String*));
  xTaskCreatePinnedToCore(ecrireCarte, "carte", 6144, nullptr, 1, nullptr, 0);
  if (!MODE_SIMULATION) {
    sondes.begin();
    sondes.setWaitForConversion(false);
    sondes.requestTemperatures();
    pinMode(BROCHE_HALL, INPUT);
    attachInterrupt(digitalPinToInterrupt(BROCHE_HALL), surHall, FALLING);
    attachInterrupt(digitalPinToInterrupt(BROCHE_ECHO), surEcho, CHANGE);
#if AVEC_VL53L1X
    laser.setTimeout(500);                                 // sans cela, un capteur bloqué figerait le démarrage
    if (laser.init()) {
      laser.setDistanceMode(VL53L1X::Short);
      laser.setMeasurementTimingBudget(20000);
      laser.startContinuous(20);
    }
#endif
  }
  nouvelleSeance();
  // Chien de garde : boucle bloquée 2 s → redémarrage, moteur coupé.
  const esp_task_wdt_config_t garde = {.timeout_ms = 2000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
  Serial.println("Taper ?");
}

void loop() {
  static uint32_t electriqueUs = micros(), sonarMs = 0, ligneMs = 0, lentMs = 0, toursTraites = 0;
  static Energie ligne;                                    // moyenne entre deux lignes du fichier
  static bool marchait = false;
  const uint32_t ms = millis();

  const uint32_t us = micros();
  if (us - electriqueUs >= 10000) {                        // 100 Hz
    const float dt = (us - electriqueUs) * 1e-6f;
    electriqueUs = us;
    if (MODE_SIMULATION) simuler(dt);
    else lireIna226();
    for (Energie* e : {&total, &vagueEnCours, &ligne}) ajouterPuissance(*e, volts, amperes, dt);
    if (toursVus != toursTraites) {
      toursTraites = toursVus;
      surTourMoteur(moteur, tourVuMs);
    }
    suivreMoteur(moteur, forceN, FREQUENCE_PLEINE, millis(), dt);
    appliquerMoteur();
    if (marchait && !moteur.marche && moteur.raison != Arret::Clavier) Serial.printf("!!! MOTEUR ARRÊTÉ : %s\n", nomArret(moteur.raison));
    marchait = moteur.marche;
  }
  if (!MODE_SIMULATION && mode == BANC) lireForce();
#if AVEC_VL53L1X
  if (!MODE_SIMULATION) {
    static uint32_t laserMs = 0;
    if (laser.dataReady() && laser.last_status == 0) {
      const uint16_t d = laser.read(false);
      positionMm = laser.last_status == 0 && laser.ranging_data.range_status == VL53L1X::RangeValid ? d : ABSENT;
      laserMs = millis();
    } else if (millis() - laserMs > 500) positionMm = ABSENT;  // laser débranché : ne pas garder l'ancienne position
  }
#endif

  if (ms - sonarMs >= 100) {                               // hauteur d'eau : 10 Hz
    const float dt = (ms - sonarMs) * 1e-3f;
    sonarMs = ms;
    if (!MODE_SIMULATION) {
      distance = echoRecu ? distanceEcho(echoUs, TEMPERATURE_AIR) : ABSENT;
      if (mode != BANC) declencherSonar();
    }
    Vague v;
    if (mode != BANC && ajouterDistance(analyse, distance, dt, mode == MER ? 0.03f : 0.005f, mode == MER ? 60 : 20, v)) {
      if (vagueEnCours.secondes < 2 * v.periode)           // sinon une vague a été manquée : on ne sait pas à qui attribuer l'énergie
        classer(classes, v.hauteur, vagueEnCours.joules, vagueEnCours.secondes);
      vagueEnCours = Energie{};
    }
  }
  if (digitalRead(BROCHE_REPERE) == LOW && !MODE_SIMULATION) repere = true;
  if (ms - ligneMs >= 50) {                                // 20 lignes par seconde
    ligneMs = ms;
    tampon += String(ms);
    const float p = moyenneW(ligne), v = tensionEfficace(ligne);
    champ(v, 3);
    champ(v > 0.001f ? p / v : p, 4);
    champ(p, 4);
    champ(total.joules, 2);
    champ(distance, 4);
    champ(positionMm, 0);
    champ(forceN, 2);
    champ(moteur.frequence, 3);
    champ(moteur.pourcent, 0);
    champ(temperature, 1);
    tampon += repere ? ";X\n" : ";\n";
    repere = false;
    ligne = Energie{};
  }
  if (ms - lentMs >= 1000) {
    lentMs = ms;
    envoyerTampon();
    if (!carteOk) tampon = "";
    if (!MODE_SIMULATION) {
      const float t = sondes.getTempCByIndex(0);
      temperature = t < -50 || t == 85.0f ? ABSENT : t;
      sondes.requestTemperatures();
    }
  }
  lireClavier();
  delay(1);
}
