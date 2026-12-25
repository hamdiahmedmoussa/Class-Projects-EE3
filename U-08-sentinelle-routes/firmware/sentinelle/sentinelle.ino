/*
  LA SENTINELLE DES ROUTES ISOLÉES (projet U-08) · ESP32 + radio LoRa
  Un seul programme pour toutes les cartes : le RÔLE se choisit dans config.h.

    véhicule    détecte un choc, attend 15 s (bouton « annuler »), envoie l'alerte et la répète
    borne       relaie de proche en proche, sur panneau solaire
    passerelle  envoie le SMS, puis l'accusé qui allume la LED verte du véhicule
    ping        essais de portée T1 à T4

  Fichiers :
    detection.h, protocole.h, signature.h             la logique, testée sans carte (tests/)
    radio.h, vehicule.h, borne.h, passerelle.h, ping.h   le matériel
  Avant de téléverser : copie config.exemple.h en config.h, choisis le rôle, change la clé.

  ⚠️ Ne JAMAIS mettre la radio en marche sans antenne : le module peut être détruit.
  ⚠️ Fréquence et puissance : hypothèses à confirmer auprès du régulateur avant tout essai dehors.
  ⚠️ SMS vers des téléphones de test uniquement. Essais au bord de la route : autorisés et encadrés.

  Moniteur série : 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour les commandes.
*/
#include <esp_task_wdt.h>
#include "config.h"
#include "radio.h"

#if ROLE == ROLE_VEHICULE
#include "vehicule.h"
#define DEMARRER demarrerVehicule
#define BOUCLER bouclerVehicule
#define COMMANDE commandeVehicule
#elif ROLE == ROLE_BORNE
#include "borne.h"
#define DEMARRER demarrerBorne
#define BOUCLER bouclerBorne
#define COMMANDE commandeBorne
#elif ROLE == ROLE_PASSERELLE
#include "passerelle.h"
#define DEMARRER demarrerPasserelle
#define BOUCLER bouclerPasserelle
#define COMMANDE commandePasserelle
#elif ROLE == ROLE_PING
#include "ping.h"
#define DEMARRER demarrerPing
#define BOUCLER bouclerPing
#define COMMANDE commandePing
#else
#error "ROLE inconnu dans config.h"
#endif

void lireClavier() {
  static char ligne[40];
  static size_t n = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (n) COMMANDE(ligne);
      n = 0;
    } else if (n < sizeof(ligne) - 1) {
      ligne[n++] = c;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.printf("Sentinelle, boîtier %04d\n", NUMERO_BOITIER);
  randomSeed(esp_random());
  pinMode(BROCHE_NSS, OUTPUT);             // la radio et l'accéléromètre partagent le bus SPI
  digitalWrite(BROCHE_NSS, HIGH);
  SPI.begin(18, 19, 23);
  demarrerRadio();
  DEMARRER();

  // Chien de garde : si la boucle se bloque 20 s, la carte redémarre.
  const esp_task_wdt_config_t garde = {.timeout_ms = 20000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  BOUCLER();
  lireClavier();
  delay(1);
}
