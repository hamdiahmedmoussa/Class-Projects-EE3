/*
  LE VÉHICULE QUI SE RECHARGE EN ROULANT (projet E-05) · ESP32-C3 Super Mini
  Mesure ce qu'il reçoit, l'envoie à la piste toutes les 20 ms, et roule quand on appuie sur le bouton.

  course.h (logique testée dans tests/), paquet_route.h (le même fichier que dans piste/), config.h (réglages).

  ⚠️ Vérifier les broches sur la carte reçue : les clones de Super Mini varient.
  ⚠️ Ne jamais charger les supercondensateurs au-dessus de 5,2 V (2,7 V chacun) : c'est le module CC/CV qui limite, pas ce programme.

  Carte « ESP32C3 Dev Module », USB CDC On Boot : Enabled. Aucune bibliothèque à installer.
*/
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "course.h"
#include "paquet_route.h"

const int BROCHE_SUPERCOND = 0, BROCHE_SOMMEIL = 7, BROCHE_BOUTON = 10;
const int BROCHES_AVANT[] = {3, 5}, BROCHES_ARRIERE[] = {4, 6};
const uint8_t INA = 0x40;
const uint8_t TOUS[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

Course course;
float puissanceW = NAN, supercondV = NAN;
double energieJ = 0;
volatile uint32_t pisteMs = 0;
volatile bool pisteVue = false;
volatile uint8_t ordre = 0, consigne = 0;

/** LA SEULE fonction qui commande les moteurs. */
void ecrireMoteurs(float pourcent) {
  if (MODE_SIMULATION) return;
  digitalWrite(BROCHE_SOMMEIL, pourcent > 0);              // DRV8833 endormi à l'arrêt : économise l'énergie
  for (int b : BROCHES_AVANT) ledcWrite(b, (uint32_t)(pourcent * 2.55f));
}

void surPaquet(const esp_now_recv_info_t*, const uint8_t* d, int n) {
  PaquetPiste p;
  if (n != sizeof(p) || memcmp(d, "PIS", 3) || d[3] != GROUPE) return;
  memcpy(&p, d, n);
  ordre = p.ordre;
  consigne = p.consigne;
  pisteMs = millis();
  pisteVue = true;
}

bool lireIna(uint8_t registre, uint16_t& v) {
  Wire.beginTransmission(INA);
  Wire.write(registre);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(INA, (uint8_t)2) != 2) return false;
  v = Wire.read() << 8;
  v |= Wire.read();
  return true;
}
void configurerIna() {
  Wire.beginTransmission(INA);
  Wire.write(0);
  Wire.write(0x3D);
  Wire.write(0x57);
  Wire.endTransmission();
}

void mesurer(float dt) {                                   // toutes les 10 ms
  if (MODE_SIMULATION) {
    puissanceW = 2.0f;
    supercondV = 3.5f;
  } else {
    uint16_t config, shunt, bus;
    if (lireIna(0, config) && lireIna(1, shunt) && lireIna(2, bus)) {
      if (config != 0x3D57) configurerIna();
      puissanceW = (bus >> 3) * 0.004f * ((int16_t)shunt * 1e-5f / 0.1f);
    } else {
      puissanceW = NAN;                                    // jamais 0 : la piste croirait que rien n'est reçu
    }
    if (SUPERCONDENSATEURS) {
      uint32_t somme = 0;
      for (int i = 0; i < 16; i++) somme += analogReadMilliVolts(BROCHE_SUPERCOND);
      const float v = somme / 16000.0f * RAPPORT_DIVISEUR * ETALON_TENSION;
      supercondV = isnan(supercondV) ? v : supercondV + (v - supercondV) * 0.1f;
    }
  }
  if (!isnan(puissanceW)) energieJ += puissanceW * dt;
}

void envoyer() {                                           // toutes les 20 ms
  static uint16_t numero = 0;
  PaquetVehicule p = {{'V', 'E', 'H'}, GROUPE, ++numero, puissanceW, (float)energieJ, supercondV, course.enCours};
  esp_now_send(TOUS, (const uint8_t*)&p, sizeof(p));
}

void setup() {
  pinMode(BROCHE_SOMMEIL, OUTPUT);
  digitalWrite(BROCHE_SOMMEIL, LOW);                       // d'abord : moteurs coupés
  for (int b : BROCHES_ARRIERE) {
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  for (int b : BROCHES_AVANT) {
    ledcAttach(b, 20000, 8);
    ledcWrite(b, 0);
  }
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println(MODE_SIMULATION ? "Véhicule E-05 : SIMULATION, moteurs jamais commandés." : "Véhicule E-05 : vrai montage.");
  Wire.begin(8, 9, 400000);
  Wire.setTimeOut(5);
  if (!MODE_SIMULATION) configurerIna();
  WiFi.mode(WIFI_STA);
  esp_now_peer_info_t pair = {};
  memcpy(pair.peer_addr, TOUS, 6);
  if (esp_now_init() != ESP_OK || esp_now_add_peer(&pair) != ESP_OK || esp_now_register_recv_cb(surPaquet) != ESP_OK) Serial.println("ESP-NOW ne démarre pas.");

  const esp_task_wdt_config_t garde = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);                        // bloqué 1 s → redémarrage, moteurs coupés
  enableLoopWDT();
}

void loop() {
  static uint32_t avantUs = micros(), envoiMs = 0, afficheMs = 0, appuiMs = 0;
  static bool traite = false, roulait = false;
  const uint32_t us = micros(), ms = millis(), agePiste = pisteVue ? ms - pisteMs : 0xFFFFFFFF;

  if (us - avantUs >= 10000) {
    const float dt = (us - avantUs) * 1e-6f;
    avantUs = us;
    mesurer(dt);
    suivreCourse(course, consigne, supercondV, agePiste, ordre, ms, dt);
    ecrireMoteurs(course.pourcent);
  }
  if (digitalRead(BROCHE_BOUTON) == LOW) {                 // un appui démarre, un autre arrête
    if (!appuiMs) appuiMs = ms;
    if (!traite && ms - appuiMs > 30) {
      traite = true;
      if (course.enCours) finir(course, Arret::Bouton);
      else if (!demarrer(course, supercondV, agePiste, ordre, ms)) Serial.printf("Départ refusé : %s\n", nomArret(course.arret));
    }
  } else {
    appuiMs = 0;
    traite = false;
  }
  if (roulait && !course.enCours) Serial.printf("Arrêt : %s, après %.1f s\n", nomArret(course.arret), (ms - course.debutMs) / 1000.0f);
  roulait = course.enCours;
  if (ms - envoiMs >= 20) {
    envoiMs = ms;
    envoyer();
  }
  if (ms - afficheMs >= 1000) {
    afficheMs = ms;
    Serial.printf("reçu %.2f W, %.2f J | supercond. %.2f V | piste %s | moteurs %.0f %%\n", puissanceW, energieJ, supercondV, agePiste <= PISTE_MUETTE_MS ? "présente" : "MUETTE", course.pourcent);
  }
  delay(1);
}
