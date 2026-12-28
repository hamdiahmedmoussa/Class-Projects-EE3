/*
  UN AUTOMATE DE LA VILLE QUI SE RÉPARE SEULE (projet U-03) · ESP32, Modbus TCP (port 502)

  Un seul programme pour les trois automates ; le rôle est choisi dans config.h.
  La protection tourne dans sa propre tâche, 1000 fois par seconde. Elle ne dépend JAMAIS du Wi-Fi.
  Le PC (logiciel/ville/ville.py --automates …) lit les indicateurs et commande le rétablissement, à travers le pare-feu.

  ⚠️ 12 V continu seulement. Le défaut se crée avec un interrupteur PHYSIQUE : aucune commande ne peut le faire.
  ⚠️ ESP32 éteint ou en redémarrage = relais ouverts = quartiers sans courant.
  ⚠️ Modbus n'a pas de mot de passe : l'automate obéit à quiconque est sur son réseau. Point d'accès dédié, sans internet.

  Avant de téléverser : copie config.exemple.h en config.h et change le mot de passe.
*/
#include <WiFi.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "poste_ville.h"

constexpr bool memes(const char* a, const char* b) { return *a == *b && (*a == '\0' || memes(a + 1, b + 1)); }
constexpr size_t longueur(const char* s) { return *s ? 1 + longueur(s + 1) : 0; }
static_assert(!memes(RESEAU_LABO_MOT_DE_PASSE, "change-moi-2026"), "Change RESEAU_LABO_MOT_DE_PASSE dans config.h.");
static_assert(longueur(RESEAU_LABO_MOT_DE_PASSE) >= 8, "RESEAU_LABO_MOT_DE_PASSE : 8 caractères minimum.");
static_assert(ROLE == 'A' || ROLE == 'B' || ROLE == 'C', "ROLE : 'A', 'B' ou 'C'.");

const int BROCHE_RELAIS[2] = {25, 26}, BROCHE_LED = 2;
const uint8_t ADRESSE_INA[2] = {0x40, 0x41};
const char* const NOM_ORGANE[2] = {ROLE == 'A' ? "K1" : ROLE == 'B' ? "K5" : "K3", ROLE == 'A' ? "K2" : "K4"};

Poste poste = ROLE == 'C' ? posteC() : Poste{};
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;        // la tâche de protection et loop() partagent « poste »
volatile uint32_t capteursMuets = 0, retardMaxUs = 0;

// ================== RELAIS (une seule fonction) ==================
void appliquerRelais(const bool (&fermes)[2]) {
  for (int i = 0; i < 2; i++) {
    const bool colle = fermes[i] && i < (ROLE == 'C' ? 1 : 2) && !MODE_SIMULATION;
    digitalWrite(BROCHE_RELAIS[i], colle != RELAIS_ACTIF_BAS);
  }
}

// ================== MESURES ==================
bool lireRegistre(uint8_t adresse, uint8_t registre, uint16_t& v) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, (uint8_t)2) != 2) return false;
  v = Wire.read() << 8;
  v |= Wire.read();
  return true;
}
void reglerIna(uint8_t adresse) {
  Wire.beginTransmission(adresse);
  Wire.write(0x00);
  Wire.write(0x39);                                        // 32 V, ± 320 mV, 12 bits (0,53 ms), shunt et bus en continu
  Wire.write(0x9F);
  Wire.endTransmission();
}

/** Un capteur muet sur un disjoncteur = plus de protection : on ouvre. */
bool mesurer(int (&courants)[2], int (&tensions)[2]) {
  static int tour = 0;
  static int derniereTension[2] = {};
  bool ok = true;
  for (int i = 0; i < 2; i++) {
    uint16_t brut;
    if (lireRegistre(ADRESSE_INA[i], 0x01, brut)) courants[i] = courantIna219(brut);
    else ok = false;
  }
  const int i = tour = 1 - tour;                           // une tension par milliseconde, en alternance
  uint16_t brut;
  if (lireRegistre(ADRESSE_INA[i], 0x02, brut)) derniereTension[i] = tensionIna219(brut);
  for (int k = 0; k < 2; k++) tensions[k] = derniereTension[k];
  if (ROLE == 'C') courants[1] = 0;                        // le 2e capteur de C ne sert qu'à la tension
  return ok;
}

void tacheProtection(void*) {
  TickType_t reveil = xTaskGetTickCount();
  esp_task_wdt_add(nullptr);
  int muet = 0;
  for (;;) {
    vTaskDelayUntil(&reveil, 1);                           // 1 tick = 1 ms
    esp_task_wdt_reset();
    const uint32_t debut = micros();
    int courants[2] = {}, tensions[2] = {};
    bool ok = true;
    if (MODE_SIMULATION) {
      for (int i = 0; i < poste.organes; i++) courants[i] = poste.fermes[i] ? 200 * (2 - i) : 0;
      tensions[0] = poste.fermes[0] ? 11850 : 0;
      tensions[1] = poste.fermes[0] && poste.fermes[1] ? 11700 : 0;
      if (ROLE == 'C') tensions[0] = tensions[1] = 11700;
    } else {
      ok = mesurer(courants, tensions);
    }
    muet = ok ? 0 : muet + 1;
    if (!ok) capteursMuets = capteursMuets + 1;
    portENTER_CRITICAL(&verrou);
    for (int i = 0; i < 2; i++) {
      poste.courants[i] = courants[i];
      poste.tensions[i] = tensions[i];
    }
    etape(poste);
    if (muet >= 10 && poste.disjoncteur && poste.fermes[0]) {
      poste.fermes[0] = false;
      poste.verrouille = true;
      poste.declenchements++;
    }
    const bool fermes[2] = {poste.fermes[0], poste.fermes[1]};
    portEXIT_CRITICAL(&verrou);
    appliquerRelais(fermes);
    const uint32_t duree = micros() - debut;
    if (duree > retardMaxUs) retardMaxUs = duree;
  }
}

// ================== MODBUS ==================
WiFiServer serveur(502);
const int MAX_CLIENTS = 4;
WiFiClient clients[MAX_CLIENTS];
uint8_t tampons[MAX_CLIENTS][64];
size_t remplis[MAX_CLIENTS] = {};

void servirClient(int k) {
  WiFiClient& c = clients[k];
  while (c.available() && remplis[k] < sizeof(tampons[k])) tampons[k][remplis[k]++] = c.read();
  while (remplis[k] >= 7) {
    const size_t total = 6 + (tampons[k][4] << 8 | tampons[k][5]);
    uint8_t reponse[32];
    Refus refus = Refus::Aucun;
    size_t n = 0;
    if (total >= 8 && total <= sizeof(tampons[k])) {
      if (remplis[k] < total) return;                      // trame incomplète : attendre la suite
      portENTER_CRITICAL(&verrou);
      n = traiterTrame(poste, tampons[k], total, reponse, &refus);
      portEXIT_CRITICAL(&verrou);
    }
    if (n == 0) {                                          // trame illisible : on ferme la connexion
      c.stop();
      remplis[k] = 0;
      return;
    }
    if (refus != Refus::Aucun) Serial.printf("%lu ms  manœuvre refusée : %s\n", millis(), nomRefus(refus));
    c.write(reponse, n);
    memmove(tampons[k], tampons[k] + total, remplis[k] - total);
    remplis[k] -= total;
  }
}

/** Chaque changement, avec l'heure en ms : à comparer avec l'analyseur logique (essais T4 et T5). */
void journalSerie() {
  static Poste avant = poste;
  portENTER_CRITICAL(&verrou);
  const Poste p = poste;
  portEXIT_CRITICAL(&verrou);
  for (int i = 0; i < p.organes; i++) {
    if (p.fermes[i] != avant.fermes[i]) Serial.printf("%lu ms  %s %s\n", millis(), NOM_ORGANE[i], p.fermes[i] ? "fermé" : "OUVERT");
    if (p.vus[i] && !avant.vus[i]) Serial.printf("%lu ms  %s a vu passer un courant de défaut\n", millis(), NOM_ORGANE[i]);
  }
  if (p.verrouille && !avant.verrouille) Serial.printf("%lu ms  %s VERROUILLÉ\n", millis(), NOM_ORGANE[0]);
  avant = p;
  digitalWrite(BROCHE_LED, p.verrouille ? millis() % 200 < 100 : p.fermes[0]);
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  for (int b : BROCHE_RELAIS) {                            // d'abord : relais ouverts
    pinMode(b, OUTPUT);
    digitalWrite(b, RELAIS_ACTIF_BAS);
  }
  pinMode(BROCHE_LED, OUTPUT);
  Serial.begin(115200);
  delay(300);
  Serial.printf("Automate %c (%s%s%s)%s\n", ROLE, NOM_ORGANE[0], ROLE == 'C' ? "" : ", ", ROLE == 'C' ? "" : NOM_ORGANE[1], MODE_SIMULATION ? " · SIMULATION, aucun relais commandé" : "");
  if (!MODE_SIMULATION) {
    Wire.begin(21, 22, 400000);
    Wire.setTimeOut(3);
    for (uint8_t a : ADRESSE_INA) reglerIna(a);
    delay(5);
  }
  // Chien de garde : protection bloquée 1 s → redémarrage, relais ouverts.
  const esp_task_wdt_config_t garde = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  xTaskCreatePinnedToCore(tacheProtection, "protection", 4096, nullptr, 20, nullptr, 1);   // cœur 1 : le Wi-Fi est sur le cœur 0

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);                                    // réponses rapides
  WiFi.config(IPAddress(RESEAU_DEBUT, 11 + ROLE - 'A'), IPAddress(RESEAU_DEBUT, 1), IPAddress(255, 255, 255, 0));
  WiFi.begin(RESEAU_LABO_NOM, RESEAU_LABO_MOT_DE_PASSE);
  serveur.begin();
}

void loop() {
  static unsigned long bilan = 0;
  static bool connecte = false;
  if ((WiFi.status() == WL_CONNECTED) != connecte) {
    connecte = !connecte;
    if (connecte) Serial.println("Wi-Fi connecté, Modbus sur " + WiFi.localIP().toString() + ":502");
    else Serial.println("Wi-Fi perdu : la protection continue seule");
  }
  WiFiClient nouveau = serveur.accept();
  if (nouveau) {
    int k = 0;
    while (k < MAX_CLIENTS && clients[k].connected()) k++;
    if (k < MAX_CLIENTS) {
      clients[k] = nouveau;
      clients[k].setNoDelay(true);
      remplis[k] = 0;
    } else {
      nouveau.stop();
    }
  }
  for (int k = 0; k < MAX_CLIENTS; k++) if (clients[k].connected()) servirClient(k);
  journalSerie();
  if (millis() - bilan >= 10000) {
    bilan = millis();
    Serial.printf("%s %d mA  %s %d mA  | tensions %d et %d mV | capteurs muets %lu | mesure la plus longue %lu µs\n", NOM_ORGANE[0], poste.courants[0], NOM_ORGANE[1],
                  poste.courants[1], poste.tensions[0], poste.tensions[1], (unsigned long)capteursMuets, (unsigned long)retardMaxUs);
    retardMaxUs = 0;
  }
  delay(1);
}
