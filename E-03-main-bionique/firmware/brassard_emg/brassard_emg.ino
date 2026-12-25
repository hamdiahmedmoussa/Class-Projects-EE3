/*
  LE BRASSARD DE LA MAIN BIONIQUE (projet E-03) · ESP32
  Lit l'activité des muscles de l'avant-bras, reconnaît le geste et l'envoie à la main par radio.

  Fichiers :
    emg.h            la logique, testée sans carte (tests/)
    modele_lda.h     le modèle appris (remplacé par logiciel/entrainer.py)
    paquet_emg.h     les messages radio, copie identique dans main_bionique/

  ⚠️⚠️ SÉCURITÉ : dès qu'une électrode touche une personne, le brassard est alimenté par la BATTERIE
  EXTERNE SEULEMENT, jamais en charge, et AUCUN câble USB vers un PC. L'essai E1 vient avant toute pose.
  Le Moniteur série du brassard ne sert donc qu'au banc, sans personne ; sinon, lire celui de la main.

  Branchements : canal 1 GPIO 36, canal 2 GPIO 39, canal 3 GPIO 32, LED contact GPIO 25, LED début de
  contraction GPIO 26, bouton GPIO 27 vers la masse.
  Bouton : appui court = calibration (5 s de repos, puis contractions maximales pendant 9 s) ;
           appui de 3 s = mode apprentissage (envoie les caractéristiques à la main, qui les donne au PC).
  Aucune bibliothèque à installer.
*/
#include <Preferences.h>
#include <WiFi.h>
#include <esp_adc/adc_continuous.h>
#include <esp_now.h>
#include "emg.h"
#include "modele_lda.h"
#include "paquet_emg.h"

// true = pas de capteurs : des signaux inventés. Moniteur série : « e 60 5 0 » = contraction de 60, 5 et 0 %.
#define MODE_SIMULATION true

const int BROCHES[NB_CANAUX] = {36, 39, 32};
const int BROCHE_LED_CONTACT = 25, BROCHE_LED_DEBUT = 26, BROCHE_BOUTON = 27;
const int CANAUX_UTILES = MODELE.entraine ? MODELE.nbCanaux : 2;

Canal canaux[NB_CANAUX];
Calibration calibration;
Vote vote;
Preferences memoire;
uint8_t qualite = 0;
uint16_t numero = 0;
bool apprentissage = false;
Decision derniere;

// ================== ACQUISITION : 2 000 mesures par seconde et par canal ==================
/*
  L'ADC de l'ESP32 ne descend pas sous 20 000 mesures/s en continu : on en prend 60 000 (20 000 par canal)
  et on fait la moyenne par 10. Une tâche à part range le résultat dans une file.
*/
struct Triplet { float mv[NB_CANAUX]; };
QueueHandle_t file;
volatile uint32_t perdues = 0;
adc_continuous_handle_t adc = nullptr;

bool demarrerAdc() {
  const adc_continuous_handle_cfg_t c = {.max_store_buf_size = 4096, .conv_frame_size = 480};
  if (adc_continuous_new_handle(&c, &adc) != ESP_OK) return false;
  adc_digi_pattern_config_t motif[NB_CANAUX] = {};
  for (int i = 0; i < NB_CANAUX; i++) {
    adc_unit_t unite;
    adc_channel_t voie;
    if (adc_continuous_io_to_channel(BROCHES[i], &unite, &voie) != ESP_OK) return false;
    motif[i].atten = ADC_ATTEN_DB_12;
    motif[i].channel = voie;
    motif[i].unit = ADC_UNIT_1;
    motif[i].bit_width = 12;
  }
  adc_continuous_config_t d = {};
  d.pattern_num = NB_CANAUX;
  d.adc_pattern = motif;
  d.sample_freq_hz = FS * 10 * NB_CANAUX;
  d.conv_mode = ADC_CONV_SINGLE_UNIT_1;
  d.format = ADC_DIGI_OUTPUT_FORMAT_TYPE1;
  return adc_continuous_config(adc, &d) == ESP_OK && adc_continuous_start(adc) == ESP_OK;
}

void tacheAcquisition(void*) {
  int voies[NB_CANAUX];
  for (int i = 0; i < NB_CANAUX; i++) {
    adc_unit_t unite;
    adc_channel_t voie;
    adc_continuous_io_to_channel(BROCHES[i], &unite, &voie);
    voies[i] = voie;
  }
  static uint8_t octets[480];
  uint32_t somme[NB_CANAUX] = {};
  int n[NB_CANAUX] = {};
  while (true) {
    uint32_t lus = 0;
    const esp_err_t e = adc_continuous_read(adc, octets, sizeof(octets), &lus, 100);
    if (e == ESP_ERR_INVALID_STATE) perdues = perdues + 1;   // le programme n'a pas suivi
    for (uint32_t k = 0; k + 1 < lus; k += sizeof(adc_digi_output_data_t)) {
      const adc_digi_output_data_t* p = (const adc_digi_output_data_t*)&octets[k];
      for (int i = 0; i < NB_CANAUX; i++) {
        if (p->type1.channel != voies[i] || n[i] >= 10) continue;
        somme[i] += p->type1.data;
        n[i]++;
      }
      if (n[0] < 10 || n[1] < 10 || n[2] < 10) continue;
      Triplet t;
      for (int i = 0; i < NB_CANAUX; i++) {
        t.mv[i] = somme[i] / 10.0f * 3100 / 4095;            // ≈ mV : l'échelle exacte ne compte pas, le modèle est relatif
        somme[i] = n[i] = 0;
      }
      if (xQueueSend(file, &t, 0) != pdTRUE) perdues = perdues + 1;
    }
  }
}

float niveaux[NB_CANAUX] = {0, 0, 0};      // simulation : contraction de chaque canal, 0 à 1
/** Un bruit dont l'amplitude suit la contraction : c'est à cela que ressemble un EMG. */
bool prochainTriplet(Triplet& t) {
  if (!MODE_SIMULATION) return xQueueReceive(file, &t, 0) == pdTRUE;
  static uint32_t debut = micros(), faits = 0;
  if ((uint32_t)(micros() - debut) / 500 <= faits) return false;
  faits++;
  for (int i = 0; i < NB_CANAUX; i++) t.mv[i] = niveaux[i] >= 1 ? 3200 : 1320 + random(-1000, 1001) / 1000.0f * (6 + 900 * niveaux[i]);
  return true;
}

// ================== CALIBRATION ==================
enum class EtapeCal : uint8_t { Non, Repos, Maximum };
EtapeCal etapeCal = EtapeCal::Non;
unsigned long debutCal = 0;
int nCal = 0;
Calibration nouvelle;

void commencerCalibration() {
  etapeCal = EtapeCal::Repos;
  debutCal = millis();
  nCal = 0;
  nouvelle = Calibration{};
  Serial.println("Calibration : bras détendu pendant 5 s…");
}
void suivreCalibration(const Caracteristiques (&c)[NB_CANAUX]) {
  const unsigned long d = millis() - debutCal;
  if (etapeCal == EtapeCal::Repos && d > 500) {            // la première demi-seconde contient encore le mouvement du doigt
    nCal++;
    for (int i = 0; i < NB_CANAUX; i++) {
      nouvelle.mavRepos[i] += (c[i].mav - nouvelle.mavRepos[i]) / nCal;
      nouvelle.rmsRepos[i] += (c[i].rms - nouvelle.rmsRepos[i]) / nCal;
    }
    if (d < 5000) return;
    etapeCal = EtapeCal::Maximum;
    Serial.println("Serrer fort le poing 3 s, ouvrir grand la main 3 s, pincer 3 s…");
  } else if (etapeCal == EtapeCal::Maximum) {
    for (int i = 0; i < NB_CANAUX; i++) if (c[i].mav > nouvelle.mavMax[i]) nouvelle.mavMax[i] = c[i].mav;
    if (d < 14000) return;
    etapeCal = EtapeCal::Non;
    bool ok = true;
    for (int i = 0; i < CANAUX_UTILES; i++) {
      const float rapport = nouvelle.mavMax[i] / max(nouvelle.mavRepos[i], 0.01f);
      Serial.printf("Canal %d : repos %.1f, maximum %.1f, rapport %.1f (objectif 10)\n", i + 1, nouvelle.mavRepos[i], nouvelle.mavMax[i], rapport);
      if (rapport < 4) ok = false;
    }
    if (!ok) return (void)Serial.println("Calibration REFUSÉE : signal trop faible, vérifier les électrodes. L'ancienne est gardée.");
    nouvelle.faite = true;
    calibration = nouvelle;
    memoire.putBytes("calibration", &calibration, sizeof(calibration));
    Serial.println("Calibration enregistrée.");
  }
}

// ================== RADIO ==================
const uint8_t TOUS[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
void demarrerRadio() {
  WiFi.mode(WIFI_STA);
  esp_now_peer_info_t pair = {};
  memcpy(pair.peer_addr, TOUS, 6);
  if (esp_now_init() != ESP_OK || esp_now_add_peer(&pair) != ESP_OK) {
    Serial.println("ESP-NOW ne démarre pas : redémarrage.");
    delay(1000);
    ESP.restart();
  }
}

// ================== UNE DÉCISION, TOUTES LES 50 ms ==================
unsigned long debutContraction = 0;        // 0 = pas de contraction en attente de décision
uint32_t calculUs = 0;

void deciderEtEnvoyer() {
  const uint32_t t0 = micros();
  Caracteristiques c[NB_CANAUX];
  for (int i = 0; i < NB_CANAUX; i++) c[i] = calculer(canaux[i], seuilBruit(calibration, i));
  if (etapeCal != EtapeCal::Non) suivreCalibration(c);

  qualite = controlerContact(c, CANAUX_UTILES) | (calibration.faite && etapeCal == EtapeCal::Non ? 0 : 16);
  digitalWrite(BROCHE_LED_CONTACT, qualite & 15 ? HIGH : qualite & 16 ? millis() % 500 < 250 : LOW);

  const Decision d = decider(MODELE, calibration, c);
  const Geste avant = vote.retenu;
  derniere.geste = voter(vote, d.geste);
  if (d.geste == derniere.geste) derniere.intensite = d.intensite;

  PaquetEMG p = {{'E', 'M', 'G'}, GROUPE, ++numero, derniere.geste, (uint8_t)lroundf(100 * derniere.intensite), qualite, 0};
  if (derniere.geste != avant && derniere.geste != REPOS && debutContraction) {
    p.delaiMs = millis() - debutContraction;
    debutContraction = 0;
  }
  esp_now_send(TOUS, (const uint8_t*)&p, sizeof(p));
  if (apprentissage) {
    PaquetApprentissage a = {{'A', 'P', 'P'}, GROUPE, numero, qualite, {}, {}};
    float v[NB_CARAC];
    vecteur(c, v);
    memcpy(a.v, v, sizeof(v));
    for (int i = 0; i < NB_CANAUX; i++) a.rms[i] = c[i].rms;
    esp_now_send(TOUS, (const uint8_t*)&a, sizeof(a));
  }
  calculUs = micros() - t0;
}

/** LED allumée dès que le signal brut monte, AVANT la fenêtre et le classifieur : c'est l'instant zéro de E11. */
void suivreDebut() {
  static bool avant = false;
  bool actif = false;
  for (int i = 0; i < CANAUX_UTILES; i++) {
    const float s = 4 * calibration.rmsRepos[i];
    if (calibration.faite && canaux[i].rapide > s * s) actif = true;
  }
  if (actif && !avant && vote.retenu == REPOS) debutContraction = millis();
  if (!actif && avant && vote.retenu == REPOS) debutContraction = 0;   // simple secousse
  avant = actif;
  digitalWrite(BROCHE_LED_DEBUT, actif);
}

// ================== BOUTON ET CLAVIER ==================
void suivreBouton() {
  static unsigned long debut = 0;
  static bool longFait = false;
  if (digitalRead(BROCHE_BOUTON) == LOW) {
    if (!debut) debut = millis();
    if (!longFait && millis() - debut > 3000) {
      longFait = true;
      apprentissage = !apprentissage;
      Serial.println(apprentissage ? "Mode APPRENTISSAGE" : "Mode usage");
    }
    return;
  }
  if (debut && !longFait && millis() - debut > 50) commencerCalibration();
  debut = 0;
  longFait = false;
}

void executer(const char* l) {
  int a = 0, b = 0, c = 0;
  if (l[0] == 'c') {
    commencerCalibration();
  } else if (l[0] == 'm') {
    apprentissage = !apprentissage;
    Serial.println(apprentissage ? "Mode APPRENTISSAGE" : "Mode usage");
  } else if (MODE_SIMULATION && sscanf(l, "e %d %d %d", &a, &b, &c) >= 2) {
    niveaux[0] = a / 100.0f;
    niveaux[1] = b / 100.0f;
    niveaux[2] = c / 100.0f;
  } else if (l[0] == 'i') {
    Serial.printf("Geste %s, intensité %.0f %%, qualité %u, modèle %s, calcul %lu µs, mesures perdues %lu\n", NOM_GESTE[derniere.geste], 100 * derniere.intensite,
                  qualite, MODELE.entraine ? "appris" : "deux sites", (unsigned long)calculUs, (unsigned long)perdues);
    for (int i = 0; i < NB_CANAUX; i++) {
      const Caracteristiques k = calculer(canaux[i], seuilBruit(calibration, i));
      Serial.printf("  canal %d : MAV %.1f  RMS %.1f  ZC %.0f  SSC %.0f  50 Hz %.0f %%  saturation %.0f %%\n", i + 1, k.mav, k.rms, k.zc, k.ssc, 100 * k.part50,
                    100 * k.partSature);
    }
  } else {
    Serial.println("i infos | c calibration | m mode apprentissage / usage");
    if (MODE_SIMULATION) Serial.println("e 60 5 0 : contraction de chaque canal en % (100 = saturation)");
  }
}
void lireClavier() {
  static char ligne[32];
  static size_t n = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (n) executer(ligne);
      n = 0;
    } else if (n < sizeof(ligne) - 1) {
      ligne[n++] = c;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("Brassard EMG%s, modèle : %s\n", MODE_SIMULATION ? " (SIMULATION)" : "", MODELE.entraine ? "appris" : "deux sites (ouvrir / fermer)");
  pinMode(BROCHE_LED_CONTACT, OUTPUT);
  pinMode(BROCHE_LED_DEBUT, OUTPUT);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  memoire.begin("brassard");
  if (!MODE_SIMULATION && memoire.getBytesLength("calibration") == sizeof(calibration)) memoire.getBytes("calibration", &calibration, sizeof(calibration));
  demarrerRadio();
  if (!MODE_SIMULATION) {
    file = xQueueCreate(200, sizeof(Triplet));             // 100 ms d'avance
    if (!demarrerAdc()) Serial.println("L'ADC ne démarre pas !");
    else xTaskCreatePinnedToCore(tacheAcquisition, "adc", 4096, nullptr, 5, nullptr, 1);
  }
}

void loop() {
  static int depuisDecision = 0;
  Triplet t;
  while (prochainTriplet(t)) {
    for (int i = 0; i < NB_CANAUX; i++) ajouter(canaux[i], t.mv[i]);
    if (++depuisDecision < PAS) continue;
    depuisDecision = 0;
    suivreDebut();
    deciderEtEnvoyer();
    break;
  }
  suivreDebut();
  suivreBouton();
  lireClavier();
  delay(1);
}
