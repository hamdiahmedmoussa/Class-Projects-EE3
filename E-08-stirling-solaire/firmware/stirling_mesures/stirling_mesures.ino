/*
  L'ENREGISTREUR DU MOTEUR STIRLING SOLAIRE (projet E-08) · ESP32 DevKit
  Mesure températures, vitesse, diagramme p-V et puissance ; sonne quand il faut DÉFOCALISER.

  Fichiers :
    mesures.h     les calculs, testés sans carte (tests/)
    config.h      réglages

  ⚠️ Ce programme ne commande RIEN : quand il sonne, c'est une PERSONNE qui tourne la parabole.
  ⚠️ Essais au soleil : encadrant présent, lunettes de soudage teinte 10 minimum, personne à moins de 3 m du foyer.

  Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature, Adafruit SSD1306, Adafruit GFX.
  Moniteur série : 115200 bauds. Taper ? pour la liste des commandes.
*/
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Preferences.h>
#include <SD.h>
#include <SPI.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "mesures.h"

const int BROCHES_TC[3] = {5, 16, 17}, BROCHE_SD = 13, BROCHE_SONDES = 4;
const int BROCHE_INDEX = 27, BROCHE_BUZZER = 25, BROCHE_REPERE = 26;
const uint8_t BROCHES_ADC[2] = {34, 35};                   // pression, angle
constexpr uint32_t POINTS_PAR_S = 2000;                    // 240 points par tour à 500 tr/min, chacun moyenne de 20 mesures
constexpr float RETARD_PRESSION_S = 1.0e-3f;               // MPX4250AP
constexpr float RETARD_ANGLE_S = 0.29e-3f;                 // AS5600, filtre rapide
constexpr int NB_POINTS = 2400;                            // 1,2 s

OneWire fil(BROCHE_SONDES);
DallasTemperature sondes(&fil);
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
Preferences memoire;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
Index indexVolant;
Surveillance surveillance;

float tc[3] = {ABSENT, ABSENT, ABSENT};                    // tête chaude, foyer ou calorimètre, paroi froide
float ds[5] = {ABSENT, ABSENT, ABSENT, ABSENT, ABSENT};
float trMin = 0, volts = ABSENT, amperes = ABSENT, celluleMA = ABSENT;
float travailJ = ABSENT, pressionMin = ABSENT, pressionMax = ABSENT;
float debitLMin = ABSENT, zeroAngle = 0;
bool codeurOk = MODE_SIMULATION, ecranOk = false, carteOk = false, journalActif = false, enChauffe = false;
bool repere = false;
char fichier[16] = "";

// ================== INDEX ==================
void IRAM_ATTR surAimant() {
  portENTER_CRITICAL_ISR(&verrou);
  surIndex(indexVolant, micros());
  portEXIT_CRITICAL_ISR(&verrou);
}

// ================== PRESSION ET ANGLE (2 000 points par seconde) ==================
struct Point { uint16_t pressionMv, angleMv; };
Point points[NB_POINTS];
volatile int nbPoints = NB_POINTS;                         // NB_POINTS = capture terminée
volatile float pressionMv = 0, angleMv = 0;                // dernières valeurs, pour l'affichage et le zéro
TaskHandle_t tacheAdc;
void ARDUINO_ISR_ATTR surAdc() {
  BaseType_t reveil = pdFALSE;
  if (tacheAdc) vTaskNotifyGiveFromISR(tacheAdc, &reveil);
  portYIELD_FROM_ISR(reveil);
}
void boucleAdc(void*) {
  adc_continuous_result_t* r = nullptr;
  while (true) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if (!analogContinuousRead(&r, 0)) continue;
    pressionMv = r[0].avg_read_mvolts;
    angleMv = r[1].avg_read_mvolts;
    const int n = nbPoints;
    if (n < NB_POINTS) {
      points[n] = {(uint16_t)max(0, r[0].avg_read_mvolts), (uint16_t)max(0, r[1].avg_read_mvolts)};
      nbPoints = n + 1;
    }
  }
}
/** AS5600 réglé sur 10-90 % de 3,3 V : au-dessus de 3,1 V, l'ADC de l'ESP32 sature et les 20 derniers degrés seraient perdus. */
float angleBrut(float mV) { return (mV - 330) / 2640 * DEUX_PI; }

/** Calcule ∮ p dV sur la capture terminée (environ 10 tours). enregistrer : écrit aussi un fichier sur la carte. */
void analyserCycle(bool enregistrer) {
  static Cycle c;
  c = Cycle{};
  pressionMin = pressionMax = travailJ = ABSENT;
  if (trMin < 60 || !codeurOk) return;
  const float omega = trMin / 60 * DEUX_PI;
  // Le codeur et le capteur de pression ne réagissent pas à la même vitesse : on recale l'angle.
  const float correction = omega * (RETARD_ANGLE_S - RETARD_PRESSION_S);
  const float pasMax = 3 * omega / POINTS_PAR_S + 0.05f;
  File f;
  if (enregistrer && carteOk) {
    char nom[20];
    for (int k = 0; k < 1000; k++) {
      snprintf(nom, sizeof(nom), "/pv%03d.csv", k);
      if (!SD.exists(nom)) break;
    }
    f = SD.open(nom, FILE_WRITE);
    f.printf("angle_deg;pression_kPa;volume_cm3\n");
    Serial.printf("Cycle : %s\n", nom);
  }
  for (const Point& p : points) {
    const float brut = angleBrut(p.angleMv) - zeroAngle;
    const float sens = c.avance < 0 ? -1 : 1;
    const float angle = replier(brut + sens * correction), kPa = pressionKPa(p.pressionMv);
    ajouter(c, angle, kPa, pasMax);
    if (mesure(kPa)) {
      if (!(pressionMin <= kPa)) pressionMin = kPa;
      if (!(pressionMax >= kPa)) pressionMax = kPa;
    }
    if (f && mesure(kPa)) f.printf("%.1f;%.2f;%.3f\n", angle * 57.29578f, kPa, volume(angle, BIELLE_M) * 1e6f);
  }
  if (f) f.close();
  travailJ = travailIndique(c, BIELLE_M);
}
void simulerCycle() {                                      // boucle de 1 J, moteur à 480 tr/min
  for (int i = 0; i < NB_POINTS; i++) {
    const float a = replier(i * 8.0f / POINTS_PAR_S * DEUX_PI);
    const float kPa = 101 + 17 * sinf(a) + 18 * cosf(a);
    const float avecRetard = replier(a - 8 * DEUX_PI * (RETARD_ANGLE_S - RETARD_PRESSION_S) + zeroAngle);
    points[i] = {(uint16_t)((0.004f * kPa - 0.04f) * 5000 * 18 / 28), (uint16_t)(330 + avecRetard / DEUX_PI * 2640)};
  }
}

// ================== CAPTEURS LENTS (1 fois par seconde) ==================
uint32_t lireMax31855(int cs) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(cs, LOW);
  delayMicroseconds(1);
  const uint32_t v = SPI.transfer32(0);
  digitalWrite(cs, HIGH);
  SPI.endTransaction();
  return v;
}
bool lireIna(uint8_t adresse, float& v, float& a) {        // INA219, shunt de 0,1 Ω
  v = a = ABSENT;
  uint16_t r[3];
  for (uint8_t i = 0; i < 3; i++) {
    Wire.beginTransmission(adresse);
    Wire.write(i);
    if (Wire.endTransmission() != 0 || Wire.requestFrom(adresse, (uint8_t)2) != 2) return false;
    r[i] = Wire.read() << 8;
    r[i] |= Wire.read();
  }
  if (r[0] != 0x07FF) {                                    // 16 V, ± 40 mV (0,4 A), moyenne de 128 : reglage perdu ou premier passage
    Wire.beginTransmission(adresse);
    Wire.write(0);
    Wire.write(0x07);
    Wire.write(0xFF);
    Wire.endTransmission();
    return false;
  }
  a = (int16_t)r[1] * 1e-5f / 0.1f;
  v = (r[2] >> 3) * 0.004f;
  return true;
}
void lireLents() {
  portENTER_CRITICAL(&verrou);
  const Index x = indexVolant;
  portEXIT_CRITICAL(&verrou);
  trMin = vitesse(x, micros());
  if (MODE_SIMULATION) {
    static float t = 30;
    t += (455 - t) * 0.02f;
    trMin = t > 300 ? 480 : 0;
    tc[0] = t;
    tc[1] = t + 80;
    tc[2] = 45;
    const float eau[5] = {30, 30.9f, 38, 32, 30};
    for (int i = 0; i < 5; i++) ds[i] = eau[i];
    volts = trMin > 0 ? 5 : 0;
    amperes = trMin > 0 ? 0.13f : 0;
    celluleMA = 20;
    return;
  }
  for (int i = 0; i < 3; i++) tc[i] = thermocouple(lireMax31855(BROCHES_TC[i]));
  for (int i = 0; i < 5; i++) {
    const float t = SONDES[i][0] ? sondes.getTempC(SONDES[i]) : ABSENT;
    ds[i] = t < -50 || t == 85.0f ? ABSENT : t;
  }
  sondes.requestTemperatures();                            // prêt pour la seconde suivante
  float rien;
  lireIna(0x40, volts, amperes);
  if (lireIna(0x41, rien, celluleMA)) celluleMA *= 1000;
}

// ================== JOURNAL, ÉCRAN ==================
void ajouterChamp(String& s, float x, int decimales) {     // « ;valeur », vide si la mesure manque
  s += ';';
  if (!mesure(x)) return;
  String v(x, decimales);
  v.replace('.', SIGNE_DECIMAL);
  s += v;
}
const char ENTETE[] = "temps_s;tr_min;T_tete;T_foyer;T_paroi_froide;T_eau_entree;T_eau_sortie;T_culasse;T_air;T_bidon;V;I_mA;P_elec_W;W_indique_J;P_indiquee_W;p_min_kPa;p_max_kPa;Q_rejetee_W;cellule_mA;DNI_W_m2;repere;alarme";
void journal() {
  String s(millis() / 1000);
  ajouterChamp(s, trMin, 0);
  for (float t : tc) ajouterChamp(s, t, 1);
  for (float t : ds) ajouterChamp(s, t, 2);
  ajouterChamp(s, volts, 3);
  ajouterChamp(s, amperes * 1000, 1);
  ajouterChamp(s, volts * amperes, 3);
  ajouterChamp(s, travailJ, 3);
  ajouterChamp(s, travailJ * trMin / 60, 2);
  ajouterChamp(s, pressionMin, 1);
  ajouterChamp(s, pressionMax, 1);
  ajouterChamp(s, chaleurRejetee(debitLMin, ds[0], ds[1]), 0);
  ajouterChamp(s, celluleMA, 2);
  ajouterChamp(s, COEF_DNI > 0 ? celluleMA * COEF_DNI : ABSENT, 0);
  s += repere ? ";X;" : ";;";
  repere = false;
  s += nomAlarme(surveillance.alarme);
  Serial.println(s);
  if (!carteOk) return;
  File f = SD.open(fichier, FILE_APPEND);                  // rouvert à chaque ligne : une coupure ne perd qu'une seconde
  if (!f || !f.println(s)) {
    carteOk = false;
    Serial.println("!!! Carte SD perdue : le journal continue ici seulement.");
  }
  if (f) f.close();
}
void basculerJournal() {
  journalActif = !journalActif;
  if (!journalActif) return (void)Serial.println("Journal arrêté.");
  if (carteOk) {
    for (int k = 0; k < 1000; k++) {
      snprintf(fichier, sizeof(fichier), "/mes%03d.csv", k);
      if (!SD.exists(fichier)) break;
    }
    File f = SD.open(fichier, FILE_WRITE);
    f.println(ENTETE);
    f.close();
    Serial.printf("Journal : %s\n", fichier);
  } else {
    Serial.println("Pas de carte SD : journal ici seulement.");
  }
  Serial.println(ENTETE);
}
void afficher() {
  if (!ecranOk) return;
  ecran.clearDisplay();
  ecran.setCursor(0, 0);
  ecran.setTextSize(2);
  if (defocaliser(surveillance.alarme)) {
    ecran.println("DEFOCALI-");
    ecran.println("SER !");
    ecran.setTextSize(1);
    ecran.println(nomAlarme(surveillance.alarme));
  } else {
    ecran.printf("%.0f C\n%.0f tr/m\n%.2f W\n", tc[0], trMin, volts * amperes);
    ecran.setTextSize(1);
    ecran.print(surveillance.alarme != Alarme::Aucune ? nomAlarme(surveillance.alarme) : journalActif ? "journal" : "");
  }
  ecran.display();
}

// ================== CLAVIER ==================
void executer(const char* l) {
  float x = 0;
  if (l[0] == 'd') {
    basculerJournal();
  } else if (l[0] == 'p') {
    if (trMin < 60) return (void)Serial.println("Le moteur doit tourner (60 tr/min au moins).");
    analyserCycle(true);
    Serial.printf("Travail indiqué %.3f J par tour, %.2f W ; pression de %.1f à %.1f kPa\n", travailJ, travailJ * trMin / 60, pressionMin, pressionMax);
  } else if (sscanf(l, "q %f", &x) == 1 && x >= 0 && x < 20) {
    debitLMin = x;
    memoire.putFloat("debit", x);
    Serial.printf("Débit d'eau : %.2f L/min\n", x);
  } else if (l[0] == 'z') {
    if (trMin > 0) return (void)Serial.println("Moteur arrêté, piston au point mort HAUT, puis z.");
    zeroAngle = angleBrut(angleMv);
    memoire.putFloat("zero", zeroAngle);
    Serial.printf("Zéro de l'angle : %.1f° du codeur\n", zeroAngle * 57.29578f);
  } else if (l[0] == 'c') {                                // essai E3 : taper c au début, puis c à la fin
    static uint32_t debut = 0;
    static float t1 = ABSENT;
    if (!debut) {
      debut = millis();
      t1 = tc[1];
      Serial.printf("Calorimètre : départ à %.1f °C. Retaper c à la fin.\n", t1);
    } else {
      Serial.printf("Calorimètre : %.0f W en moyenne\n", puissanceCalorimetre(t1, tc[1], (millis() - debut) / 1000.0f));
      debut = 0;
    }
  } else if (l[0] == 'o') {
    uint8_t a[8];
    fil.reset_search();
    while (fil.search(a)) {
      Serial.print("Sonde {");
      for (int i = 0; i < 8; i++) Serial.printf("0x%02X%s", a[i], i < 7 ? ", " : "}\n");
    }
  } else if (l[0] == 'i') {
    const auto dit = [](float v) { return mesure(v) ? "ok" : "ABSENT"; };
    Serial.printf("Thermocouples : tête %s, foyer %s, paroi froide %s\n", dit(tc[0]), dit(tc[1]), dit(tc[2]));
    Serial.printf("Eau entrée %s, eau sortie %s, culasse %s, air %s, bidon %s\n", dit(ds[0]), dit(ds[1]), dit(ds[2]), dit(ds[3]), dit(ds[4]));
    Serial.printf("INA219 génératrice %s, cellule %s | pression %.1f kPa | codeur %s, angle %.1f° | carte SD %s | écran %s\n", dit(volts), dit(celluleMA), pressionKPa(pressionMv), codeurOk ? "ok" : "ABSENT",
                  replier(angleBrut(angleMv) - zeroAngle) * 57.29578f, carteOk ? "ok" : "ABSENTE", ecranOk ? "ok" : "ABSENT");
    Serial.printf("%.0f tr/min | tête %.0f °C | %.2f W | alarme : %s\n", trMin, tc[0], volts * amperes, nomAlarme(surveillance.alarme));
  } else {
    Serial.println("d journal | p cycle p-V | q 0.8 débit d'eau (L/min) | z zéro de l'angle | c calorimètre début/fin | o sondes | i infos");
  }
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

void sonner() {                                            // rapide = défocaliser ; lent = attention
  const Alarme a = surveillance.alarme;
  digitalWrite(BROCHE_BUZZER, defocaliser(a) ? (millis() / 150) % 2 : a != Alarme::Aucune ? millis() % 2000 < 100 : LOW);
}

void setup() {
  pinMode(BROCHE_BUZZER, OUTPUT);
  digitalWrite(BROCHE_BUZZER, LOW);
  for (int b : BROCHES_TC) {                               // tous désélectionnés avant d'utiliser le bus SPI
    pinMode(b, OUTPUT);
    digitalWrite(b, HIGH);
  }
  pinMode(BROCHE_SD, OUTPUT);
  digitalWrite(BROCHE_SD, HIGH);
  pinMode(BROCHE_REPERE, INPUT_PULLUP);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Stirling E-08 : SIMULATION, valeurs inventées." : "Stirling E-08 : vrais capteurs.");
  memoire.begin("stirling", false);
  zeroAngle = memoire.getFloat("zero", 0);
  debitLMin = memoire.getFloat("debit", ABSENT);
  SPI.begin(18, 19, 23, -1);
  carteOk = SD.begin(BROCHE_SD, SPI, 4000000);
  Wire.begin(21, 22, 400000);
  Wire.setTimeOut(20);
  Wire.beginTransmission(0x3C);
  ecranOk = Wire.endTransmission() == 0 && ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (ecranOk) ecran.setTextColor(SSD1306_WHITE);
  if (!MODE_SIMULATION) {                                  // AS5600 : filtre rapide, sortie analogique de 10 à 90 %. À refaire à chaque démarrage.
    Wire.beginTransmission(0x36);
    Wire.write(0x07);
    Wire.write(0x03);
    Wire.write(0x10);
    codeurOk = Wire.endTransmission() == 0;
    if (!codeurOk) Serial.println("AS5600 muet sur l'I2C : pas de diagramme p-V (relier SDA et SCL, en plus de la sortie OUT).");
  }
  if (!MODE_SIMULATION) {
    sondes.begin();
    sondes.setWaitForConversion(false);
    sondes.requestTemperatures();
    pinMode(BROCHE_INDEX, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BROCHE_INDEX), surAimant, FALLING);
    xTaskCreatePinnedToCore(boucleAdc, "adc", 3072, nullptr, 15, &tacheAdc, 0);
    analogContinuousSetWidth(12);
    analogContinuousSetAtten(ADC_11db);
    if (!analogContinuous(BROCHES_ADC, 2, 20, POINTS_PAR_S * 40, surAdc) || !analogContinuousStart()) Serial.println("Pression et angle : la mesure rapide ne démarre pas.");
  }
  // Bloqué 5 s → redémarrage : une alarme muette serait dangereuse.
  const esp_task_wdt_config_t garde = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
  Serial.println("Taper ?");
}

void loop() {
  static uint32_t lentMs = 0;
  static Alarme avant = Alarme::Aucune;
  if (digitalRead(BROCHE_REPERE) == LOW) repere = true;
  lireClavier();
  if (millis() - lentMs >= 1000) {
    lentMs = millis();
    lireLents();
    if (MODE_SIMULATION) simulerCycle();
    if (nbPoints >= NB_POINTS || MODE_SIMULATION) {
      analyserCycle(false);
      nbPoints = 0;                                        // nouvelle capture
    }
    if (tc[0] > 100) enChauffe = true;
    else if (tc[0] < 60) enChauffe = false;
    const Alarme a = surveiller(surveillance, tc[0], ds[1], trMin, enChauffe || trMin > 0);
    if (a != avant) {
      avant = a;
      if (a != Alarme::Aucune) Serial.printf("!!! %s%s\n", defocaliser(a) ? "DÉFOCALISER : " : "Attention : ", nomAlarme(a));
    }
    if (journalActif) journal();
    afficher();
  }
  sonner();
  delay(5);
}
