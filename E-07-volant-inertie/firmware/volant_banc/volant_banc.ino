/*
  LE BANC DU VOLANT D'INERTIE (projet E-07) · ESP32 DevKit
  Lance un disque de 5 kg, détecte la coupure du « réseau », mesure l'énergie stockée puis rendue.

  Fichiers :
    banc.h, simulation.h     la logique, testée sans carte (tests/)
    config.h                 réglages, dont la PHASE d'essai (vitesse maximale)

  ⚠️⚠️ Le disque ne tourne QUE carter fermé et boulonné, encadrant présent, personne dans son plan.
  ⚠️ L'arrêt d'urgence et le frein (K1 fermé au repos) agissent SANS ce programme.
  ⚠️ GPIO 25, 26 et 32 : une résistance vers la masse sur chacune (1 kΩ, 1 kΩ, 10 kΩ). Sans elles, l'adaptateur de
     niveau tire ces lignes vers le HAUT quand l'ESP32 est débranché : moteur à fond. À vérifier en E1.

  Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature.
  Moniteur série : 115200 bauds. Taper ? pour la liste des commandes.
*/
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "banc.h"
#include "simulation.h"

const int BROCHE_ALIM = 34, BROCHE_BUS = 35, BROCHE_TOUR = 27, BROCHE_CONSIGNE = 25, BROCHE_EN = 26;
const int BROCHE_FREIN = 32, BROCHE_BOUTON = 33, BROCHE_SONDES = 4, BROCHE_ALERTE = 13;
const uint8_t INA226 = 0x40, INA219 = 0x41, MPU = 0x68;
const float LIMITE = limitePhase(PHASE);

Banc banc;
Entrees e;
Tachy tachy;
VolantSimule simule;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
volatile float temperatures[3] = {ABSENT, ABSENT, ABSENT};
float sortieA = ABSENT, cible = 500;
double busJ = 0, sortieJ = 0;                              // énergies depuis le dernier départ ou la dernière coupure
bool journalActif = false;

// ================== SORTIES ==================
/** LA SEULE fonction qui commande le moteur et le frein. Jamais les deux ensemble. */
void appliquer() {
  digitalWrite(BROCHE_ALERTE, banc.defaut != Defaut::Aucun ? (millis() / 100) % 2 : e.trMin > 0 ? (millis() / 500) % 2 : LOW);
  if (MODE_SIMULATION) return;
  const bool permis = moteurPermis(banc), serrer = freinSerre(banc);
  if (!permis) {                                           // couper le moteur AVANT de serrer
    ledcWrite(BROCHE_CONSIGNE, 0);
    digitalWrite(BROCHE_EN, !EN_ACTIF_HAUT);
  }
  digitalWrite(BROCHE_FREIN, !serrer);                     // HIGH = bobine alimentée = frein DESSERRÉ
  if (permis) {
    digitalWrite(BROCHE_EN, EN_ACTIF_HAUT);
    ledcWrite(BROCHE_CONSIGNE, (uint32_t)(constrain(banc.consigne, 0.0f, 100.0f) * 10.23f));
  }
}

// ================== CAPTEURS ==================
void IRAM_ATTR surMarque() {
  portENTER_CRITICAL_ISR(&verrou);
  surTour(tachy, micros());
  portEXIT_CRITICAL_ISR(&verrou);
}
bool ecrireI2C(uint8_t adresse, uint8_t registre, uint16_t v, bool court = false) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (!court) Wire.write(v >> 8);
  Wire.write(v & 0xFF);
  return Wire.endTransmission() == 0;
}
bool lireI2C(uint8_t adresse, uint8_t registre, uint8_t* d, uint8_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(registre);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(adresse, n) != n) return false;
  for (uint8_t i = 0; i < n; i++) d[i] = Wire.read();
  return true;
}
/** Vrai si le registre de réglage contient la bonne valeur ; la réécrit sinon (capteur redémarré). */
bool regle(uint8_t adresse, uint16_t valeur) {
  uint8_t d[2];
  if (!lireI2C(adresse, 0, d, 2)) return false;
  if ((d[0] << 8 | d[1]) == valeur) return true;
  ecrireI2C(adresse, 0, valeur);
  return false;
}

void lireTensionsRapides() {                               // toutes les 2 ms
  if (MODE_SIMULATION) {
    e.alimV = simule.reseau ? 24 : 0;
    e.busV = simule.busV;
    return;
  }
  e.alimV = analogReadMilliVolts(BROCHE_ALIM) * 1e-3f * (112.0f / 12.0f) * ETALON_ALIM;
  e.busV = analogReadMilliVolts(BROCHE_BUS) * 1e-3f * (112.0f / 12.0f) * ETALON_BUS;
}

/** Une mesure d'accélération toutes les 2 ms ; valeur efficace sur 100 ms, sans la pesanteur. */
void lireVibration() {
  static double somme[3] = {}, carres = 0;
  static int n = 0, ratees = 0;
  if (MODE_SIMULATION) {
    e.vibrationG = 0.03f + 0.05f * e.trMin / 3000;
    return;
  }
  uint8_t d[6];
  if (lireI2C(MPU, 0x3B, d, 6)) {
    for (int i = 0; i < 3; i++) {
      const float a = (int16_t)(d[2 * i] << 8 | d[2 * i + 1]) / 8192.0f;                   // ± 4 g
      somme[i] += a;
      carres += a * a;
    }
    n++;
    ratees = 0;
  } else if (++ratees >= 10) {
    e.vibrationG = ABSENT;
    n = 0;
    ecrireI2C(MPU, 0x6B, 0, true);                         // réveil, ± 4 g
    ecrireI2C(MPU, 0x1C, 0x08, true);
    ratees = 0;
  }
  if (n < 50) {
    if (n == 0) somme[0] = somme[1] = somme[2] = carres = 0;
    return;
  }
  double v = carres / n;
  for (double& s : somme) {
    v -= (s / n) * (s / n);
    s = 0;
  }
  e.vibrationG = v > 0 ? sqrt(v) : 0;
  carres = 0;
  n = 0;
}

void lirePuissances(float dt) {                            // toutes les 100 ms
  if (MODE_SIMULATION) {
    e.busA = simule.busA;
    e.sortieV = simule.sortieV;
    sortieA = simule.sortieA;
  } else {
    uint8_t d[2];
    e.busA = regle(INA226, 0x4527) && lireI2C(INA226, 1, d, 2) ? (int16_t)(d[0] << 8 | d[1]) * 2.5e-6f / SHUNT_BUS_OHM : ABSENT;   // moyenne de 16
    if (regle(INA219, 0x3DDF) && lireI2C(INA219, 2, d, 2)) {                                                                       // moyenne de 8
      e.sortieV = ((d[0] << 8 | d[1]) >> 3) * 0.004f;
      sortieA = lireI2C(INA219, 1, d, 2) ? (int16_t)(d[0] << 8 | d[1]) * 1e-5f / 0.1f : ABSENT;
    } else {
      e.sortieV = sortieA = ABSENT;
    }
  }
  if (mesure(e.busA)) busJ += e.busV * e.busA * dt;
  if (mesure(e.sortieV) && mesure(sortieA)) sortieJ += e.sortieV * sortieA * dt;
}

OneWire fil(BROCHE_SONDES);
DallasTemperature sondes(&fil);
volatile bool listerSondes = false;
/** Tâche à part : lire une sonde prend ≈ 10 ms, trop long pour la boucle qui surveille le disque. */
void lireSondes(void*) {
  sondes.begin();
  sondes.setWaitForConversion(false);
  while (true) {
    if (listerSondes) {
      listerSondes = false;
      fil.reset_search();
      uint8_t a[8];
      while (fil.search(a)) {
        Serial.print("Sonde {");
        for (int i = 0; i < 8; i++) Serial.printf("0x%02X%s", a[i], i < 7 ? ", " : "}\n");
      }
    }
    sondes.requestTemperatures();
    vTaskDelay(pdMS_TO_TICKS(1000));
    for (int i = 0; i < 3; i++) {
      const float t = SONDES[i][0] ? sondes.getTempC(SONDES[i]) : ABSENT;
      temperatures[i] = t < -50 || t == 85.0f ? ABSENT : t;
    }
  }
}

// ================== JOURNAL ET RÉSULTATS ==================
void champ(float x, int decimales) {                       // « ;valeur », vide si la mesure manque
  Serial.print(';');
  if (!mesure(x)) return;
  char t[20];
  snprintf(t, sizeof(t), "%.*f", decimales, x);
  for (char* c = t; *c; c++) if (*c == '.') *c = SIGNE_DECIMAL;
  Serial.print(t);
}
void journal() {
  Serial.printf("%lu;%s", millis(), nomEtat(banc.etat));
  champ(e.trMin, 0);
  champ(energieCinetique(e.trMin, J_VOLANT), 0);
  champ(banc.consigne, 1);
  champ(e.alimV, 2);
  champ(e.busV, 2);
  champ(e.busA, 3);
  champ(busJ, 1);
  champ(e.sortieV, 2);
  champ(sortieA, 3);
  champ(sortieJ, 1);
  champ(e.vibrationG, 3);
  for (int i = 0; i < 3; i++) champ(temperatures[i], 1);
  Serial.printf(";%s\n", nomDefaut(banc.defaut));
}

/** Messages et bilans à chaque changement d'état (essais E4 à E7). */
void annoncer() {
  static Etat avant = Etat::Arret;
  static uint32_t debutMs = 0;
  static float debutTr = 0;
  if (banc.etat == avant) return;
  const float duree = (millis() - debutMs) / 1000.0f;
  Serial.printf("%s -> %s à %.0f tr/min", nomEtat(avant), nomEtat(banc.etat), e.trMin);
  if (banc.defaut != Defaut::Aucun) Serial.printf("  !!! %s", nomDefaut(banc.defaut));
  Serial.println();
  if (avant == Etat::Charge && banc.etat == Etat::Maintien)
    Serial.printf("  Charge : %.1f s, %.0f J pris au réseau (sortie 12 V comprise), %.0f J dans le disque\n", duree, busJ, energieCinetique(e.trMin, J_VOLANT));
  if (avant == Etat::Coupure)
    Serial.printf("  Coupure : %.1f s tenues, %.0f J rendus en 12 V, %.0f J pris au disque, %.0f J restants\n", duree, sortieJ,
                  energieCinetique(debutTr, J_VOLANT) - energieCinetique(e.trMin, J_VOLANT), energieCinetique(e.trMin, J_VOLANT));
  if (avant == Etat::RoueLibre) Serial.printf("  Roue libre : de %.0f à %.0f tr/min en %.1f s\n", debutTr, e.trMin, duree);
  const bool memeCharge = (avant == Etat::Charge && banc.etat == Etat::Maintien) || (avant == Etat::Maintien && banc.etat == Etat::Charge);
  if (!memeCharge) {
    debutMs = millis();
    debutTr = e.trMin;
    busJ = sortieJ = 0;
  }
  avant = banc.etat;
}

/** Roue libre : pertes tous les 250 tr/min (essai E5). */
void suivrePertes() {
  static float tr1 = 0;
  static uint32_t t1 = 0;
  if (banc.etat != Etat::RoueLibre) {
    tr1 = 0;
    return;
  }
  if (tr1 > 0 && e.trMin > tr1 - 250) return;
  if (tr1 > 0) Serial.printf("  %.0f tr/min : pertes %.2f W\n", (tr1 + e.trMin) / 2, pertes(tr1, e.trMin, (millis() - t1) / 1000.0f, J_VOLANT));
  tr1 = e.trMin;
  t1 = millis();
}

// ================== CLAVIER ==================
void executer(char c) {
  switch (c) {
    case 'a': {
      const char* refus = armer(banc, e, SEUIL_VIBRATION_G);
      if (refus) Serial.printf("Refusé : %s\n", refus);
      else Serial.printf("ARMÉ, phase %d, %.0f tr/min au plus. Carter fermé ? Personne dans le plan du disque ? Puis d.\n", PHASE, LIMITE);
      break;
    }
    case 'd':
      Serial.println(demarrer(banc, cible) ? "Départ." : "Refusé : armer d'abord (a), disque arrêté.");
      break;
    case '+':
    case '-':
      cible = constrain(cible + (c == '+' ? 250 : -250), 250.0f, LIMITE);
      if (moteurPermis(banc)) banc.cible = cible;
      Serial.printf("Vitesse demandée : %.0f tr/min\n", cible);
      break;
    case 'l':
      if (!moteurPermis(banc)) {
        Serial.println("Seulement quand le moteur tourne.");
        break;
      }
      banc.consigne = 0;
      banc.etat = Etat::RoueLibre;
      Serial.println("Roue libre : ouvrir S2 maintenant (essai E5).");
      break;
    case 'f':
      if (banc.etat != Etat::Arret) freiner(banc);
      break;
    case 'x': declencher(banc, Defaut::Clavier); break;
    case 'j':
      journalActif = !journalActif;
      if (journalActif) Serial.println("temps_ms;etat;tr_min;E_J;consigne;V_alim;V_bus;I_bus;J_bus;V_12;I_12;J_12;vib_g;T_roul_bas;T_roul_haut;T_moteur;raison");
      break;
    case 'o': listerSondes = true; break;
    case 'i':
      Serial.printf("%s phase %d | %s %s | %.0f tr/min (%.0f J), demandé %.0f | consigne %.1f %%\n", MODE_SIMULATION ? "SIMULATION" : "vrai banc", PHASE, nomEtat(banc.etat), nomDefaut(banc.defaut),
                    e.trMin, energieCinetique(e.trMin, J_VOLANT), cible, banc.consigne);
      Serial.printf("alim %.1f V | bus %.1f V %.2f A | 12 V : %.2f V %.2f A | vibration %.3f g | %.1f %.1f %.1f °C | bouton %s\n", e.alimV, e.busV, e.busA, e.sortieV, sortieA, e.vibrationG, temperatures[0],
                    temperatures[1], temperatures[2], e.boutonRelache ? "relâché" : "ENFONCÉ");
      break;
    case 'c':
      if (MODE_SIMULATION) {
        simule.reseau = !simule.reseau;
        Serial.println(simule.reseau ? "Réseau simulé revenu." : "COUPURE simulée.");
      }
      break;
    case '\n':
    case '\r':
    case ' ': break;
    default:
      Serial.println("a armer | d démarrer | + - vitesse | l roue libre (E5) | f freiner | x arrêt | i infos | j journal CSV | o sondes");
      if (MODE_SIMULATION) Serial.println("Simulation : c coupure / retour du réseau");
  }
}

void setup() {
  digitalWrite(BROCHE_FREIN, LOW);                         // d'abord : frein serré, moteur interdit
  pinMode(BROCHE_FREIN, OUTPUT);
  digitalWrite(BROCHE_EN, !EN_ACTIF_HAUT);
  pinMode(BROCHE_EN, OUTPUT);
  digitalWrite(BROCHE_CONSIGNE, LOW);
  pinMode(BROCHE_CONSIGNE, OUTPUT);
  ledcAttach(BROCHE_CONSIGNE, 5000, 10);
  ledcWrite(BROCHE_CONSIGNE, 0);
  pinMode(BROCHE_ALERTE, OUTPUT);
  pinMode(BROCHE_BOUTON, INPUT);
  Serial.setTxBufferSize(2048);
  Serial.begin(115200);
  delay(300);
  Serial.printf("Volant E-07 : %s, phase %d (%.0f tr/min au plus). Taper ?\n", MODE_SIMULATION ? "SIMULATION, moteur et frein jamais commandés" : "VRAI BANC", PHASE, LIMITE);
  if (!MODE_SIMULATION) {
    Wire.begin(21, 22, 400000);
    Wire.setTimeOut(5);
    ecrireI2C(MPU, 0x6B, 0, true);
    ecrireI2C(MPU, 0x1C, 0x08, true);
    regle(INA226, 0x4527);
    regle(INA219, 0x3DDF);
    pinMode(BROCHE_TOUR, INPUT);
    attachInterrupt(digitalPinToInterrupt(BROCHE_TOUR), surMarque, FALLING);
    xTaskCreatePinnedToCore(lireSondes, "sondes", 4096, nullptr, 1, nullptr, 0);
  } else {
    for (volatile float& t : temperatures) t = 35;
  }
  // Chien de garde : boucle bloquée 500 ms → redémarrage, donc moteur coupé et frein serré.
  const esp_task_wdt_config_t garde = {.timeout_ms = 500, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static uint32_t rapideMs = millis(), lentMs = millis(), journalMs = 0;
  const uint32_t ms = millis();
  if (ms - rapideMs >= 2) {
    const uint32_t dt = ms - rapideMs;
    rapideMs = ms;
    if (MODE_SIMULATION && avancer(simule, moteurPermis(banc) ? banc.consigne : 0, freinSerre(banc), dt * 1e-3f, J_VOLANT)) surTour(tachy, micros());
    portENTER_CRITICAL(&verrou);
    if (tachy.vu && micros() - tachy.dernierUs > 300000000u) tachy = Tachy{};              // 5 min sans tour : arrêté (micros() repasse par 0 après 71 min)
    const Tachy t = tachy;
    portEXIT_CRITICAL(&verrou);
    e.trMin = vitesse(t, micros());
    e.tachyPerdu = tachyPerdu(t, micros());
    e.boutonRelache = MODE_SIMULATION || digitalRead(BROCHE_BOUTON) == HIGH;
    lireTensionsRapides();
    lireVibration();
    const float bas = temperatures[0], haut = temperatures[1];
    e.roulementMax = !mesure(bas) || !mesure(haut) ? ABSENT : max(bas, haut);
    e.moteur = temperatures[2];
    suivre(banc, e, LIMITE, SEUIL_VIBRATION_G, RECHARGE_AU_RETOUR, dt);
    appliquer();
    annoncer();
    suivrePertes();
  }
  if (ms - lentMs >= 100) {
    lirePuissances((ms - lentMs) * 1e-3f);
    lentMs = ms;
  }
  if (journalActif && ms - journalMs >= (banc.etat == Etat::Coupure ? 100 : 1000)) {
    journalMs = ms;
    journal();
  }
  while (Serial.available()) executer(Serial.read());
}
