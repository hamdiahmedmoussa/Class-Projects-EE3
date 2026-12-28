/*
  UN BRAS DU ROBOT P-00 · ESP32 + PCA9685 + 9 servos
  Repris de E-02 (firmware/bras_gestes) : même protocole d'angles, mêmes canaux, mêmes butées de départ.

  Le Raspberry Pi envoie par USB des trames $...*HH :
    $A 90 90 90 90 20 20 20 20 20*HH   aller à ces 9 angles (ordre : limites.h)
    $R*HH  repos      $L*HH  lent      $N*HH  normal      $S*HH  s'arrêter sur place      $X*HH  relâcher les servos
  Au Moniteur série, les mêmes lettres marchent sans l'enveloppe.
  Réponse 5 fois par seconde : $B,G,arrivé,relâché,9 angles*HH

  Au démarrage, AUCUN servo ne reçoit de signal : le bras ne bouge pas avant le premier ordre.
  Raspberry Pi muet : le bras garde sa position, la main ne lâche pas la cartouche.
  ⚠️ Au premier ordre, un servo rejoint d'un coup sa position : tenir le bras près de la position de repos.
*/
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include "config.h"
#include "mouvement.h"

Adafruit_PWMServoDriver carte;     // 0x40, SDA = GPIO21, SCL = GPIO22
Bras bras;

void ecrireServos() {
  if (MODE_SIMULATION) return;
  for (int i = 0; i < NB_SERVOS; i++) {
    if (bras.relache) carte.setPWM(CANAUX[i], 0, 4096);
    else carte.writeMicroseconds(CANAUX[i], US_MIN + (int)(bras.actuels[i] / 180 * (US_MAX - US_MIN)));
  }
}

void envoyerEtat() {
  char t[80];
  int n = snprintf(t, sizeof(t), "B,%c,%d,%d", BRAS, bras.arrive(), bras.relache);
  for (float a : bras.actuels) n += snprintf(t + n, sizeof(t) - n, ",%d", (int)(a + 0.5f));
  Serial.printf("$%s*%02X\n", t, sommeTrame(t));
}

void executer(const char* l) {
  if (l[0] == 'A' || l[0] == 'R') {
    const Commande c = lireLigne(l);
    if (c.type == TypeCommande::Refusee) Serial.println("Commande refusée : 9 angles dans les limites, séparés par des espaces.");
    else bras.viser(c);
    return;
  }
  if (l[0] && l[1]) return;        // toutes les autres commandes font une seule lettre
  switch (l[0]) {
    case 'L': bras.vitesse = VITESSE_LENTE; break;
    case 'N': bras.vitesse = VITESSE_NORMALE; break;
    case 'S': bras.figer(); break;
    case 'X': bras.relache = true; ecrireServos(); break;
    case '?': Serial.println("A + 9 angles | R repos | L lent | N normal | S arrêt sur place | X relâcher"); break;
  }
}

void lireSerie() {
  static char ligne[64];
  static size_t n = 0;
  static bool tropLongue = false;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      const char* contenu = n && !tropLongue ? (ligne[0] == '$' ? ouvrirTrame(ligne) : ligne) : nullptr;
      if (contenu) executer(contenu);
      n = 0;
      tropLongue = false;
    } else if (n < sizeof(ligne) - 1) ligne[n++] = c;
    else tropLongue = true;        // ligne trop longue : ignorée entièrement
  }
}

void setup() {
  Serial.begin(115200);
  bras.demarrer();
  if (!MODE_SIMULATION) {
    carte.begin();
    carte.setOscillatorFrequency(27000000);
    carte.setPWMFreq(50);
    ecrireServos();                // relâchés
  }
  Serial.printf("Bras %s prêt%s. Taper ? pour les commandes.\n", BRAS == 'G' ? "gauche" : "droit", MODE_SIMULATION ? " (SIMULATION)" : "");
}

void loop() {
  lireSerie();
  static uint32_t pas = 0, etat = 0;
  const uint32_t ms = millis();
  if (ms - pas >= 10) {
    const float dt = fminf((ms - pas) / 1000.0f, 0.05f);
    pas = ms;
    if (!bras.relache && !bras.arrive()) { bras.avancer(dt); ecrireServos(); }
  }
  if (ms - etat >= 200) { etat = ms; envoyerEtat(); }
}
