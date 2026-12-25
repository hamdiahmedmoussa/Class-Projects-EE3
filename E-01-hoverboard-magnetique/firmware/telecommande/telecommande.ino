/*
  TÉLÉCOMMANDE « HOMME MORT » DU HOVERBOARD (projet E-01, phase 4) · 2e ESP32
  Tant qu'on TIENT le bouton, la planche a le droit de tourner. On le lâche, ou la télécommande s'éteint :
  les rotors sont coupés en moins de 0,2 s (hoverboard_banc.ino, MODE_PLANCHE true).

  Branchements :
    GPIO 32  bouton homme mort, vers la masse
    GPIO 33  bouton « armer », vers la masse (armer, ou réarmer après un arrêt)
    GPIO 34  potentiomètre de vitesse (3,3 V, masse, curseur)
  Pour armer : potentiomètre à zéro, appuyer sur « armer », puis TENIR l'homme mort avant la fin des 3 s.
  Aucune bibliothèque à installer.
*/
#include <WiFi.h>
#include <esp_now.h>

#define GROUPE 1                           // le même numéro dans config.h de hoverboard_banc
const int BROCHE_HOMME_MORT = 32, BROCHE_ARMER = 33, BROCHE_VITESSE = 34, BROCHE_LED = 2;
const uint16_t TOURS_MAX = 5700;

struct __attribute__((packed)) PaquetTelecommande {   // la même structure dans hoverboard_banc.ino
  char marque[3];
  uint8_t groupe;
  uint8_t hommeMort, armer;
  uint16_t tours;
};
const uint8_t TOUS[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void setup() {
  Serial.begin(115200);
  pinMode(BROCHE_HOMME_MORT, INPUT_PULLUP);
  pinMode(BROCHE_ARMER, INPUT_PULLUP);
  pinMode(BROCHE_LED, OUTPUT);
  WiFi.mode(WIFI_STA);
  esp_now_peer_info_t pair = {};
  memcpy(pair.peer_addr, TOUS, 6);
  if (esp_now_init() != ESP_OK || esp_now_add_peer(&pair) != ESP_OK) {
    Serial.println("ESP-NOW ne démarre pas : redémarrage.");
    delay(2000);
    ESP.restart();
  }
}

void loop() {
  static unsigned long dernier = 0;
  if (millis() - dernier < 50) return;     // 20 paquets par seconde : il faut en perdre 4 de suite pour couper
  dernier = millis();
  PaquetTelecommande p = {{'H', 'O', 'V'}, GROUPE, 0, 0, 0};
  p.hommeMort = digitalRead(BROCHE_HOMME_MORT) == LOW;
  p.armer = digitalRead(BROCHE_ARMER) == LOW;
  const uint32_t mv = analogReadMilliVolts(BROCHE_VITESSE);
  p.tours = mv < 150 ? 0 : min<uint32_t>((mv - 150) * TOURS_MAX / 2850, TOURS_MAX);
  const bool ok = esp_now_send(TOUS, (const uint8_t*)&p, sizeof(p)) == ESP_OK;
  digitalWrite(BROCHE_LED, ok && p.hommeMort);
}
