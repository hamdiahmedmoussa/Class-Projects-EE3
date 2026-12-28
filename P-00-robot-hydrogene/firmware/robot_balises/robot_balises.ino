/*
  LES BALISES DU ROBOT · ESP32 + 2 modules UWB RYUW122 + réception du gant (ESP-NOW)

  Le gant envoie la flexion des doigts 50 fois par seconde. Les deux balises mesurent chacune leur distance au gant.
  Cette carte ne commande AUCUN moteur : elle informe le Raspberry Pi, 10 fois par seconde :
    $G,geste,numéro,âge du dernier message (s),distance gauche (m),distance droite (m)*HH      « nan » = inconnue

  Balise gauche : RX 16, TX 17. Balise droite : RX 25, TX 26. Modules en 3,3 V (jamais 5 V), antennes dégagées, à 40 cm l'une de l'autre.
  Commandes d'après le guide « RYUW122 AT command guide » de REYAX. Portée, précision et cadence : à mesurer (essai V1).
*/
#include <WiFi.h>
#include <esp_now.h>
#include "config.h"
#include "balises.h"

static_assert(cleValable(CLE_UWB), "Change CLE_UWB dans config.h : 32 caracteres parmi 0-9 et A-F, pas tous a zero.");
static_assert(longueur(RESEAU_UWB) == 8 && longueur(ADRESSE_GANT) == 8, "RESEAU_UWB et ADRESSE_GANT : 8 caracteres exactement.");

HardwareSerial uwbGauche(1), uwbDroite(2);
HardwareSerial* const UWB[2] = {&uwbGauche, &uwbDroite};
const char* const COTE[2] = {"gauche", "droite"};
Gestes gestes;
Tour tour;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
PaquetGant recu;
volatile bool nouveau = false;
uint32_t gantA = 0;
bool gantVu = false;

void surPaquet(const esp_now_recv_info_t*, const uint8_t* donnees, int taille) {
  PaquetGant p;
  if (taille != sizeof(p)) return;
  memcpy(&p, donnees, sizeof(p));
  if (p.magique[0] != 'G' || p.magique[1] != 'T' || p.groupe != GROUPE) return;
  portENTER_CRITICAL(&verrou);
  recu = p;
  nouveau = true;
  portEXIT_CRITICAL(&verrou);
}

/** Envoie une commande et attend +OK, 300 ms au plus. */
bool commander(int b, const char* commande) {
  while (UWB[b]->available()) UWB[b]->read();
  UWB[b]->printf("%s\r\n", commande);
  UWB[b]->setTimeout(300);
  return UWB[b]->find("+OK");
}
void reglerBalises() {
  for (int b = 0; b < 2; b++) {
    const bool ok = commander(b, "AT") && commander(b, "AT+MODE=1") && commander(b, "AT+NETWORKID=" RESEAU_UWB) &&
                    commander(b, b ? "AT+ADDRESS=BALISE_D" : "AT+ADDRESS=BALISE_G") && commander(b, "AT+CPIN=" CLE_UWB);
    Serial.printf("Balise %s : %s\n", COTE[b], ok ? "prête" : "ABSENTE ou mal branchée (RX et TX croisés ? 3,3 V ?)");
  }
}

void lireBalise(int b) {
  static char ligne[2][64];
  static size_t n[2] = {0, 0};
  while (UWB[b]->available()) {
    const char c = UWB[b]->read();
    if (c == '\n' || c == '\r') {
      ligne[b][n[b]] = '\0';
      if (n[b]) tour.repondre(b, lireDistance(ligne[b], ADRESSE_GANT), millis());
      n[b] = 0;
    } else if (n[b] < sizeof(ligne[b]) - 1) ligne[b][n[b]++] = c;
    else n[b] = 0;
  }
}

// Simulation : « v » viens, « s » stop, « r » main au repos, « d 2.5 » distance.
uint8_t doigtsSimules[NB_DOIGTS] = {45, 45, 45, 45, 45};
float distanceSimulee = 4;
void clavier() {
  while (Serial.available()) {
    const char c = Serial.read();
    static const uint8_t POSES[3][NB_DOIGTS] = {{5, 95, 95, 95, 5}, {5, 5, 5, 5, 5}, {45, 45, 45, 45, 45}};
    const char* const p = strchr("vsr", c);
    if (p && c) memcpy(doigtsSimules, POSES[p - "vsr"], NB_DOIGTS);
    if (c == 'd') distanceSimulee = Serial.parseFloat();
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(MODE_SIMULATION ? "Balises P-00 : SIMULATION. v viens, s stop, r repos, d 2.5 distance." : "Balises P-00.");
  if (MODE_SIMULATION) return;
  uwbGauche.begin(115200, SERIAL_8N1, 16, 17);
  uwbDroite.begin(115200, SERIAL_8N1, 25, 26);
  delay(300);
  reglerBalises();
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) Serial.println("ERREUR : ESP-NOW n'a pas démarré.");
  esp_now_register_recv_cb(surPaquet);
}

void loop() {
  const uint32_t ms = millis();
  if (MODE_SIMULATION) {
    clavier();
    static uint32_t envoi = 0;
    if (ms - envoi >= 20) {
      envoi = ms;
      gestes.recevoir(doigtsSimules, ms);
      gantA = ms;
      gantVu = true;
      tour.repondre(0, distanceSimulee, ms);
      tour.repondre(1, distanceSimulee + 0.1f, ms);
    }
  } else {
    PaquetGant p;
    portENTER_CRITICAL(&verrou);
    const bool n = nouveau;
    p = recu;
    nouveau = false;
    portEXIT_CRITICAL(&verrou);
    if (n) { gestes.recevoir(p.doigt, ms); gantA = ms; gantVu = true; }
    else if (ms - gantA > 300) gestes.perdu();
    lireBalise(0);
    lireBalise(1);
    const int b = tour.suivante(ms);
    if (b >= 0) UWB[b]->print("AT+ANCHOR_SEND=" ADRESSE_GANT ",1,R\r\n");
  }
  static uint32_t etat = 0;
  if (ms - etat >= 100) {
    etat = ms;
    char t[80];
    snprintf(t, sizeof(t), "G,%d,%lu,%.2f,%.2f,%.2f", (int)gestes.geste, (unsigned long)gestes.numero, gantVu ? (ms - gantA) / 1000.0f : 999.0f, tour.lire(0, ms), tour.lire(1, ms));
    Serial.printf("$%s*%02X\n", t, sommeTrame(t));
  }
}
