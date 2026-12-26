/*
  LA PISTE QUI RECHARGE (projet E-05) · ESP32-DevKitC
  Allume une seule bobine, celle sous le véhicule, et mesure l'énergie de chaque passage.

  Fichiers :
    route.h, simulation.h    la logique, testée sans carte (tests/)
    paquet_route.h           messages radio, le même fichier que dans vehicule/
    config.h                 réglages

  ⚠️ Aucun objet métallique sur la piste (il chauffe). Pas de porteur de stimulateur cardiaque à côté.
  ⚠️ Essais T2 à T5 et T9 : encadrant présent. L'arrêt d'urgence à coup de poing coupe le bus SANS ce programme.
  ⚠️ IR2184 : SD à 1 = bobine ÉTEINTE. Résistance de 10 kΩ vers 3,3 V sur chaque SD, obligatoire.

  Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature.
  Moniteur série : 115200 bauds. Taper ? pour la liste des commandes.
*/
#include <DallasTemperature.h>
#include <OneWire.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "paquet_route.h"
#include "route.h"
#include "simulation.h"

const int BROCHE_IN = 25, BROCHE_SONDES = 5, BROCHE_ARRET = 15, BROCHE_LED = 2;
const int BROCHES_SD[NB_BOBINES] = {4, 13, 14, 16, 17, 18, 19, 23};
const int BROCHES_HALL[NB_BOBINES] = {34, 35, 36, 39, 32, 33, 26, 27};
const uint8_t INA = 0x40;

Route route;
Mesures m;
Bilan bilan;
float frequence = FREQUENCE_HZ, busV = ABSENT, entreeW = ABSENT, recueJ = ABSENT;
volatile float temperatures[4] = {ABSENT, ABSENT, ABSENT, ABSENT};      // bobine, C1, Lf, ambiante
uint8_t consigne = 60;
bool journalActif = false;
VehiculeSimule simule;
const uint8_t TOUS[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// ================== SORTIES ==================
/** LA SEULE fonction qui touche aux broches SD. Éteint d'abord toutes les autres : jamais deux bobines allumées. */
void activerBobine(int n) {
  static int actuelle = -1;
  if (n == actuelle) return;
  actuelle = n;
  digitalWrite(BROCHE_LED, n > 0);
  if (MODE_SIMULATION) return;
  for (int i = 0; i < NB_BOBINES; i++) if (i != n - 1) digitalWrite(BROCHES_SD[i], HIGH);
  if (n >= 1 && n <= NB_BOBINES) digitalWrite(BROCHES_SD[n - 1], LOW);
}

/** Change la fréquence, bobines éteintes. */
bool reglerFrequence(float f) {
  if (f < 85000 || f > 115000) return false;
  activerBobine(0);
  delayMicroseconds(50);
  frequence = f;
  return MODE_SIMULATION || ledcChangeFrequency(BROCHE_IN, (uint32_t)f, 8);
}

// ================== CAPTEURS HALL ==================
struct Passage { uint8_t n; uint32_t us; };
QueueHandle_t passages;
void IRAM_ATTR surHall(void* arg) {
  const Passage p = {(uint8_t)(intptr_t)arg, (uint32_t)micros()};
  BaseType_t reveil = pdFALSE;
  xQueueSendFromISR(passages, &p, &reveil);
  portYIELD_FROM_ISR(reveil);
}

void traiterPassage(int n, uint32_t us) {
  const bool etaitAllumee = route.bobine > 0;
  if (!surCapteur(route, n, us, millis(), m)) return;
  activerBobine(route.bobine);
  if (route.bobine && !etaitAllumee && !bilan.ouvert) ouvrirBilan(bilan, n, us, recueJ, m.supercondV);
  else if (bilan.ouvert) suivreBilan(bilan, n, us);
}

// ================== RADIO ==================
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
PaquetVehicule recu;
volatile uint32_t recuMs = 0;
volatile bool jamaisRecu = true;
volatile uint32_t paquetsRecus = 0, paquetsPerdus = 0;
void surPaquet(const esp_now_recv_info_t*, const uint8_t* d, int n) {
  if (n != sizeof(PaquetVehicule) || memcmp(d, "VEH", 3) || d[3] != GROUPE) return;
  portENTER_CRITICAL(&verrou);
  const uint16_t avant = recu.numero;
  memcpy(&recu, d, n);
  const uint16_t saut = recu.numero - avant;
  if (!jamaisRecu && saut > 1 && saut < 500) paquetsPerdus = paquetsPerdus + saut - 1;
  paquetsRecus = paquetsRecus + 1;
  recuMs = millis();
  jamaisRecu = false;
  portEXIT_CRITICAL(&verrou);
}
void envoyerPiste() {
  PaquetPiste p = {{'P', 'I', 'S'}, GROUPE, 0, consigne};
  p.ordre = route.defaut != Defaut::Aucun ? 2 : route.finDePiste ? 1 : 0;
  if (!MODE_SIMULATION) esp_now_send(TOUS, (const uint8_t*)&p, sizeof(p));
}

// ================== MESURES ==================
bool ecrireIna(uint8_t registre, uint16_t v) {
  Wire.beginTransmission(INA);
  Wire.write(registre);
  Wire.write(v >> 8);
  Wire.write(v & 0xFF);
  return Wire.endTransmission() == 0;
}
bool lireIna(uint8_t registre, uint16_t& v) {
  Wire.beginTransmission(INA);
  Wire.write(registre);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(INA, (uint8_t)2) != 2) return false;
  v = Wire.read() << 8;
  v |= Wire.read();
  return true;
}

void lireMesures(float dt) {                               // toutes les 10 ms
  if (MODE_SIMULATION) {
    const int n = avancer(simule, route.bobine, dt);
    if (n) traiterPassage(n, micros());
    if (simule.position > (NB_BOBINES + 2) * PAS_M) simule.vitesse = 0;
    busV = 15;
    entreeW = entreeSimulee(simule, route.bobine);
    m.courantA = entreeW / busV;
    m.ageRadioMs = 0;
    m.puissanceRecueW = simule.puissanceW;
    m.supercondV = simule.supercondV;
    recueJ = simule.energieJ;
  } else {
    uint16_t config, shunt, bus;
    if (lireIna(0, config) && lireIna(1, shunt) && lireIna(2, bus)) {
      if (config != 0x3D57) ecrireIna(0, 0x3D57);          // redémarré par un parasite : 32 V, ±320 mV, moyenne de 4
      m.courantA = (int16_t)shunt * 1e-5f / 0.1f;          // shunt de 0,1 Ω
      busV = (bus >> 3) * 0.004f;
      entreeW = busV * m.courantA;
    } else {
      m.courantA = busV = entreeW = ABSENT;
    }
    portENTER_CRITICAL(&verrou);
    const PaquetVehicule p = recu;
    const uint32_t age = jamaisRecu ? 0xFFFFFFFF : millis() - recuMs;
    portEXIT_CRITICAL(&verrou);
    m.ageRadioMs = age;
    const bool frais = age <= RADIO_MAX_MS;
    m.puissanceRecueW = frais ? p.puissanceW : ABSENT;
    m.supercondV = frais ? p.supercondV : ABSENT;
    if (frais) recueJ = p.energieJ;
  }
  if (bilan.ouvert && mesure(entreeW)) bilan.entreeJ += entreeW * dt;
}

/** Tâche à part : lire une sonde prend ≈ 10 ms, trop long pour la boucle qui commute les bobines. */
void lireSondes(void*) {
  static OneWire fil(BROCHE_SONDES);
  static DallasTemperature sondes(&fil);
  sondes.begin();
  sondes.setWaitForConversion(false);
  while (true) {
    sondes.requestTemperatures();
    vTaskDelay(pdMS_TO_TICKS(1000));
    for (int i = 0; i < 4; i++) {
      const float t = sondes.getTempCByIndex(i);
      temperatures[i] = t < -50 || t == 85.0f ? ABSENT : t;             // −127 = absente ; 85 = pas encore mesuré
    }
  }
}

// ================== BALAYAGE DE FRÉQUENCE (essai T2) ==================
struct Balayage { bool actif = false; int bobine = 1; float f = 85000; uint32_t debutMs = 0; double entree = 0, recue = 0; int n = 0; float meilleureF = 0, meilleureW = 0; } balayage;
void imprimer(float x, int decimales) {                    // case vide si la mesure manque
  if (!mesure(x)) return;
  char t[20];
  snprintf(t, sizeof(t), "%.*f", decimales, x);
  for (char* c = t; *c; c++) if (*c == '.') *c = SIGNE_DECIMAL;
  Serial.print(t);
}
void ligne(std::initializer_list<float> valeurs, int decimales) {
  bool premier = true;
  for (float v : valeurs) {
    if (!premier) Serial.print(';');
    premier = false;
    imprimer(v, decimales);
  }
  Serial.println();
}
void demarrerBalayage(int bobine) {
  if (!mesure(busV) || (busV > BUS_MAX_BALAYAGE_V && !MODE_SIMULATION)) {
    Serial.println("Balayage refusé : régler le bus à 6 V (essai T2).");
    return;
  }
  balayage = Balayage{};
  balayage.bobine = bobine;
  reglerFrequence(balayage.f);
  changerMode(route, Mode::Statique, bobine, millis());
  balayage.actif = route.bobine > 0;
  balayage.debutMs = millis();
  if (balayage.actif) Serial.println("f_kHz;V_bus;P_entree_W;P_recue_W;rendement");
}
void suivreBalayage() {                                    // appelée après chaque lecture (10 ms)
  if (!balayage.actif) return;
  if (!route.bobine) {
    balayage.actif = false;
    reglerFrequence(FREQUENCE_HZ);
    Serial.println("Balayage interrompu.");
    return;
  }
  const uint32_t age = millis() - balayage.debutMs;
  if (age > 200 && mesure(entreeW) && mesure(m.puissanceRecueW)) {      // 200 ms pour se stabiliser, 300 ms de mesure
    balayage.entree += entreeW;
    balayage.recue += m.puissanceRecueW;
    balayage.n++;
  }
  if (age < 500) return;
  const float e = balayage.n ? balayage.entree / balayage.n : ABSENT, r = balayage.n ? balayage.recue / balayage.n : ABSENT;
  ligne({balayage.f / 1000, busV, e, r, r / e}, 3);
  if (r > balayage.meilleureW) {
    balayage.meilleureW = r;
    balayage.meilleureF = balayage.f;
  }
  balayage.entree = balayage.recue = 0;
  balayage.n = 0;
  balayage.f += 500;
  balayage.debutMs = millis();
  if (balayage.f <= 115000) {
    reglerFrequence(balayage.f);
    activerBobine(route.bobine);
    return;
  }
  balayage.actif = false;
  changerMode(route, Mode::Eteint, 0, millis());
  reglerFrequence(FREQUENCE_HZ);
  if (balayage.meilleureF > 0) Serial.printf("Maximum reçu : %.2f W à %.1f kHz. À mettre dans config.h, un peu au-dessus (vérifier à l'oscilloscope).\n", balayage.meilleureW, balayage.meilleureF / 1000);
  else Serial.println("Aucune puissance reçue : véhicule allumé ? récepteur centré ?");
}

// ================== JOURNAL ET CLAVIER ==================
void journal() {
  Serial.printf("%lu;%d;", millis(), route.bobine);
  ligne({frequence, busV, m.courantA, entreeW, m.puissanceRecueW, recueJ, m.supercondV, temperatures[0], temperatures[1], temperatures[2], temperatures[3], route.vitesse}, 3);
}
void finirPassage() {
  if (!bilan.ouvert || route.bobine) return;
  static uint32_t depuis = 0;                              // 100 ms : le temps de recevoir la dernière énergie du véhicule
  if (!depuis) depuis = millis();
  if (millis() - depuis < 100) return;
  depuis = 0;
  const Resultat r = fermerBilan(bilan, recueJ, m.supercondV, CAPACITE_F);
  Serial.printf("PASSAGE bobines %d à %d (%s) ; suspects %u\nduree_s;vitesse_m_s;E_entree_J;E_recue_J;rendement;E_stockee_J\n", bilan.premier, bilan.dernier, nomFin(route.fin), route.suspects);
  ligne({r.dureeS, r.vitesse, r.entreeJ, r.recueJ, r.rendement, r.stockeeJ}, 3);
}
void infos() {
  Serial.printf("%s | mode %s | bobine %d %s | défaut : %s\n", MODE_SIMULATION ? "SIMULATION" : "vrai montage",
                route.mode == Mode::Dynamique ? "dynamique" : route.mode == Mode::Statique ? "statique" : "éteint", route.bobine, nomFin(route.fin), nomDefaut(route.defaut));
  Serial.printf("%.1f kHz | bus %.2f V %.3f A | reçu %.2f W | supercond. %.2f V | max %.1f °C | véhicule : %s, perdus %lu sur %lu\n", frequence / 1000, busV, m.courantA, m.puissanceRecueW,
                m.supercondV, m.temperatureMax, m.ageRadioMs <= RADIO_MAX_MS ? "présent" : "MUET", (unsigned long)paquetsPerdus, (unsigned long)(paquetsRecus + paquetsPerdus));
}
void executer(const char* l) {
  int n = 0;
  float x = 0;
  if (l[0] >= '0' && l[0] <= '8' && !l[1]) {
    n = l[0] - '0';
    changerMode(route, n ? Mode::Statique : Mode::Eteint, n, millis());
    Serial.println(route.defaut != Defaut::Aucun ? "Refusé : défaut. Taper r." : n ? "Bobine allumée (10 min au plus, 1 min sans sonde de température)." : "Tout éteint.");
  } else if (l[0] == 'd') {
    changerMode(route, Mode::Dynamique, 0, millis());
    Serial.println(route.defaut == Defaut::Aucun ? "Mode dynamique : les capteurs commandent." : "Refusé : défaut. Taper r.");
  } else if (l[0] == 'b') {
    sscanf(l + 1, "%d", &n);
    demarrerBalayage(n >= 1 && n <= NB_BOBINES ? n : 1);
  } else if (sscanf(l, "f %f", &x) == 1) {
    changerMode(route, Mode::Eteint, 0, millis());
    Serial.println(reglerFrequence(x * 1000) ? "Fréquence changée, bobines éteintes." : "De 85 à 115 (kHz).");
  } else if (sscanf(l, "c %d", &n) == 1 && n >= 0 && n <= 100) {
    consigne = n;
    Serial.printf("Consigne du véhicule : %d %%\n", n);
  } else if (l[0] == 'x') {
    declencher(route, Defaut::Clavier);
  } else if (l[0] == 'r') {
    Serial.println(rearmer(route, m) ? "Réarmé, tout est éteint." : "Refusé : la cause est encore là (ou trop chaud).");
  } else if (l[0] == 'j') {
    journalActif = !journalActif;
    if (journalActif) Serial.println("temps_ms;bobine;f_Hz;V_bus;I_bus;P_entree_W;P_recue_W;E_recue_J;V_supercond;T_bobine;T_C1;T_Lf;T_ambiante;vitesse_m_s");
  } else if (l[0] == 'i') {
    infos();
  } else if (MODE_SIMULATION && sscanf(l, "v %f", &x) == 1 && x > 0 && x <= 1) {
    if (route.mode != Mode::Dynamique) changerMode(route, Mode::Dynamique, 0, millis());
    simule.position = -0.1f;
    simule.vitesse = x;
    Serial.printf("Véhicule simulé à %.2f m/s\n", x);
  } else {
    Serial.println("1 à 8 allumer | 0 éteindre | d dynamique | b 1 balayage | f 100.5 fréquence (kHz) | c 60 vitesse du véhicule (%)");
    Serial.println("i infos | j journal CSV | x arrêt | r réarmer");
    if (MODE_SIMULATION) Serial.println("Simulation : v 0.3 lancer un véhicule (m/s)");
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

void setup() {
  for (int b : BROCHES_SD) {                               // d'abord : tout éteint (SD = 1)
    digitalWrite(b, HIGH);
    pinMode(b, OUTPUT);
    digitalWrite(b, HIGH);
  }
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_ARRET, INPUT_PULLUP);
  Serial.setTxBufferSize(2048);                            // écrire le journal ne doit pas ralentir la boucle
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Piste E-05 : SIMULATION, aucune bobine commandée. Taper v 0.3" : "Piste E-05 : VRAI MONTAGE. Rien de métallique sur la piste ?");
  passages = xQueueCreate(16, sizeof(Passage));
  if (!MODE_SIMULATION) {
    if (!ledcAttach(BROCHE_IN, (uint32_t)FREQUENCE_HZ, 8)) Serial.println("Signal à 100 kHz impossible.");
    ledcWrite(BROCHE_IN, 128);                             // 50 %
    Wire.begin(21, 22, 400000);
    Wire.setTimeOut(5);
    ecrireIna(0, 0x3D57);
    for (int i = 0; i < NB_BOBINES; i++) {
      pinMode(BROCHES_HALL[i], INPUT);
      attachInterruptArg(digitalPinToInterrupt(BROCHES_HALL[i]), surHall, (void*)(intptr_t)(i + 1), FALLING);
    }
    WiFi.mode(WIFI_STA);
    esp_now_peer_info_t pair = {};
    memcpy(pair.peer_addr, TOUS, 6);
    if (esp_now_init() != ESP_OK || esp_now_add_peer(&pair) != ESP_OK || esp_now_register_recv_cb(surPaquet) != ESP_OK) Serial.println("ESP-NOW ne démarre pas.");
    xTaskCreatePinnedToCore(lireSondes, "sondes", 4096, nullptr, 1, nullptr, 0);
  }
  // Chien de garde : boucle bloquée 1 s → redémarrage, toutes les bobines éteintes par les résistances.
  const esp_task_wdt_config_t garde = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static uint32_t mesureUs = micros(), radioMs = 0, journalMs = 0;
  static Defaut defautVu = Defaut::Aucun;

  Passage p;
  while (xQueueReceive(passages, &p, 0) == pdTRUE)
    if (digitalRead(BROCHES_HALL[p.n - 1]) == LOW) traiterPassage(p.n, p.us);              // encore là : pas un parasite bref

  m.boutonFerme = MODE_SIMULATION || digitalRead(BROCHE_ARRET) == LOW;
  const uint32_t us = micros();
  if (us - mesureUs >= 10000) {
    lireMesures((us - mesureUs) * 1e-6f);
    mesureUs = us;
    float chaud = ABSENT;
    for (int i = 0; i < 3; i++) if (mesure(temperatures[i]) && !(chaud >= temperatures[i])) chaud = temperatures[i];
    m.temperatureMax = chaud;
    suivreBalayage();
  }
  surveiller(route, m, millis());
  activerBobine(route.bobine);
  if (route.defaut != defautVu) {
    defautVu = route.defaut;
    if (defautVu != Defaut::Aucun) Serial.printf("!!! ARRÊT : %s. Corriger, puis r.\n", nomDefaut(defautVu));
  }
  finirPassage();
  if (millis() - radioMs >= 50) {
    radioMs = millis();
    envoyerPiste();
  }
  if (journalActif && millis() - journalMs >= 100) {
    journalMs = millis();
    journal();
  }
  lireClavier();
  delay(1);
}
