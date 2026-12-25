/*
  LA RADIO LoRa (RFM95W / SX1276) : commune à toutes les cartes.
  La broche DIO0 reste à 1 tant que le message n'est pas lu : on la regarde, sans interruption.
*/
#pragma once
#include <RadioLib.h>
#include "config.h"
#include "protocole.h"

constexpr bool memeTexte(const char* a, const char* b) { return *a == *b && (*a == '\0' || memeTexte(a + 1, b + 1)); }
constexpr size_t tailleTexte(const char* s) { return *s ? 1 + tailleTexte(s + 1) : 0; }
static_assert(!memeTexte(CLE_SIGNATURE, "change-moi-cle-de-signature"), "Change CLE_SIGNATURE dans config.h : celle de l'exemple est publique.");
static_assert(tailleTexte(CLE_SIGNATURE) >= 16 && tailleTexte(CLE_SIGNATURE) <= 64, "CLE_SIGNATURE : entre 16 et 64 caractères.");

const int BROCHE_NSS = 5, BROCHE_DIO0 = 26, BROCHE_RST = 14, BROCHE_DIO1 = 33;

SX1276 module = new Module(BROCHE_NSS, BROCHE_DIO0, BROCHE_RST, BROCHE_DIO1);
bool radioOk = false, enEmission = false;
uint8_t facteurEtalement = FACTEUR_ETALEMENT;
unsigned long debutEmission = 0;
float dernierRssi = 0, dernierSnr = 0;
uint32_t refuses = 0;                      // messages mal signés ou abîmés
Relais relais;
TempsParole parole;

/** À appeler au démarrage, et de nouveau si le module ne répond plus. */
bool demarrerRadio() {
  ConfigLoRa_t c;
  c.frequency = FREQUENCE_KHZ * 1000UL;
  c.bandwidth = 125000;
  c.spreadingFactor = facteurEtalement;
  c.codingRate = 5;                        // 4/5
  c.power = PUISSANCE_DBM;
  enEmission = false;
  radioOk = module.begin(c) == RADIOLIB_ERR_NONE && module.setCRC(true) == RADIOLIB_ERR_NONE && module.startReceive() == RADIOLIB_ERR_NONE;
  if (!radioOk) Serial.println("Radio LoRa absente : vérifier le câblage et l'antenne.");
  return radioOk;
}

/** Commence l'émission (≈ 0,45 s en SF10) sans bloquer le programme. */
bool commencerEmission(const Message& m) {
  uint8_t t[TAILLE];
  encoder(m, CLE_SIGNATURE, t);
  if (module.startTransmit(t, TAILLE) != RADIOLIB_ERR_NONE) return false;
  enEmission = true;
  debutEmission = millis();
  return true;
}

/** Suit l'émission et la réception. Vrai si un message valide vient d'arriver dans m. */
bool suivreRadio(Message& m) {
  static unsigned long dernierEssai = 0;
  if (!radioOk) {
    if (millis() - dernierEssai > 30000) {
      dernierEssai = millis();
      demarrerRadio();
    }
    return false;
  }
  if (enEmission) {
    if (digitalRead(BROCHE_DIO0) == HIGH) {
      module.finishTransmit();
      enEmission = false;
      module.startReceive();
    } else if (millis() - debutEmission > 5000) {
      Serial.println("La radio s'est bloquée : redémarrage.");
      demarrerRadio();
    }
    return false;
  }
  if (digitalRead(BROCHE_DIO0) == LOW) return false;
  uint8_t t[TAILLE];
  const size_t n = module.getPacketLength();
  const int etat = module.readData(t, TAILLE);
  dernierRssi = module.getRSSI();
  dernierSnr = module.getSNR();
  module.startReceive();
  if (etat == RADIOLIB_ERR_NONE && decoder(t, n, CLE_SIGNATURE, m)) return true;
  refuses++;
  return false;
}

/** Envoie le prochain message de la file, dans la limite de 1 % du temps. */
void suivreFile() {
  if (!radioOk || enEmission) return;
  const uint32_t t = millis();
  const int i = aEnvoyer(relais, t);
  if (i < 0) return;
  const Message m = relais.file[i].m;
  if (!peutEmettre(parole, dureeMessageMs(facteurEtalement, TAILLE), m.type != ETAT && m.type != PING, t)) {
    relais.file[i].quandMs = t + 5000;     // temps de parole épuisé : on réessaie plus tard
    return;
  }
  if (commencerEmission(m)) apresEnvoi(relais, i, t, random(1000));
}

const char* nomType(uint8_t t) {
  static const char* const NOMS[] = {"?", "ALERTE", "ANNULATION", "ACCUSE", "ETAT", "PING"};
  return NOMS[t <= PING ? t : 0];
}
void afficherMessage(const char* sens, const Message& m) {
  Serial.printf("%s %s boitier %04lu message %u accident %u sauts %u rang %u | RSSI %.0f dBm SNR %.1f dB\n", sens, nomType(m.type),
                (unsigned long)m.source, m.numero, m.evenement, m.sauts, m.rang, dernierRssi, dernierSnr);
}
