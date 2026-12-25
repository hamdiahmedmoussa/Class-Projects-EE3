/*
  ESSAIS DE PORTÉE (T1 à T4) : une carte émet une série de messages numérotés, l'autre compte.
  La carte qui écoute écrit des lignes « PING;… » : copier le Moniteur série dans un fichier texte,
  puis logiciel/analyse_portee.py fait le tableau.

  ⚠️ Règle du 1 % : en SF10, un message toutes les 45 s. Une série de 50 messages dure donc ≈ 38 min.
*/
#pragma once
#include "radio.h"

int distanceM = 0;                         // carte qui écoute : distance écrite dans chaque ligne
uint16_t serie = 0, restants = 0, total = 0;
uint32_t prochainPing = 0;

void demarrerPing() {
  relais.rang = RANG_VEHICULE;
  serie = random(1, 60000);
  Serial.println(PING_EMETTEUR ? "ÉMETTEUR : g 50 lance une série de 50 messages" : "ÉCOUTE : d 1500 note la distance (m) avant chaque série");
  Serial.println("sf 7 (ou 9, 10, 12) : changer le facteur d'étalement, sur les DEUX cartes");
  if (!PING_EMETTEUR) Serial.println("PING;distance_m;sf;serie;total;numero;rssi;snr");
}

void bouclerPing() {
  Message m;
  if (suivreRadio(m) && m.type == PING && !PING_EMETTEUR) {
    Serial.printf("PING;%d;%d;%u;%lu;%u;%.0f;%.1f\n", distanceM, facteurEtalement, m.evenement, (unsigned long)m.heure, m.numero, dernierRssi, dernierSnr);
  }
  if (!restants || enEmission || !radioOk || !echu(millis(), prochainPing)) return;
  const uint32_t duree = dureeMessageMs(facteurEtalement, TAILLE);
  Message p;
  p.type = PING;
  p.source = NUMERO_BOITIER;
  p.numero = total - restants + 1;
  p.evenement = serie;
  p.heure = total;
  if (!commencerEmission(p)) return;
  prochainPing = millis() + duree * 100;   // 1 % du temps
  restants--;
  Serial.printf("Message %u sur %u%s\n", p.numero, total, restants ? "" : " : série finie");
}

void commandePing(const char* l) {
  int n = 0;
  if (sscanf(l, "sf %d", &n) == 1 && n >= 7 && n <= 12) {
    facteurEtalement = n;
    demarrerRadio();
    Serial.printf("SF%d, un message toutes les %.0f s\n", n, dureeMessageMs(n, TAILLE) / 10.0);
  } else if (PING_EMETTEUR && sscanf(l, "g %d", &n) == 1 && n > 0 && n <= 1000) {
    total = restants = n;
    serie++;
    prochainPing = millis();
  } else if (!PING_EMETTEUR && sscanf(l, "d %d", &n) == 1 && n >= 0) {
    distanceM = n;
    Serial.printf("Distance : %d m\n", n);
  } else {
    Serial.println("g 50 (émetteur) | d 1500 (écoute) | sf 10");
  }
}
