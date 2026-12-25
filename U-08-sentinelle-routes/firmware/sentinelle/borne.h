/*
  LA BORNE SOLAIRE : écoute en permanence, relaie, et dort entre deux messages.
  Toutes les 6 heures, elle envoie son état (batterie, température, messages relayés).
*/
#pragma once
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Preferences.h>
#include <driver/gpio.h>
#include <esp_sleep.h>
#include "radio.h"

const int BROCHE_BATTERIE = 35, BROCHE_SONDE = 27, BROCHE_LED = 2;
const int BROCHE_COUPE_CHARGE = 25;        // HIGH = charge interdite (vers l'entrée thermistance ou CE du chargeur)
const uint32_t PERIODE_ETAT_MS = 6 * 3600000UL;

Preferences memoire;
OneWire fil(BROCHE_SONDE);
DallasTemperature sonde(&fil);
float temperature = NAN, tension = 0;
bool chargeCoupee = false;
uint32_t messagesRelayes = 0, prochainEtat = 60000, prochaineMesure = 0;

void mesurerBorne() {
  sonde.requestTemperatures();             // 0,75 s, une fois toutes les 5 min
  const float t = sonde.getTempCByIndex(0);
  temperature = t > -55 && t < 85 ? t : NAN;
  tension = analogReadMilliVolts(BROCHE_BATTERIE) * 2 / 1000.0f;
  // Une LiFePO4 ne se charge pas au-dessus de 45 °C. Sonde absente : on laisse faire le chargeur.
  if (temperature > 45) chargeCoupee = true;
  else if (!(temperature > 40)) chargeCoupee = false;
  digitalWrite(BROCHE_COUPE_CHARGE, chargeCoupee);
}

void envoyerEtat() {
  Message m;
  m.type = ETAT;
  m.source = NUMERO_BOITIER;
  m.numero = memoire.getUShort("numero", 0) + 1;
  memoire.putUShort("numero", m.numero);
  // Un message d'état n'a pas de position : les mêmes cases servent à autre chose.
  m.latitude = lround(tension * 1000);                     // mV
  m.longitude = isnan(temperature) ? 0x7FFFFFFF : lround(temperature * 10);
  m.heure = messagesRelayes;
  m.drapeaux = chargeCoupee;
  emettre(relais, m, millis());
}

void demarrerBorne() {
  static_assert(RANG_BORNE >= 1 && RANG_BORNE <= 15, "RANG_BORNE : de 1 à 15");
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_COUPE_CHARGE, OUTPUT);
  memoire.begin("borne");
  sonde.begin();
  relais.rang = RANG_BORNE;
  setCpuFrequencyMhz(80);
  mesurerBorne();
  Serial.printf("Borne de rang %d\n", RANG_BORNE);
}

/** Sommeil léger : la radio écoute toujours, DIO0 réveille l'ESP32 dès qu'un message arrive. */
void dormirBorne() {
  const uint32_t t = millis();
  if (!DORMIR || !radioOk || enEmission || t < 60000 || digitalRead(BROCHE_DIO0) == HIGH) return;
  uint32_t reveil = min(prochaineMesure, prochainEtat);
  for (const Envoi& e : relais.file) if (e.actif) reveil = min(reveil, e.quandMs);
  const int32_t reste = reveil - t;
  if (reste < 20) return;
  Serial.flush();
  gpio_wakeup_enable((gpio_num_t)BROCHE_DIO0, GPIO_INTR_HIGH_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_sleep_enable_timer_wakeup(reste * 1000ULL);
  esp_light_sleep_start();
}

void bouclerBorne() {
  Message m;
  if (suivreRadio(m)) {
    const bool nouveau = recevoir(relais, m, millis(), random(1000), true);
    if (nouveau && m.type != PING) messagesRelayes++;
    afficherMessage(nouveau ? "Nouveau :" : "Déjà vu :", m);
  }
  suivreFile();
  if (echu(millis(), prochaineMesure)) {
    prochaineMesure = millis() + 300000;
    mesurerBorne();
  }
  if (echu(millis(), prochainEtat)) {
    prochainEtat = millis() + PERIODE_ETAT_MS;
    envoyerEtat();
  }
  dormirBorne();
}

void commandeBorne(const char* l) {
  if (l[0] == 'e') envoyerEtat();
  else Serial.printf("Batterie %.2f V, %.1f °C, charge %s | relayés %lu, refusés %lu | e : envoyer l'état maintenant\n", tension, temperature,
                     chargeCoupee ? "COUPÉE" : "permise", (unsigned long)messagesRelayes, (unsigned long)refuses);
}
