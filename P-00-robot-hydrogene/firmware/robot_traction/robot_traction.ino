/*
  LES ROUES DU ROBOT (projet P-00, année 2) · ESP32 « traction »
  2 motoréducteurs 12 V à codeur, 2 variateurs BTS7960, 4 lasers VL53L1X, inclinaison BNO085, pare-chocs.
  Le Raspberry Pi (ou le clavier) demande une vitesse ; ce programme décide si le mouvement est permis.

  ⚠️ PREMIER ESSAI ROUES EN L'AIR, avec un encadrant. L'arrêt d'urgence coupe les moteurs par le CÂBLAGE ;
     ce programme est une protection EN PLUS.
  ⚠️ 10 kΩ entre la masse et GPIO 32, et entre la masse et GPIO 33 (EN des BTS7960) : moteurs coupés tant que
     le programme ne tourne pas.
  ⚠️ Pare-chocs : 4 contacts NF (fermés au repos) EN SÉRIE. Un fil coupé arrête le robot.
  ⚠️ BNO085 en mode « RVC » : P0 (PS0) au 3,3 V, P1 (PS1) à la masse, sa sortie SDA/TX vers GPIO 13. Pas sur l'I²C.

  Carte « ESP32 Dev Module ». Bibliothèque : VL53L1X (Pololu) 1.3.1. Moniteur série 115200, « Nouvelle ligne ». Taper ?
*/
#include <Wire.h>
#include <driver/pulse_cnt.h>
#include <esp_task_wdt.h>
#include "config.h"
#if AVEC_LASERS
#include <VL53L1X.h>
#endif

const int BROCHE_RPWM[2] = {25, 27}, BROCHE_LPWM[2] = {26, 14}, BROCHE_EN[2] = {32, 33};   // gauche, droite
const int BROCHE_CODEUR[2][2] = {{34, 35}, {36, 39}};                                      // tirages EXTERNES vers 3,3 V
const int BROCHE_XSHUT[4] = {4, 16, 17, 23};                                               // avant G, avant centre, avant D, arrière
const int BROCHE_CHOCS = 18, BROCHE_URGENCE = 19, BROCHE_BNO = 13, BROCHE_LED = 2;

// ================== PARTAGE ENTRE LES DEUX TÂCHES ==================
/** La tâche « roues » (100 Hz, prioritaire) commande ; loop() lit les capteurs lents et le clavier. */
struct Partage {
  float v = 0, w = 0;
  bool accostage = false, rearmer = false, libres = false;
  uint32_t consigneMs = 0, bnoMs = 0, laserMs[4] = {};
  bool consigneRecue = false, bnoRecu = false, laserRecu[4] = {};
  float laser[4] = {}, inclinaison = 0, lacet = 0;
  Robot robot;                                             // copie, pour l'affichage
  float avant = ABSENT, arriere = ABSENT, inclinaisonLue = ABSENT;
  int32_t total[2] = {};
  Refus refus = Refus::Aucun;
  bool reponse = false;                                    // une demande de réarmement a été traitée
};
Partage partage;
Simulation simu;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
Partage copier() {
  portENTER_CRITICAL(&verrou);
  const Partage p = partage;
  portEXIT_CRITICAL(&verrou);
  return p;
}

// ================== MOTEURS (une seule fonction) ==================
/** Commande nulle avec EN actif = moteur en court-circuit : il freine. EN coupé = roue libre. */
void appliquerMoteurs(float gauche, float droite, bool actifs) {
  const bool permis = actifs && !MODE_SIMULATION && ETALONNAGE_FAIT;
  const float commande[2] = {MOTEUR_G_INVERSE ? -gauche : gauche, MOTEUR_D_INVERSE ? -droite : droite};
  for (int i = 0; i < 2; i++) {
    const uint32_t force = permis ? (uint32_t)(absolu(borner(commande[i], 1)) * 1023) : 0;
    const bool avant = commande[i] > 0;
    ledcWrite(avant ? BROCHE_LPWM[i] : BROCHE_RPWM[i], 0);  // d'abord éteindre l'autre sens
    ledcWrite(avant ? BROCHE_RPWM[i] : BROCHE_LPWM[i], force);
    digitalWrite(BROCHE_EN[i], permis);
  }
}

// ================== CODEURS (compteurs matériels de l'ESP32) ==================
constexpr int COMPTEUR_MAX = 30000;                        // arrivé là, le compteur repart de 0
pcnt_unit_handle_t compteur[2];

void demarrerCodeur(int i) {
  pcnt_unit_config_t u = {};
  u.low_limit = -COMPTEUR_MAX;
  u.high_limit = COMPTEUR_MAX;
  ESP_ERROR_CHECK(pcnt_new_unit(&u, &compteur[i]));
  const pcnt_glitch_filter_config_t filtre = {.max_glitch_ns = 1000};
  ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(compteur[i], &filtre));
  for (int c = 0; c < 2; c++) {                            // les deux fronts des deux voies : 4 comptes par impulsion
    pcnt_chan_config_t voie = {};
    voie.edge_gpio_num = BROCHE_CODEUR[i][c];
    voie.level_gpio_num = BROCHE_CODEUR[i][1 - c];
    pcnt_channel_handle_t canal;
    ESP_ERROR_CHECK(pcnt_new_channel(compteur[i], &voie, &canal));
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(canal, c ? PCNT_CHANNEL_EDGE_ACTION_INCREASE : PCNT_CHANNEL_EDGE_ACTION_DECREASE,
                                                 c ? PCNT_CHANNEL_EDGE_ACTION_DECREASE : PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(canal, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));
  }
  ESP_ERROR_CHECK(pcnt_unit_enable(compteur[i]));
  ESP_ERROR_CHECK(pcnt_unit_clear_count(compteur[i]));
  ESP_ERROR_CHECK(pcnt_unit_start(compteur[i]));
}
int32_t lireCodeur(int i) {
  static int avant[2] = {};
  int n = 0;
  pcnt_unit_get_count(compteur[i], &n);
  int ecart = n - avant[i];
  avant[i] = n;
  if (ecart > COMPTEUR_MAX / 2) ecart -= COMPTEUR_MAX;
  if (ecart < -COMPTEUR_MAX / 2) ecart += COMPTEUR_MAX;
  return (i ? CODEUR_D_INVERSE : CODEUR_G_INVERSE) ? -ecart : ecart;
}

// ================== TÂCHE DES ROUES : 100 fois par seconde ==================
void tacheRoues(void*) {
  static Robot robot;
  static Entrees e;
  static int32_t total[2] = {};
  TickType_t reveil = xTaskGetTickCount();
  uint32_t avantUs = micros();
  esp_task_wdt_add(nullptr);
  for (;;) {
    vTaskDelayUntil(&reveil, pdMS_TO_TICKS(10));
    esp_task_wdt_reset();
    const uint32_t us = micros();
    e.dt = constrain((us - avantUs) * 1e-6f, 0.005f, 0.05f);
    avantUs = us;

    const Partage p = copier();
    const uint32_t ms = millis();                          // APRÈS la copie : aucune date ne peut être dans le futur
    e.v = p.v;
    e.w = p.w;
    e.accostage = p.accostage;
    e.rearmer = p.rearmer && (ETALONNAGE_FAIT || MODE_SIMULATION);
    e.ageConsigneMs = p.consigneRecue ? ms - p.consigneMs : 0xFFFFFFFF;
    if (MODE_SIMULATION) {
      simuler(simu, robot, e, REGLAGES);
    } else {
      e.impulsionsG = lireCodeur(0);
      e.impulsionsD = lireCodeur(1);
      e.urgenceRelachee = digitalRead(BROCHE_URGENCE) == LOW;
      e.pareChocsLibre = digitalRead(BROCHE_CHOCS) == LOW;
      const bool bno = p.bnoRecu && ms - p.bnoMs < 200;
      e.inclinaison = bno ? p.inclinaison : ABSENT;
      e.lacet = bno ? p.lacet : ABSENT;
      e.avant = e.arriere = LIBRE;
      for (int i = 0; AVEC_LASERS && i < 4; i++) {
        float& cote = i < 3 ? e.avant : e.arriere;
        if (!p.laserRecu[i] || ms - p.laserMs[i] > 300) cote = ABSENT;   // un seul laser muet suffit
        else if (present(cote)) cote = min(cote, p.laser[i]);
      }
    }
    total[0] += e.impulsionsG;
    total[1] += e.impulsionsD;
    const Refus refus = etape(robot, e, REGLAGES);
    const bool libres = robot.cause == Cause::Urgence || (p.libres && robot.cause != Cause::Aucune);
    appliquerMoteurs(robot.g.commande, robot.d.commande, !libres);

    portENTER_CRITICAL(&verrou);
    partage.robot = robot;
    partage.avant = e.avant;
    partage.arriere = e.arriere;
    partage.inclinaisonLue = e.inclinaison;
    partage.total[0] = total[0];
    partage.total[1] = total[1];
    if (e.ageConsigneMs > 1000 && partage.consigneMs == p.consigneMs) partage.consigneRecue = false;   // oubliée pour de bon
    if (p.rearmer) {
      partage.rearmer = false;
      partage.refus = refus;
      partage.reponse = true;
      if (robot.cause == Cause::Aucune) partage.libres = false;
    }
    portEXIT_CRITICAL(&verrou);
  }
}

// ================== CAPTEURS LENTS ==================
#if AVEC_LASERS
VL53L1X laser[4];
bool laserPresent[4] = {};
const char* const NOM_LASER[4] = {"avant gauche", "avant centre", "avant droit", "arrière"};

/** Tous les lasers ont la même adresse à l'allumage : on les réveille un par un pour la changer. */
void demarrerLasers() {
  Wire.begin(21, 22, 400000);
  Wire.setTimeOut(5);
  for (int b : BROCHE_XSHUT) {
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  delay(10);
  for (int i = 0; i < 4; i++) {
    pinMode(BROCHE_XSHUT[i], INPUT);                       // le module remonte XSHUT lui-même (ne jamais y mettre 3,3 V)
    delay(10);
    laser[i].setTimeout(200);
    laserPresent[i] = laser[i].init();
    if (!laserPresent[i]) {
      Serial.printf("!!! Laser %s absent : pas de mouvement de ce côté.\n", NOM_LASER[i]);
      pinMode(BROCHE_XSHUT[i], OUTPUT);                    // le garder éteint : il ne gênera pas les suivants
      digitalWrite(BROCHE_XSHUT[i], LOW);
      continue;
    }
    laser[i].setAddress(0x30 + i);
    laser[i].setDistanceMode(VL53L1X::Short);              // ≈ 1,3 m, mais moins gêné par le soleil
    laser[i].setMeasurementTimingBudget(33000);
    laser[i].startContinuous(50);
  }
}
void lireLasers() {
  static int i = 0;
  i = (i + 1) % 4;
  if (!laserPresent[i] || !laser[i].dataReady() || laser[i].last_status != 0) return;
  float d = laser[i].read(false) * 0.001f;
  if (laser[i].last_status != 0) return;
  switch (laser[i].ranging_data.range_status) {
    case VL53L1X::RangeValid:
    case VL53L1X::RangeValidMinRangeClipped:
    case VL53L1X::RangeValidNoWrapCheckFail: break;
    case VL53L1X::SignalFail:                              // aucun retour : rien devant
    case VL53L1X::OutOfBoundsFail:
    case VL53L1X::WrapTargetFail: d = LIBRE; break;
    case VL53L1X::MinRangeFail: d = 0; break;
    default: return;                                       // mesure douteuse : si cela dure 0,3 s, le laser est « muet »
  }
  portENTER_CRITICAL(&verrou);
  partage.laser[i] = d;
  partage.laserMs[i] = millis();
  partage.laserRecu[i] = true;
  portEXIT_CRITICAL(&verrou);
}
#else
void demarrerLasers() {}
void lireLasers() {}
#endif

void lireBno() {
  static uint8_t t[19];
  static int n = 0;
  while (Serial2.available()) {
    t[n++] = Serial2.read();
    if (n <= 2 && t[n - 1] != 0xAA) n = 0;
    if (n < 19) continue;
    n = 0;
    Attitude a;
    if (!decoderRvc(t, a)) continue;
    portENTER_CRITICAL(&verrou);
    partage.inclinaison = inclinaisonTotale(a.roulis, a.tangage);
    partage.lacet = SIGNE_LACET * a.lacet * PI_F / 180;
    partage.bnoMs = millis();
    partage.bnoRecu = true;
    portEXIT_CRITICAL(&verrou);
  }
}

// ================== CONSIGNES ET CLAVIER ==================
uint32_t essaiFin = 0, piMs = 0;                           // essai au clavier en cours ; dernier message du Raspberry Pi
bool essai = false, piActif = false;
float essaiV = 0, essaiW = 0, essaiDepart = 0, essaiCap = 0;

void consigne(float v, float w, bool accostage) {
  portENTER_CRITICAL(&verrou);
  partage.v = v;
  partage.w = w;
  partage.accostage = accostage;
  partage.consigneMs = millis();
  partage.consigneRecue = true;
  portEXIT_CRITICAL(&verrou);
}
void finEssai(const char* raison) {
  if (!essai) return;
  essai = false;
  consigne(0, 0, false);
  delay(600);                                              // le temps de s'arrêter, pour mesurer la vraie distance
  const Robot r = copier().robot;
  Serial.printf("%s : %.3f m parcourus, cap changé de %.1f°\n", raison, r.parcouru - essaiDepart, angleCourt(r.cap - essaiCap) * 180 / PI_F);
}

void afficher() {
  const Partage p = copier();
  const Robot& r = p.robot;
  Serial.printf("%s%s%s | roues %.2f et %.2f m/s | commande %.0f et %.0f %%\n", nomCause(r.cause), r.limite == Limite::Aucune ? "" : ", ", nomLimite(r.limite),
                r.g.vitesse, r.d.vitesse, r.g.commande * 100, r.d.commande * 100);
  Serial.printf("x %.2f m, y %.2f m, cap %.0f° | obstacle avant %.2f m, arrière %.2f m | inclinaison %.1f° | « nan » = capteur muet\n", r.x, r.y,
                r.cap * 180 / PI_F, p.avant, p.arriere, p.inclinaisonLue);
}

void executer(char* l) {
  float v = 0, w = 0, s = 0;
  int n = 0;
  if (l[0] == '$') {                                       // Raspberry Pi : $V,vitesse,rotation,accostage*HH
    if (trameValide(l) && sscanf(l, "$V,%f,%f,%d*", &v, &w, &n) == 3) {
      consigne(v, w, n == 1);
      piMs = millis();
      piActif = true;
    }                                                      // trame abîmée : ignorée ; sans suite, arrêt après 0,2 s
  } else if (l[0] == 'a') {
    portENTER_CRITICAL(&verrou);
    partage.rearmer = true;
    portEXIT_CRITICAL(&verrou);
  } else if (l[0] == 'i') {
    afficher();
  } else if (l[0] == 'l') {
    portENTER_CRITICAL(&verrou);
    const bool arrete = partage.robot.cause != Cause::Aucune;
    if (arrete) partage.libres = true;
    portEXIT_CRITICAL(&verrou);
    Serial.println(arrete ? "Roues libres : le robot peut être poussé (attention en pente). a pour réarmer." : "Refusé : le robot est armé.");
  } else if (l[0] == 'c') {
    static int32_t depart[2] = {};
    const Partage p = copier();
    Serial.printf("Impulsions depuis le dernier c : gauche %ld, droite %ld. Tourner la roue de 10 tours vers l'AVANT, taper c, diviser par 10. Roue dure à tourner : l d'abord.\n",
                  (long)(p.total[0] - depart[0]), (long)(p.total[1] - depart[1]));
    for (int i = 0; i < 2; i++) depart[i] = p.total[i];
  } else if (sscanf(l, "t %f %f %f", &v, &w, &s) == 3 && s > 0 && s <= 60) {
    const Robot r = copier().robot;
    if (r.cause != Cause::Aucune) {
      Serial.println("Armer d'abord (a).");
      return;
    }
    essaiV = v;
    essaiW = w;
    essaiDepart = r.parcouru;
    essaiCap = r.cap;
    essaiFin = millis() + (uint32_t)(s * 1000);
    essai = true;
    Serial.println("Essai en cours : n'importe quelle touche + Entrée l'arrête.");
  } else if (MODE_SIMULATION && sscanf(l, "z %d", &n) == 1 && n >= 1 && n <= 5) {
    bool* const panne[] = {&simu.urgence, &simu.choc, &simu.incline, &simu.codeurCoupe, &simu.codeurInverse};
    *panne[n - 1] = !*panne[n - 1];
    Serial.println(*panne[n - 1] ? "Panne simulée." : "Panne terminée.");
  } else {
    Serial.println(
      "a            armer (supprimer d'abord la cause de l'arrêt)\n"
      "i            état et mesures\n"
      "t 0.2 0 5    rouler à 0,2 m/s, rotation 0 rad/s, pendant 5 s (60 s au plus)\n"
      "c            compter les impulsions des codeurs\n"
      "l            roues libres, pour pousser le robot");
    if (MODE_SIMULATION) Serial.println("z 1|2|3|4|5  urgence | pare-chocs | inclinaison | codeur coupé | codeur inversé");
  }
}

void lireClavier() {
  static char ligne[64];
  static size_t n = 0;
  static bool tropLongue = false;
  while (Serial.available()) {
    const char c = Serial.read();
    if (essai && c != '\n' && c != '\r') finEssai("Essai arrêté");
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (n && !tropLongue) executer(ligne);
      n = 0;
      tropLongue = false;
    } else if (n < sizeof(ligne) - 1) {
      ligne[n++] = c;
    } else {
      tropLongue = true;
    }
  }
}

/** 20 fois par seconde, si le Raspberry Pi parle : $O,x,y,cap,v,rotation,avant,arrière,cause,limite*HH */
void envoyerEtat() {
  const Partage p = copier();
  const Robot& r = p.robot;
  char t[128];
  snprintf(t, sizeof(t), "O,%.3f,%.3f,%.4f,%.3f,%.3f,%.2f,%.2f,%d,%d", r.x, r.y, r.cap, (r.g.vitesse + r.d.vitesse) / 2,
           (r.d.vitesse - r.g.vitesse) / VOIE, p.avant, p.arriere, (int)r.cause, (int)r.limite);
  Serial.printf("$%s*%02X\n", t, sommeTrame(t));
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  for (int b : BROCHE_EN) {                                // d'abord : moteurs coupés
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  for (int i = 0; i < 2; i++) {
    for (int b : {BROCHE_RPWM[i], BROCHE_LPWM[i]}) {
      ledcAttach(b, 20000, 10);
      ledcWrite(b, 0);
    }
  }
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_CHOCS, INPUT_PULLUP);
  pinMode(BROCHE_URGENCE, INPUT_PULLUP);
  Serial.setTxBufferSize(1024);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Roues P-00 : SIMULATION, moteurs jamais commandés." : "Roues P-00 : vrai robot.");
  if (!MODE_SIMULATION) {
    for (int i = 0; i < 2; i++) demarrerCodeur(i);
    if (AVEC_BNO085) Serial2.begin(115200, SERIAL_8N1, BROCHE_BNO, -1);
    demarrerLasers();
    if (!ETALONNAGE_FAIT) Serial.println("Étalonnage pas fait : moteurs interdits. Commande c, puis config.h.");
  }
  // Chien de garde : tâche des roues bloquée 1 s → redémarrage, moteurs coupés, robot à réarmer.
  const esp_task_wdt_config_t garde = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  xTaskCreatePinnedToCore(tacheRoues, "roues", 6144, nullptr, 15, nullptr, 1);
  Serial.println("Taper ? pour les commandes, a pour armer.");
}

void loop() {
  static uint32_t etatMs = 0;
  static Cause causeAvant = Cause::AArmer;
  static Limite limiteAvant = Limite::Aucune;
  const uint32_t ms = millis();

  if (!MODE_SIMULATION) {
    lireLasers();
    if (AVEC_BNO085) lireBno();
  }
  lireClavier();
  if (essai) {
    if ((int32_t)(ms - essaiFin) >= 0) finEssai("Essai terminé");
    else if (copier().robot.cause != Cause::Aucune) finEssai("Essai interrompu");
    else consigne(essaiV, essaiW, false);
  }
  if (piActif && millis() - piMs > 2000) piActif = false;

  const Partage p = copier();
  if (p.reponse) {
    portENTER_CRITICAL(&verrou);
    partage.reponse = false;
    portEXIT_CRITICAL(&verrou);
    if (!ETALONNAGE_FAIT && !MODE_SIMULATION) Serial.println("Armement refusé : étalonnage pas fait (config.h).");
    else if (p.refus != Refus::Aucun) Serial.printf("Armement refusé : %s\n", nomRefus(p.refus));
    else Serial.println("ARMÉ. Le robot peut bouger.");
  }
  if (p.robot.cause != causeAvant && p.robot.cause != Cause::Aucune) Serial.printf("!!! ARRÊT : %s\n", nomCause(p.robot.cause));
  causeAvant = p.robot.cause;
  if (essai && p.robot.limite != limiteAvant && p.robot.limite != Limite::Aucune) Serial.printf("Limité : %s\n", nomLimite(p.robot.limite));
  limiteAvant = p.robot.limite;

  if (ms - etatMs >= 50) {
    etatMs = ms;
    if (piActif) envoyerEtat();
    digitalWrite(BROCHE_LED, p.robot.cause == Cause::Aucune || ms % 500 < 100);   // fixe = armé, éclair = arrêté
  }
  delay(1);
}
