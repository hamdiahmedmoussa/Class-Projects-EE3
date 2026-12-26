/*
  L'INTERRUPTEUR MUSICAL DE LA BOBINE TESLA (projet E-04) · ESP32-S3-DevKitC-1
  Envoie des rafales de 10 à 150 µs par fibre optique. Répétées à la fréquence d'une note, elles la jouent.

  Fichiers :
    limites.h, musique.h     la logique, testée sans carte (tests/)

  La durée de chaque rafale est faite par le périphérique RMT : même si le programme se bloque au milieu,
  la lumière s'éteint à l'heure. La carte de la bobine a en plus son propre limiteur (74HC123, 200 µs).

  ⚠️⚠️ HAUTE TENSION : aucun essai de la bobine (E6 à E11) sans encadrant. Personne à moins de 3 m.
  ⚠️ Cette carte fonctionne sur BATTERIE pendant les essais, jamais reliée au secteur.
  ⚠️ Téléverser uniquement bobine ÉTEINTE et débranchée.

  Carte « ESP32S3 Dev Module ». Aucune bibliothèque à installer.
  Moniteur série (port UART de la carte), 115200 bauds. Taper ? pour la liste.
*/
#include <esp_task_wdt.h>
#include <esp_timer.h>
#include "limites.h"
#include "musique.h"

/*
  true  = essai sur table (S0) SANS bobine : la sortie va sur la LED (GPIO 15), la fibre reste éteinte,
          et la clé, l'arrêt et les potentiomètres se commandent au clavier.
  false = vraie utilisation : clé, bouton d'arrêt et potentiomètres obligatoires.
*/
#define ESSAI_SUR_TABLE true

// true = le PC (sur batterie) envoie des notes MIDI par l'USB natif. Compiler avec Outils > USB Mode > « USB-OTG (TinyUSB) ».
#define MIDI_USB false
#if MIDI_USB
#include <USB.h>
#include <USBMIDI.h>
USBMIDI midi;
#endif

const int BROCHE_FIBRE = 4, BROCHE_LED = 15, BROCHE_TON = 1, BROCHE_VOLUME = 2, BROCHE_AUDIO = 5;
const int BROCHE_CLE = 6, BROCHE_ARRET = 7, BROCHE_MODE = 10;
const int BROCHE_SORTIE = ESSAI_SUR_TABLE ? BROCHE_LED : BROCHE_FIBRE;

enum Mode : uint8_t { MELODIE, AUDIO, TEST, MIDI, NB_MODES };
const char* const NOM_MODE[] = {"mélodie", "audio", "test", "MIDI"};

Armement armement;
Garde garde;
Orgue orgue;
volatile Mode mode = MELODIE;
volatile bool arme = false;
float tonUs = 50, volume = 1;              // potentiomètres
bool cleClavier = false, arretClavier = false;
volatile uint32_t rafales = 0, refusees = 0, tempsAllumeUs = 0;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;

// ================== LA SORTIE ==================
/** LA SEULE fonction qui allume la fibre. Elle applique toujours toutes les limites. */
void emettreRafale(uint32_t demandeUs) {
  if (!arme) return;
  const uint32_t t = permettre(garde, demandeUs, micros());
  if (!t) {
    refusees = refusees + 1;
    return;
  }
  static rmt_data_t symbole;               // une impulsion haute de t µs, puis la ligne revient à 0
  symbole.level0 = 1;
  symbole.duration0 = t;
  symbole.level1 = 0;
  symbole.duration1 = 1;
  if (!rmtWriteAsync(BROCHE_SORTIE, &symbole, 1)) return;
  rafales = rafales + 1;
  tempsAllumeUs = tempsAllumeUs + t;
}

// ================== RAFALES DES NOTES ==================
esp_timer_handle_t minuterie;
/** Appelée à l'instant exact de chaque rafale ; programme la suivante. */
void surMinuterie(void*) {
  portENTER_CRITICAL(&verrou);
  const double t = esp_timer_get_time();
  const uint32_t duree = arme && mode != AUDIO ? jouer(orgue, tonUs * volume, t) : 0;
  const double suivante = prochaineRafale(orgue);
  portEXIT_CRITICAL(&verrou);
  if (duree) emettreRafale(duree);
  const double attente = suivante < 0 ? 5000 : suivante - esp_timer_get_time();
  esp_timer_start_once(minuterie, attente < 20 ? 20 : attente > 5000 ? 5000 : (uint64_t)attente);
}

// ================== AUDIO : une rafale par front du comparateur ==================
TaskHandle_t tacheAudio;
void IRAM_ATTR surFront() {
  BaseType_t reveil = pdFALSE;
  if (tacheAudio) vTaskNotifyGiveFromISR(tacheAudio, &reveil);
  portYIELD_FROM_ISR(reveil);
}
void boucleAudio(void*) {
  uint32_t derniere = 0;
  float periode = 5000;
  while (true) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    const uint32_t t = micros(), ecart = t - derniere;
    if (mode != AUDIO || ecart < 1e6f / FREQUENCE_MAX) continue;       // au plus 1 050 rafales par seconde
    derniere = t;
    periode += ((ecart > 20000 ? 20000 : ecart) - periode) / 4;
    emettreRafale(limiterTon(tonUs * volume, 1e6f / periode));
  }
}

// ================== MÉLODIES ==================
int morceau = 0, position = -1;
unsigned long noteMs = 0;
void arreterMelodie() {
  position = -1;
  portENTER_CRITICAL(&verrou);
  silence(orgue);
  portEXIT_CRITICAL(&verrou);
}
void lancerMelodie(int m) {
  arreterMelodie();
  morceau = m;
  position = 0;
  noteMs = millis();
  Serial.printf("Morceau : %s\n", MORCEAUX[m].nom);
}
void suivreMelodie() {
  if (mode != MELODIE || position < 0) return;
  static int jouee = -1;
  const Morceau& m = MORCEAUX[morceau];
  if (position >= m.n) {
    jouee = -1;
    arreterMelodie();
    Serial.println("Fin du morceau.");
    return;
  }
  const NoteMorceau& n = m.notes[position];
  const uint32_t duree = n.huitiemes * m.crocheMs, ecoule = millis() - noteMs;
  if (jouee != position) {
    jouee = position;
    portENTER_CRITICAL(&verrou);
    silence(orgue);
    if (n.note) noteOn(orgue, n.note, 1, esp_timer_get_time());
    portEXIT_CRITICAL(&verrou);
  } else if (ecoule >= duree) {
    noteMs += duree;
    position++;
  } else if (ecoule + 30 >= duree) {       // 30 ms de silence : deux notes pareilles restent séparées
    portENTER_CRITICAL(&verrou);
    silence(orgue);
    portEXIT_CRITICAL(&verrou);
  }
}

// ================== MIDI ==================
unsigned long dernierMidi = 0;
void suivreMidi() {
#if MIDI_USB
  midiEventPacket_t p;
  while (midi.readPacket(&p)) {
    dernierMidi = millis();
    if (mode != MIDI) continue;
    const uint8_t genre = p.byte1 & 0xF0;
    portENTER_CRITICAL(&verrou);
    if (genre == 0x90 && p.byte3) noteOn(orgue, p.byte2, p.byte3 / 127.0f, esp_timer_get_time());
    else if (genre == 0x80 || genre == 0x90) noteOff(orgue, p.byte2);
    else if (genre == 0xB0 && p.byte2 >= 120) silence(orgue);          // « tout éteindre »
    portEXIT_CRITICAL(&verrou);
  }
  if (mode == MIDI && millis() - dernierMidi > DELAI_SANS_MIDI_MS) {   // câble débranché : pas de note bloquée
    portENTER_CRITICAL(&verrou);
    silence(orgue);
    portEXIT_CRITICAL(&verrou);
  }
#endif
}

// ================== RÉGLAGES ET SÉCURITÉ ==================
void changerMode(Mode m) {
  mode = m;
  arreterMelodie();
  Serial.printf("Mode %s\n", NOM_MODE[m]);
}

void verifierSecurite() {
  const bool cle = ESSAI_SUR_TABLE ? cleClavier : digitalRead(BROCHE_CLE) == LOW;
  const bool relache = ESSAI_SUR_TABLE ? !arretClavier : digitalRead(BROCHE_ARRET) == LOW;   // contact NF : fil coupé = arrêt
  const Etat avant = armement.etat;
  suivreArmement(armement, cle, relache, millis());
  arme = armement.etat == Etat::Arme;
  if (!arme && avant == Etat::Arme) arreterMelodie();
  if (armement.etat == avant) return;
  if (armement.etat == Etat::Arme) Serial.println("ARMÉ : 3 minutes au plus.");
  else if (armement.etat == Etat::Arret) Serial.printf("!!! ARRÊT : %s. Clé sur arrêt, puis sur marche.\n", nomRaison(armement.raison));
  else Serial.println("Désarmé.");
}

void lireReglages() {
  if (ESSAI_SUR_TABLE) return;
  static float a = 0, b = 0;
  a += (analogReadMilliVolts(BROCHE_TON) / 3100.0f - a) * 0.1f;
  b += (analogReadMilliVolts(BROCHE_VOLUME) / 3100.0f - b) * 0.1f;
  tonUs = 20 + 130 * constrain(a, 0.0f, 1.0f);
  volume = b < 0.03f ? 0 : min(b, 1.0f);
}

void boutonMode() {                        // appui court : morceau suivant ; 1 s : mode suivant
  static unsigned long debut = 0;
  static bool longFait = false;
  if (digitalRead(BROCHE_MODE) == LOW) {
    if (!debut) debut = millis();
    if (!longFait && millis() - debut > 1000) {
      longFait = true;
      Mode m = (Mode)((mode + 1) % NB_MODES);
      if (m == MIDI && !MIDI_USB) m = MELODIE;
      changerMode(m);
    }
    return;
  }
  if (debut && !longFait && millis() - debut > 30 && mode == MELODIE) lancerMelodie(position < 0 ? morceau : (morceau + 1) % NB_MORCEAUX);
  debut = 0;
  longFait = false;
}

// ================== CLAVIER ==================
void executer(const char* l) {
  int n = 0;
  float x = 0;
  if (l[0] == 'i') {
    static uint32_t r0 = 0, a0 = 0;
    static unsigned long t0 = 0;
    const float s = max(1UL, millis() - t0) / 1000.0f;
    Serial.printf("%s %s | mode %s | T_on réglé %.0f µs, volume %.0f %% | %.1f rafales/s, rapport cyclique %.2f %% (limite 10) | refusées %lu\n",
                  armement.etat == Etat::Arme ? "ARMÉ" : armement.etat == Etat::Arret ? "ARRÊT" : "désarmé", nomRaison(armement.raison), NOM_MODE[mode], tonUs,
                  100 * volume, (rafales - r0) / s, (tempsAllumeUs - a0) / s / 1e4f, (unsigned long)refusees);
    r0 = rafales;
    a0 = tempsAllumeUs;
    t0 = millis();
  } else if (sscanf(l, "m %d", &n) == 1 && n >= 1 && n <= NB_MORCEAUX) {
    if (mode != MELODIE) changerMode(MELODIE);
    lancerMelodie(n - 1);
  } else if (sscanf(l, "f %f", &x) == 1) {                             // essais E4 à E9 : 100, 300, 600 Hz
    if (x < 1 || x > FREQUENCE_MAX) return (void)Serial.println("De 1 à 1050 Hz.");
    changerMode(TEST);
    portENTER_CRITICAL(&verrou);
    orgue.voix[0].note = 0;
    orgue.voix[0].periodeUs = 1e6f / x;
    orgue.voix[0].prochaineUs = esp_timer_get_time();
    orgue.voix[0].force = 1;
    portEXIT_CRITICAL(&verrou);
    Serial.printf("Test %.1f Hz, T_on %lu µs\n", x, (unsigned long)limiterTon(tonUs * volume, x));
  } else if (l[0] == 'a') {
    changerMode(AUDIO);
  } else if (l[0] == 's') {
    arreterMelodie();
    Serial.println("Silence.");
  } else if (ESSAI_SUR_TABLE && l[0] == 'k') {
    cleClavier = !cleClavier;
    Serial.printf("Clé : %s\n", cleClavier ? "marche" : "arrêt");
  } else if (ESSAI_SUR_TABLE && l[0] == 'x') {
    arretClavier = !arretClavier;
    Serial.printf("Bouton d'arrêt %s\n", arretClavier ? "APPUYÉ" : "relâché");
  } else if (ESSAI_SUR_TABLE && sscanf(l, "t %f", &x) == 1 && x >= 0 && x <= 1000) {
    tonUs = x;                             // plus de 150 exprès : la limite doit tenir
    Serial.printf("T_on demandé %.0f µs (limité à %lu)\n", x, (unsigned long)TON_MAX_US);
  } else {
    Serial.printf("i infos | m 1 à %d morceau | f 300 test (Hz) | a audio | s silence\n", NB_MORCEAUX);
    if (ESSAI_SUR_TABLE) Serial.println("Essai sur table : k clé | x bouton d'arrêt | t 100 T_on (µs)");
  }
}
void lireClavier() {
  static char ligne[24];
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
  for (int b : {BROCHE_FIBRE, BROCHE_LED}) {                           // d'abord : pas de lumière
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  pinMode(BROCHE_CLE, INPUT_PULLUP);
  pinMode(BROCHE_ARRET, INPUT_PULLUP);
  pinMode(BROCHE_MODE, INPUT_PULLUP);
  pinMode(BROCHE_AUDIO, INPUT_PULLDOWN);      // rien de branché : pas de faux fronts
  Serial.begin(115200);
  delay(300);
  Serial.println(ESSAI_SUR_TABLE ? "Interrupteur musical : ESSAI SUR TABLE, la fibre reste éteinte." : "Interrupteur musical : FIBRE ACTIVE. Encadrant présent ? Zone de 3 m libre ?");
  if (!rmtInit(BROCHE_SORTIE, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, 1000000)) Serial.println("RMT ne démarre pas : aucune rafale possible.");
  rmtSetEOT(BROCHE_SORTIE, 0);
#if MIDI_USB
  midi.begin();
  USB.begin();
#endif
  const esp_timer_create_args_t a = {.callback = surMinuterie, .arg = nullptr, .dispatch_method = ESP_TIMER_TASK, .name = "rafales", .skip_unhandled_events = true};
  esp_timer_create(&a, &minuterie);
  esp_timer_start_once(minuterie, 5000);
  xTaskCreatePinnedToCore(boucleAudio, "audio", 3072, nullptr, 20, &tacheAudio, 1);
  attachInterrupt(digitalPinToInterrupt(BROCHE_AUDIO), surFront, RISING);

  // Chien de garde : bloqué 1 s, la carte redémarre, sortie à 0 et désarmée.
  const esp_task_wdt_config_t garde1s = {.timeout_ms = 1000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde1s);
  enableLoopWDT();
}

void loop() {
  verifierSecurite();
  lireReglages();
  boutonMode();
  suivreMelodie();
  suivreMidi();
  lireClavier();
  if (!ESSAI_SUR_TABLE) digitalWrite(BROCHE_LED, arme);
  delay(2);
}
