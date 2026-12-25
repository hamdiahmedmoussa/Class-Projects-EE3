/*
  LE BOÎTIER DU VÉHICULE
  Une tâche à part lit l'accéléromètre de choc 800 fois par seconde : ni la radio ni l'écriture en
  mémoire ne peuvent lui faire perdre une mesure (la FIFO du capteur garde 40 ms).
*/
#pragma once
#include <LittleFS.h>
#include <Preferences.h>
#include <SPI.h>
#include <TinyGPSPlus.h>
#include <Wire.h>
#include "detection.h"
#include "radio.h"

const int BROCHE_CS_ADXL = 4, BROCHE_INT_ADXL = 34;
const int BROCHE_ANNULER = 32, BROCHE_SOS = 13, BROCHE_BUZZER = 25, BROCHE_ROUGE = 27, BROCHE_VERTE = 2;
const int BROCHE_ALIM = 35, BROCHE_SUPERCONDENSATEUR = 39;

Preferences memoire;
TinyGPSPlus gps;
Boitier boitier;
Vec verticale = {0, 0, 1};
bool verticaleConnue = false, mpuOk = false;
volatile bool adxlOk = false;
volatile uint32_t mesuresPerdues = 0, mesuresLues = 0;

// ================== ACCÉLÉROMÈTRE DE CHOC (ADXL375, SPI) ==================
const SPISettings SPI_ADXL(5000000, MSBFIRST, SPI_MODE3);
void ecrireAdxl(uint8_t registre, uint8_t valeur) {
  SPI.beginTransaction(SPI_ADXL);
  digitalWrite(BROCHE_CS_ADXL, LOW);
  SPI.transfer(registre);
  SPI.transfer(valeur);
  digitalWrite(BROCHE_CS_ADXL, HIGH);
  SPI.endTransaction();
}
void lireAdxl(uint8_t registre, uint8_t* r, int n) {
  SPI.beginTransaction(SPI_ADXL);
  digitalWrite(BROCHE_CS_ADXL, LOW);
  SPI.transfer(registre | 0x80 | (n > 1 ? 0x40 : 0));
  for (int i = 0; i < n; i++) r[i] = SPI.transfer(0);
  digitalWrite(BROCHE_CS_ADXL, HIGH);
  SPI.endTransaction();
}
bool demarrerAdxl() {
  uint8_t id = 0;
  lireAdxl(0x00, &id, 1);
  if (id != 0xE5) return false;
  ecrireAdxl(0x2D, 0x00);                  // en veille pendant les réglages
  ecrireAdxl(0x31, 0x0B);                  // format imposé par la fiche de l'ADXL375
  ecrireAdxl(0x2C, 0x0D);                  // 800 mesures par seconde
  ecrireAdxl(0x38, 0x80);                  // FIFO en continu
  ecrireAdxl(0x24, 3);                     // réveil si le véhicule bouge : 3 × 0,78 g
  ecrireAdxl(0x27, 0xF0);                  // sur les trois axes, sans compter la gravité
  ecrireAdxl(0x2F, 0x00);
  ecrireAdxl(0x2D, 0x08);                  // mesure
  return true;
}

// ---------- Ce que la tâche rapide donne au reste du programme ----------
const int TAILLE_ANNEAU = 2 * FREQUENCE_HZ;   // 1 s avant et 1 s après
int16_t anneau[TAILLE_ANNEAU][3];
int iAnneau = 0;
Detecteur detecteur;
portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
Choc chocPret;
volatile bool chocNouveau = false, enregistrementPret = false;
volatile int chocSimule = 0;               // commande « c » : mesures d'un faux choc encore à injecter

void traiterMesure(int16_t x, int16_t y, int16_t z) {
  static int apres = 0;                    // mesures à garder après le déclenchement
  mesuresLues = mesuresLues + 1;
  Vec a = {x * 0.049f, y * 0.049f, z * 0.049f};
  if (chocSimule > 0) {                    // 10 g pendant 100 ms dans une direction horizontale : ΔV ≈ 10 m/s
    chocSimule = chocSimule - 1;
    a = a + unitaire(horizontale({1, 0.3f, 0.2f}, verticale)) * 10;
  }
  if (!enregistrementPret) {               // l'anneau est figé pendant sa copie en mémoire
    anneau[iAnneau][0] = lroundf(a.x / 0.049f);
    anneau[iAnneau][1] = lroundf(a.y / 0.049f);
    anneau[iAnneau][2] = lroundf(a.z / 0.049f);
    iAnneau = (iAnneau + 1) % TAILLE_ANNEAU;
    if (apres > 0 && --apres == 0) enregistrementPret = true;
  }
  const Mesure m = ajouterMesure(detecteur, a, verticale);
  if (m == Mesure::Debut && apres == 0 && !enregistrementPret) apres = FREQUENCE_HZ;
  if (m == Mesure::Fin) {
    portENTER_CRITICAL(&verrou);
    if (!chocNouveau || detecteur.choc.deltaV > chocPret.deltaV) chocPret = detecteur.choc;
    chocNouveau = true;
    portEXIT_CRITICAL(&verrou);
  }
}

void tacheChoc(void*) {
  while (true) {
    vTaskDelay(pdMS_TO_TICKS(10));
    if (!adxlOk) {
      // Sans capteur, on fait tourner la détection à vide pour que le choc simulé fonctionne quand même.
      for (int i = 0; i < 8; i++) traiterMesure(0, 0, 20);
      static uint32_t essai = 0;
      if (++essai % 500 == 0) adxlOk = demarrerAdxl();
      continue;
    }
    uint8_t etat = 0;
    lireAdxl(0x39, &etat, 1);
    const int n = etat & 0x3F;
    if (n >= 32) mesuresPerdues = mesuresPerdues + 1;
    for (int i = 0; i < n; i++) {
      uint8_t r[6];
      lireAdxl(0x32, r, 6);
      traiterMesure(r[0] | r[1] << 8, r[2] | r[3] << 8, r[4] | r[5] << 8);
      delayMicroseconds(5);                // temps demandé par la fiche entre deux lectures de la FIFO
    }
    static uint32_t controle = 0;
    if (++controle % 100 == 0) {           // une fois par seconde : le capteur est-il toujours là ?
      uint8_t id = 0;
      lireAdxl(0x00, &id, 1);
      adxlOk = id == 0xE5;
    }
  }
}

// ================== ORIENTATION (MPU-6050) ==================
/*
  La verticale vient du MPU-6050 et pas de l'ADXL375 : le zéro de l'ADXL375 (± 200 g) peut être faux de
  0,4 g, soit 20° d'erreur. Les deux capteurs doivent être montés dans le MÊME sens sur la platine.
*/
bool lireMpu(Vec& a) {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom((uint8_t)0x68, (uint8_t)6) != 6) return false;
  int16_t v[3];
  for (int16_t& x : v) {
    x = Wire.read() << 8;
    x |= Wire.read();
  }
  a = Vec{v[0] / 8192.0f, v[1] / 8192.0f, v[2] / 8192.0f};
  return norme(a) > 0.01f;
}
bool demarrerMpu() {
  static const uint8_t REGLAGES[2][2] = {{0x6B, 0x00}, {0x1C, 0x08}};   // réveil ; ± 4 g
  for (const auto& r : REGLAGES) {
    Wire.beginTransmission(0x68);
    Wire.write(r[0]);
    Wire.write(r[1]);
    if (Wire.endTransmission() != 0) return false;
  }
  return true;
}

void garderVerticale(Vec v) {
  portENTER_CRITICAL(&verrou);
  verticale = unitaire(v);
  portEXIT_CRITICAL(&verrou);
  verticaleConnue = true;
  memoire.putBytes("verticale", &verticale, sizeof(verticale));
  Serial.printf("Verticale enregistrée : %.2f %.2f %.2f\n", verticale.x, verticale.y, verticale.z);
}

Vec gravite;                               // moyenne lente du MPU-6050
bool suivreOrientation(float vitesse) {    // tous les 0,1 s ; vrai si le véhicule est retourné depuis 3 s
  static int couche = 0, calme = 0;
  Vec m;
  if (!lireMpu(m)) {
    mpuOk = false;
    static int essai = 0;
    if (++essai % 50 == 0) demarrerMpu();
    couche = calme = 0;
    return false;
  }
  if (!mpuOk) gravite = m;
  mpuOk = true;
  const bool immobile = norme(m - gravite) < 0.05f;
  gravite = gravite * 0.95f + m * 0.05f;
  const float angle = angleVerticale(gravite, verticale);
  couche = verticaleConnue && angle > ANGLE_RETOURNE ? couche + 1 : 0;

  // À l'arrêt depuis 10 s : on corrige la verticale. JAMAIS si l'angle est grand, sinon un véhicule
  // couché sur le côté deviendrait « normal ».
  calme = immobile && !(vitesse > 2) ? calme + 1 : 0;
  if (calme == 100) {
    if (!verticaleConnue) garderVerticale(gravite);
    else if (angle > 3 && angle < 15) garderVerticale(gravite);
  }
  return couche >= 30;
}

// ================== GPS ==================
bool positionConnue = false;
int32_t latitude = 0, longitude = 0;
float vitesses[10];                        // une par seconde, pour connaître la vitesse AVANT le choc
int iVitesse = 0;

constexpr uint32_t versEpoque(int annee, int mois, int jour, int h, int m, int s) {
  annee -= mois <= 2;
  const int siecle = annee / 400, an = annee - siecle * 400;
  const int jourAn = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
  return (uint32_t)((siecle * 146097L + an * 365 + an / 4 - an / 100 + jourAn - 719468) * 86400L + h * 3600L + m * 60 + s);
}
static_assert(versEpoque(2026, 1, 1, 0, 0, 0) == 1767225600);

uint32_t heureGps() {
  if (!gps.date.isValid() || !gps.time.isValid() || gps.date.year() < 2026) return 0;
  return versEpoque(gps.date.year(), gps.date.month(), gps.date.day(), gps.time.hour(), gps.time.minute(), gps.time.second());
}
float vitesseActuelle() { return gps.speed.isValid() && gps.speed.age() < 3000 ? gps.speed.kmph() : ABSENT; }

void suivreGps() {
  while (Serial2.available()) gps.encode(Serial2.read());
  if (gps.location.isValid() && gps.location.age() < 3000) {
    latitude = lround(gps.location.lat() * 1e7);
    longitude = lround(gps.location.lng() * 1e7);
    positionConnue = true;                 // on garde la dernière position connue si le GPS se tait
  }
  static unsigned long seconde = 0;
  if (millis() - seconde >= 1000) {
    seconde = millis();
    vitesses[iVitesse] = vitesseActuelle();
    iVitesse = (iVitesse + 1) % 10;
  }
}
float vitesseMax10s() {
  float m = ABSENT;
  for (float v : vitesses) if (v > m || !present(m)) m = v;
  return m;
}

// ================== JOURNAL DES CHOCS (essais T0 et T9) ==================
void noterChoc(const Choc& c, bool violent) {
  const uint32_t h = heureGps();
  Serial.printf("Pré-déclenchement : dV horizontal %.2f m/s, vertical %.2f m/s, pic %.1f g, vitesse %.0f km/h -> %s\n", c.deltaV, c.deltaVVerticale,
                c.pic, vitesseMax10s(), violent ? "CHOC VIOLENT" : "ignoré");
  File f = LittleFS.open("/chocs.csv", "a");
  if (!f) return;
  if (f.size() == 0) f.println("heure_utc;dv_horizontal;dv_vertical;pic_g;vitesse_max_kmh;violent;enregistrement");
  f.printf("%lu;%.2f;%.2f;%.1f;%.0f;%d;%u\n", (unsigned long)h, c.deltaV, c.deltaVVerticale, c.pic, vitesseMax10s(), violent, memoire.getUShort("choc", 0));
}

/** 2 s de mesures brutes (≈ 10 ko) : c'est ce qu'on rejoue sur ordinateur pour régler les seuils. */
void enregistrer() {
  if (!enregistrementPret) return;
  const uint16_t n = memoire.getUShort("choc", 0);
  if (LittleFS.totalBytes() - LittleFS.usedBytes() > 40000) {
    char nom[20];
    snprintf(nom, sizeof(nom), "/choc_%u.bin", n);
    File f = LittleFS.open(nom, "w");
    for (int i = 0; f && i < TAILLE_ANNEAU; i++) f.write((const uint8_t*)anneau[(iAnneau + i) % TAILLE_ANNEAU], 6);
    memoire.putUShort("choc", n + 1);
  } else {
    Serial.println("Mémoire pleine : lire les enregistrements (d), puis taper effacer.");
  }
  enregistrementPret = false;
}

void lireEnregistrement(int n) {
  char nom[20];
  snprintf(nom, sizeof(nom), "/choc_%d.bin", n);
  if (!LittleFS.exists(nom)) {
    Serial.println("Pas d'enregistrement avec ce numéro.");
    return;
  }
  File f = LittleFS.open(nom, "r");
  Serial.println("x_g;y_g;z_g");
  int16_t v[3];
  while (f.read((uint8_t*)v, 6) == 6) Serial.printf("%.2f;%.2f;%.2f\n", v[0] * 0.049f, v[1] * 0.049f, v[2] * 0.049f);
}

// ================== ALERTE ==================
uint16_t evenement = 0, premiereAnnulation = 0;
uint32_t heureChoc = 0;
uint8_t vitesseChoc = 0, picChoc = 0;
bool accuseAlerte = false, accuseAnnulation = false;
float alimentationV = 0;

uint16_t nouveauNumero() {
  const uint16_t n = memoire.getUShort("numero", 0) + 1;
  memoire.putUShort("numero", n);          // gardé en mémoire : un numéro ne sert jamais deux fois
  return n;
}
uint8_t octet(float x) { return x > 255 ? 255 : x > 0 ? (uint8_t)lroundf(x) : 0; }

void envoyer(uint8_t type) {
  Message m;
  m.type = type;
  m.source = NUMERO_BOITIER;
  m.numero = nouveauNumero();
  if (boitier.envois == 1 && type == ALERTE) {
    evenement = m.numero;
    premiereAnnulation = 0;                // sinon l'accusé de cette alerte passerait pour celui d'une ancienne annulation
  }
  if (boitier.envois == 1 && type == ANNULATION) premiereAnnulation = m.numero;
  m.evenement = evenement;
  m.latitude = latitude;
  m.longitude = longitude;
  m.heure = heureChoc;
  m.deltaV = octet(boitier.deltaV * 10);
  m.pic = picChoc;
  m.vitesse = vitesseChoc;
  m.drapeaux = (positionConnue ? POSITION_VALIDE : 0) | (boitier.retourne ? RETOURNE : 0) | (alimentationV < 9 ? ALIM_COUPEE : 0) | (boitier.sos ? SOS_MANUEL : 0);
  for (Envoi& e : relais.file) e.actif = false;   // la nouvelle version remplace l'ancienne
  emettre(relais, m, millis());
  afficherMessage("Envoi :", m);
}

/** Appui long de 3 s sur SOS. */
bool sosDemande() {
  static unsigned long debut = 0;
  static bool fait = false;
  if (digitalRead(BROCHE_SOS) == HIGH) {
    debut = 0;
    fait = false;
    return false;
  }
  if (!debut) debut = millis();
  if (fait || millis() - debut < 3000) return false;
  return fait = true;
}
bool annulationDemandee() {
  static bool avant = HIGH;
  const bool lu = digitalRead(BROCHE_ANNULER);
  const bool appui = lu == LOW && avant == HIGH;
  avant = lu;
  return appui;
}

void signaler() {
  const unsigned long m = millis();
  const bool rebours = boitier.etat == EtatV::CompteARebours;
  const bool alerte = boitier.etat == EtatV::AlerteEnvoyee || boitier.etat == EtatV::Annulee;
  digitalWrite(BROCHE_BUZZER, rebours && m % 500 < 250);
  digitalWrite(BROCHE_ROUGE, rebours ? m % 500 < 250 : alerte ? HIGH : (!adxlOk || !mpuOk || !radioOk) && m % 2000 < 100);   // éclair : un module manque
  digitalWrite(BROCHE_VERTE, boitier.etat == EtatV::Acquittee);
}

/** Tous les 0,1 s. */
void decision() {
  EntreesV e;
  e.vitesse = vitesseActuelle();
  e.retourne = suivreOrientation(e.vitesse);
  e.sos = sosDemande();
  e.annuler = annulationDemandee();
  e.accuseAlerte = accuseAlerte;
  e.accuseAnnulation = accuseAnnulation;
  accuseAlerte = accuseAnnulation = false;

  if (chocNouveau) {
    portENTER_CRITICAL(&verrou);
    const Choc c = chocPret;
    chocNouveau = false;
    portEXIT_CRITICAL(&verrou);
    e.choc = estChocViolent(c, vitesseMax10s());
    e.deltaV = c.deltaV;
    if (e.choc) picChoc = octet(c.pic);
    noterChoc(c, e.choc);
  }
  if (MODE_OBSERVATION) return;            // on note, on n'émet jamais

  const EtatV avant = boitier.etat;
  const ActionV a = etapeBoitier(boitier, e, millis());
  if (avant == EtatV::Surveillance && boitier.etat == EtatV::CompteARebours) {
    heureChoc = heureGps();
    vitesseChoc = octet(vitesseMax10s());
    if (!e.choc) picChoc = 0;
  }
  if (boitier.etat != avant) Serial.println(nomEtat(boitier.etat));
  if (boitier.etat == EtatV::Surveillance) for (Envoi& x : relais.file) x.actif = false;
  if (a == ActionV::EnvoyerAlerte) envoyer(ALERTE);
  if (a == ActionV::EnvoyerAnnulation) envoyer(ANNULATION);
}

// ================== ALIMENTATION ET SOMMEIL ==================
/** Moteur coupé depuis 10 min : on dort. Réveil si le véhicule bouge, ou toutes les 30 s pour revoir la tension. */
void suivreAlimentation() {
  static unsigned long arretDepuis = 0;
  static float maximum = 0;
  alimentationV = analogReadMilliVolts(BROCHE_ALIM) / 1000.0f * 11;
  if (alimentationV > maximum) maximum = alimentationV;
  const float moteur = maximum > 18 ? 26.4f : 13.2f;       // batterie de 24 V (camion) ou de 12 V
  const bool tourne = alimentationV > moteur || vitesseActuelle() > 5;
  // Sous 9 V : essai sur table par USB, ou câble arraché. On ne dort pas.
  if (tourne || alimentationV < 9 || boitier.etat != EtatV::Surveillance || enEmission) {
    arretDepuis = millis();
    return;
  }
  if (millis() - arretDepuis < 600000 || !adxlOk) return;
  Serial.println("Moteur coupé : je dors.");
  Serial.flush();
  module.sleep();
  uint8_t r;
  ecrireAdxl(0x2F, 0x00);
  ecrireAdxl(0x2E, 0x10);                  // interruption « activité » sur INT1
  lireAdxl(0x30, &r, 1);                   // efface une ancienne interruption
  esp_sleep_enable_ext0_wakeup((gpio_num_t)BROCHE_INT_ADXL, 1);
  esp_sleep_enable_timer_wakeup(30 * 1000000ULL);
  esp_deep_sleep_start();
}

void demarrerVehicule() {
  const bool minuterie = esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_TIMER;
  if (minuterie) {                         // réveil bref : le moteur tourne-t-il ?
    const float v = analogReadMilliVolts(BROCHE_ALIM) / 1000.0f * 11;
    if (v >= 9 && !(v > 26.4f || (v > 13.2f && v < 18))) {
      esp_sleep_enable_ext0_wakeup((gpio_num_t)BROCHE_INT_ADXL, 1);
      esp_sleep_enable_timer_wakeup(30 * 1000000ULL);
      esp_deep_sleep_start();
    }
  }
  pinMode(BROCHE_ANNULER, INPUT_PULLUP);
  pinMode(BROCHE_SOS, INPUT_PULLUP);
  for (int b : {BROCHE_BUZZER, BROCHE_ROUGE, BROCHE_VERTE}) pinMode(b, OUTPUT);
  pinMode(BROCHE_INT_ADXL, INPUT);
  pinMode(BROCHE_CS_ADXL, OUTPUT);
  digitalWrite(BROCHE_CS_ADXL, HIGH);
  for (float& v : vitesses) v = ABSENT;
  memoire.begin("vehicule");
  if (memoire.getBytesLength("verticale") == sizeof(verticale)) {
    memoire.getBytes("verticale", &verticale, sizeof(verticale));
    verticaleConnue = true;
  }
  if (!LittleFS.begin(true)) Serial.println("Mémoire des enregistrements inutilisable");
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  Wire.begin(21, 22);
  Wire.setTimeOut(20);
  demarrerMpu();
  relais.rang = RANG_VEHICULE;
  ecrireAdxl(0x2E, 0x00);
  adxlOk = demarrerAdxl();
  if (!adxlOk) Serial.println("Accéléromètre ADXL375 absent !");
  if (MODE_OBSERVATION) Serial.println("MODE OBSERVATION : détecte et note, n'émet jamais.");
  xTaskCreatePinnedToCore(tacheChoc, "choc", 6144, nullptr, 10, nullptr, 0);
}

void bouclerVehicule() {
  Message m;
  if (suivreRadio(m)) {
    recevoir(relais, m, millis(), 0, false);
    if (m.type == ACCUSE && m.source == NUMERO_BOITIER && m.evenement == evenement) {
      const bool annulation = premiereAnnulation && (int16_t)(m.numero - premiereAnnulation) >= 0;
      if (boitier.etat == EtatV::Annulee ? annulation : !annulation) (boitier.etat == EtatV::Annulee ? accuseAnnulation : accuseAlerte) = true;
      afficherMessage("Reçu :", m);
    }
  }
  if (!MODE_OBSERVATION) suivreFile();
  suivreGps();
  static unsigned long dixieme = 0, seconde = 0;
  if (millis() - dixieme >= 100) {
    dixieme = millis();
    decision();
  }
  if (millis() - seconde >= 1000) {
    seconde = millis();
    suivreAlimentation();
  }
  signaler();
  enregistrer();
}

void commandeVehicule(const char* l) {
  if (l[0] == 'i') {
    Vec a;
    const bool ok = lireMpu(a);
    Serial.printf("%s | alimentation %.1f V, supercondensateur %.2f V | ADXL375 %s, MPU-6050 %s, radio %s\n", nomEtat(boitier.etat), alimentationV,
                  analogReadMilliVolts(BROCHE_SUPERCONDENSATEUR) * 2 / 1000.0f, adxlOk ? "ok" : "ABSENT", mpuOk ? "ok" : "ABSENT", radioOk ? "ok" : "ABSENTE");
    Serial.printf("GPS : %d satellites, %.6f %.6f%s, %.0f km/h, heure %lu\n", (int)gps.satellites.value(), latitude / 1e7, longitude / 1e7,
                  positionConnue ? "" : " (pas de position)", vitesseActuelle(), (unsigned long)heureGps());
    if (ok) Serial.printf("Inclinaison %.0f degrés%s\n", angleVerticale(a, verticale), verticaleConnue ? "" : " (verticale pas encore enregistrée)");
    static uint32_t avant = 0;
    static unsigned long quand = 0;
    Serial.printf("Mesures de choc : %.0f par seconde, FIFO pleine %lu fois | messages refusés %lu\n",
                  (mesuresLues - avant) * 1000.0 / max(1UL, millis() - quand), (unsigned long)mesuresPerdues, (unsigned long)refuses);
    avant = mesuresLues;
    quand = millis();
  } else if (l[0] == 'z') {
    if (mpuOk) garderVerticale(gravite);
    else Serial.println("MPU-6050 absent.");
  } else if (l[0] == 'c') {
    chocSimule = FREQUENCE_HZ / 10;
    Serial.println("Choc simulé.");
  } else if (l[0] == 'd' && l[1]) {
    lireEnregistrement(atoi(l + 1));
  } else if (l[0] == 'd') {
    File f = LittleFS.exists("/chocs.csv") ? LittleFS.open("/chocs.csv", "r") : File();
    while (f && f.available()) Serial.write(f.read());
  } else if (strcmp(l, "effacer") == 0) {
    LittleFS.format();
    memoire.putUShort("choc", 0);
    Serial.println("Enregistrements effacés.");
  } else {
    Serial.println("i mesures | z verticale (véhicule à plat, à l'arrêt) | c choc simulé | d liste des chocs | d 3 enregistrement n° 3 | effacer");
  }
}
