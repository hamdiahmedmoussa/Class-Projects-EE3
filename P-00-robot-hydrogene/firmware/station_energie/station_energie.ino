/*
  LA STATION D'ÉNERGIE DU ROBOT À HYDROGÈNE (projet P-00, année 1) · ESP32
  Mesure le soleil, le vent, la batterie et l'électrolyseur ; surveille la sécurité de l'hydrogène ;
  enregistre tout sur carte SD.

  Fichiers :
    hydrogene.h, energie.h         la logique et la simulation, testées sans carte (tests/)
    materiel.h, journal.h          capteurs, broches, carte SD
    config.h                       réglages

  ⚠️ AUCUN HYDROGÈNE sans encadrant présent ni procédure écrite signée (essai S0).
  ⚠️ Ce programme est une protection EN PLUS. L'arrêt d'urgence et le détecteur certifié doivent couper
     l'électrolyseur et la vanne par le CÂBLAGE, sans passer par l'ESP32.
  ⚠️ Le relais de l'électrolyseur fait des étincelles : dans un coffret fermé, loin et plus bas que le circuit H2.

  Bouton (3 s), sur place : démarrer, arrêter, ou acquitter une alarme. Aucune commande à distance.
  Moniteur série, 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour la liste des commandes.
*/
#include <Preferences.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "hydrogene.h"
#include "energie.h"
#include "materiel.h"
#include "journal.h"

Preferences memoire;
Production production;
Batterie batterie;
Bilan bilan;
Simulation simu;
Mesures mesures;
MesureDC solaire, eolien, accu, electrolyseur;
float vent = 0, tSondes[NB_SONDES] = {ABSENT, ABSENT, ABSENT, ABSENT};
uint8_t adresses[NB_SONDES][8] = {};
uint32_t secondes = 0;
long long simuS = HEURE_PLAUSIBLE + 8 * 3600;
bool appuiReconnu = false;                 // bouton tenu 3 s, à traiter à la prochaine seconde

long long maintenant() { return MODE_SIMULATION ? simuS : lireHorloge(); }
float plusGrand(float a, float b) { return !present(a) || b > a ? b : a; }

// ================== SORTIES (une seule fonction) ==================
/** Pour arrêter : l'électrolyseur d'abord, puis la vanne. Pour démarrer : la vanne d'abord. */
void appliquerSorties() {
  const bool permis = HYDROGENE_AUTORISE && !MODE_SIMULATION;
  const bool elec = permis && electrolyseurEnMarche(production), vanne = permis && vanneOuverte(production);
  if (!elec) digitalWrite(BROCHE_ELECTROLYSEUR, LOW);
  digitalWrite(BROCHE_VANNE, vanne);
  if (elec) digitalWrite(BROCHE_ELECTROLYSEUR, HIGH);
  digitalWrite(BROCHE_VENTILATEUR, !MODE_SIMULATION && ventiler(production));
}

void noterEvenement(const char* detail) {
  const long long t = maintenant();
  Serial.printf("%s  %s%s%s  (%.1f bar, %.1f NL estimés)\n", texteHeure(t, true).c_str(), nomEtat(production.etat), *detail ? " : " : "", detail,
                mesures.pression[0], production.litres);
  if (MODE_SIMULATION) return;
  ajouterLigne("/evenements.csv", ENTETE_EVENEMENTS,
               texteDate(t) + ";" + texteHeure(t, true) + ";" + nomEtat(production.etat) + ";" + detail + caseCsv(mesures.pression[0], 2) +
                 caseCsv(mesures.pression[1], 2) + caseCsv(mesures.cartoucheC, 1) + caseCsv(production.litres, 1));
}

// ================== MESURES ==================
void mesurerSimulation() {
  simuS++;
  avancerSimulation(simu, production, (simuS % 86400) / 3600.0f);
  mesures = mesurerSimulation(simu);
  solaire.watts = simu.solaireW;
  eolien.watts = simu.eolienW;
  electrolyseur.watts = simu.electrolyseurW;
  accu.volts = 13.2f;
  accu.amperes = (simu.solaireW + simu.eolienW - simu.electrolyseurW - 1) / 13.2f;
  batterie.soc = simu.soc;
  vent = simu.vent;
  tSondes[0] = tSondes[1] = simu.cartouche;
}

void mesurerReel() {
  solaire = lireIna226(0x40, SHUNT_SOLAIRE);
  eolien = lireIna226(0x41, SHUNT_EOLIEN);
  accu = lireIna226(0x44, SHUNT_BATTERIE);
  electrolyseur = lireIna226(0x45, SHUNT_ELECTROLYSEUR);
  if (present(accu.amperes)) compterCharge(batterie, accu.amperes, accu.volts);

  noInterrupts();
  const uint32_t n = impulsionsVent;
  impulsionsVent = 0;
  interrupts();
  vent += (n * 0.667f - vent) / 10;        // une impulsion par seconde = 0,667 m/s ; lissé sur ≈ 10 s

  if (secondes % 5 == 3) bus18b20.requestTemperatures();   // prêtes 0,75 s plus tard
  if (secondes % 5 == 0) for (int i = 0; i < NB_SONDES; i++) tSondes[i] = lireSonde(adresses[i]);

  mesures.arretUrgenceRelache = contactFerme(BROCHE_ARRET_URGENCE);
  mesures.detecteurOk = contactFerme(BROCHE_DETECTEUR);
  mesures.eau = contactFerme(BROCHE_EAU);
  for (int i = 0; i < 2; i++) {
    mesures.pression[i] = pressionBar(lireCapteur5V(BROCHE_PRESSION[i]));
    mesures.mq8[i] = mq8Volts(lireCapteur5V(BROCHE_MQ8[i]));
  }
  // Les deux sondes de cartouche doivent répondre : la plus chaude décide.
  mesures.cartoucheC = present(tSondes[0]) && present(tSondes[1]) ? max(tSondes[0], tSondes[1]) : ABSENT;
  mesures.electriqueOk = present(accu.volts) && present(electrolyseur.watts);
  mesures.soc = batterie.soc;
}

// ================== BILAN ET JOURNAL ==================
void verifierJour(long long t) {
  if (!t) return;
  const time_t s = t;
  tm d;
  gmtime_r(&s, &d);
  const uint32_t date = (d.tm_year + 1900) * 10000u + (d.tm_mon + 1) * 100 + d.tm_mday;
  if (bilan.date == date) return;
  if (bilan.date) {
    String l = String(bilan.date) + caseCsv(bilan.mesuresS / 3600.0, 1) + caseCsv(bilan.solaireWh, 0) + caseCsv(bilan.eolienWh, 0);
    l += caseCsv(bilan.batterieWh, 0) + caseCsv(bilan.electrolyseurWh, 0) + caseCsv(bilan.productionS / 3600.0, 2) + caseCsv(bilan.litres, 1);
    l += caseCsv(bilan.mesuresS ? bilan.ventSomme / bilan.mesuresS : (double)ABSENT, 2) + caseCsv(bilan.panneauMax, 1);
    l += caseCsv(bilan.pressionMax, 1) + caseCsv(bilan.cartoucheMax, 1) + caseCsv(bilan.socMin, 0) + caseCsv(bilan.alarmes, 0);
    Serial.println(ENTETE_BILANS);
    Serial.println(l);
    if (!MODE_SIMULATION) ajouterLigne("/bilans.csv", ENTETE_BILANS, l);
  }
  bilan = Bilan{};
  bilan.date = date;
}

void chaqueMinute(long long t) {
  String l = texteDate(t) + ";" + texteHeure(t, false);
  l += caseCsv(solaire.watts, 1) + caseCsv(solaire.volts, 2) + caseCsv(eolien.watts, 1) + caseCsv(eolien.volts, 2) + caseCsv(vent, 1);
  l += caseCsv(accu.amperes, 2) + caseCsv(accu.volts, 2) + caseCsv(batterie.soc, 0) + caseCsv(electrolyseur.watts, 1);
  l += caseCsv(mesures.pression[0], 2) + caseCsv(mesures.pression[1], 2) + caseCsv(mesures.mq8[0], 2) + caseCsv(mesures.mq8[1], 2);
  for (float x : tSondes) l += caseCsv(x, 1);
  l += String(";") + nomEtat(production.etat) + ";" + nomCause(production.cause) + caseCsv(production.litres, 1);
  if (MODE_SIMULATION) {
    if (secondes % 1800 == 0) Serial.println(l);
  } else if (!ajouterLigne(t ? "/" + texteDate(t) + ".csv" : String("/sans_date.csv"), ENTETE_MINUTES, l)) {
    Serial.println("!!! Carte SD absente ou pleine : la minute n'est pas enregistrée.");
  }
  if (secondes % 600 == 0 && !MODE_SIMULATION) {
    memoire.putFloat("soc", batterie.soc);
    memoire.putBytes("bilan", &bilan, sizeof(bilan));
  }
}

// ================== UNE SECONDE ==================
void uneSeconde() {
  secondes++;
  if (MODE_SIMULATION) mesurerSimulation();
  else mesurerReel();

  // D'abord la sécurité et les sorties, ensuite seulement l'écriture sur la carte (lente).
  const Etat avant = production.etat;
  const Cause causeAvant = production.cause;
  const float litresAvant = production.litres;
  // En simulation, on fait comme si l'hydrogène était autorisé : aucune sortie n'est commandée.
  const Refus refus = etapeProduction(production, mesures, appuiReconnu, electrolyseur.watts, HYDROGENE_AUTORISE || MODE_SIMULATION, QUANTITE_MAX_NL);
  const bool demande = appuiReconnu;
  appuiReconnu = false;
  appliquerSorties();
  if (production.etat != avant || production.cause != causeAvant) {
    if (production.etat == Etat::Alarme && avant != Etat::Alarme) bilan.alarmes++;
    noterEvenement(production.etat == Etat::Alarme ? nomCause(production.cause) : nomRefus(refus));
  } else if (demande && refus != Refus::Aucun) {
    Serial.printf("Démarrage refusé : %s\n", nomRefus(refus));
  }

  const long long t = maintenant();
  verifierJour(t);
  bilan.mesuresS++;
  if (solaire.watts > 0) bilan.solaireWh += solaire.watts / 3600;
  if (eolien.watts > 0) bilan.eolienWh += eolien.watts / 3600;
  if (electrolyseur.watts > 0) bilan.electrolyseurWh += electrolyseur.watts / 3600;
  if (present(accu.amperes)) bilan.batterieWh += accu.amperes * accu.volts / 3600;
  if (electrolyseurEnMarche(production)) bilan.productionS++;
  if (production.litres > litresAvant) bilan.litres += production.litres - litresAvant;
  bilan.ventSomme += vent;
  bilan.panneauMax = plusGrand(bilan.panneauMax, tSondes[2]);
  bilan.cartoucheMax = plusGrand(bilan.cartoucheMax, mesures.cartoucheC);
  for (float p : mesures.pression) if (p > bilan.pressionMax) bilan.pressionMax = p;
  if (batterie.soc < bilan.socMin) bilan.socMin = batterie.soc;
  if (secondes % 60 == 0) chaqueMinute(t);
}

// ================== BOUTON, SIGNAUX, CLAVIER ==================
void suivreBouton() {
  static unsigned long debut = 0;
  static bool fait = false;
  if (digitalRead(BROCHE_BOUTON) == HIGH) {
    debut = 0;
    fait = false;
    return;
  }
  if (!debut) debut = millis();
  if (!fait && millis() - debut >= 3000) fait = appuiReconnu = true;
}

void signaler() {
  const unsigned long m = millis();
  const bool alarme = production.etat == Etat::Alarme;
  digitalWrite(BROCHE_BUZZER, !MODE_SIMULATION && (alarme ? m % 600 < 300 : production.etat == Etat::Ventilation && m % 2000 < 100));
  digitalWrite(BROCHE_LED, alarme ? m % 300 < 150 : electrolyseurEnMarche(production) || m % 3000 < 50);
}

/** Essai H0 : pression et température notées maintenant, comparées à la prochaine commande f. */
void essaiEtancheite() {
  static float p1 = ABSENT, t1 = ABSENT;
  static unsigned long quand = 0;
  const float p = mesures.pression[0], t = mesures.cartoucheC;
  if (!present(p) || !present(t)) {
    Serial.println("Il faut le capteur de pression 1 et les deux sondes de cartouche.");
    return;
  }
  if (present(p1)) {
    Serial.printf("Après %.1f min : %.2f bar à %.1f °C, perte corrigée %.2f %% (critère H0 : moins de 1 %% en 1 h)\n", (millis() - quand) / 60000.0, p, t,
                  pertePourcent(p1, t1, p, t));
  } else {
    p1 = p;
    t1 = t;
    quand = millis();
    Serial.printf("Départ : %.2f bar à %.1f °C. Taper f de nouveau après 1 h. Le premier essai se fait à l'AZOTE.\n", p, t);
  }
}

void executer(const char* l) {
  int n = 0, p = 0;
  float a = 0, b = 0;
  if (l[0] == 'i') {
    Serial.printf("Solaire %.1f V %.1f W | éolien %.1f V %.1f W (vent %.1f m/s) | batterie %.2f V %.2f A %.0f %% | électrolyseur %.1f W\n", solaire.volts,
                  solaire.watts, eolien.volts, eolien.watts, vent, accu.volts, accu.amperes, batterie.soc, electrolyseur.watts);
    Serial.printf("Pressions %.2f et %.2f bar | MQ-8 %.2f et %.2f V (air propre %.2f et %.2f) | cartouche %.1f °C | « nan » = pas mesuré\n", mesures.pression[0],
                  mesures.pression[1], mesures.mq8[0], mesures.mq8[1], production.mq8Propre[0], production.mq8Propre[1], mesures.cartoucheC);
    Serial.printf("Arrêt d'urgence %s | détecteur %s | eau %s | hydrogène %s | %s %s\n", mesures.arretUrgenceRelache ? "relâché" : "ENFONCÉ",
                  mesures.detecteurOk ? "ok" : "ALARME ou absent", mesures.eau ? "ok" : "MANQUE", HYDROGENE_AUTORISE ? "autorisé" : "INTERDIT",
                  nomEtat(production.etat), nomCause(production.cause));
  } else if (l[0] == 'f') {
    essaiEtancheite();
  } else if (sscanf(l, "m %f %f", &a, &b) == 2 && a > 0 && b > 0) {
    const double nl = litresDepuisMasse(a);
    Serial.printf("%.2f g de H2 = %.1f NL | %.2f Wh/NL | rendement PCI %.0f %%\n", a, nl, whParLitre(b, nl), rendementPci(b, nl));
  } else if (MODE_SIMULATION && l[0] == 'd') {
    appuiReconnu = true;                   // en simulation seulement : le bouton au clavier
  } else if (MODE_SIMULATION && sscanf(l, "z %d", &n) == 1 && n >= 1 && n <= 4) {
    bool* panne[] = {&simu.fuite, &simu.sansEau, &simu.urgence, &simu.surpression};
    *panne[n - 1] = !*panne[n - 1];
    Serial.println(*panne[n - 1] ? "Panne simulée." : "Panne terminée.");
  } else if (!MODE_SIMULATION && l[0] == 'h') {
    int an, mo, j, h, mi;
    if (sscanf(l + 1, "%d-%d-%d %d:%d", &an, &mo, &j, &h, &mi) == 5 && an >= 2026 && an <= 2099 && mo >= 1 && mo <= 12 && j >= 1 && j <= 31 && h >= 0 &&
        h <= 23 && mi >= 0 && mi <= 59) {
      reglerHorloge(an, mo, j, h, mi);
      Serial.println(lireHorloge() ? "Horloge réglée." : "L'horloge DS3231 ne répond pas.");
    } else {
      Serial.println("Exemple : h 2026-12-25 14:30");
    }
  } else if (!MODE_SIMULATION && l[0] == 'l') {
    for (int i = 0; i < bus18b20.getDeviceCount(); i++) {
      DeviceAddress x;
      if (bus18b20.getAddress(x, i)) Serial.printf("  n° %d  %.1f °C\n", i + 1, bus18b20.getTempC(x));
    }
    Serial.println("Positions : 1 cartouche A, 2 cartouche B, 3 panneau, 4 bain");
  } else if (!MODE_SIMULATION && sscanf(l, "p %d %d", &n, &p) == 2 && n >= 1 && p >= 1 && p <= NB_SONDES) {
    DeviceAddress x;
    if (!bus18b20.getAddress(x, n - 1)) {
      Serial.println("Pas de sonde avec ce numéro (commande l).");
      return;
    }
    for (auto& s : adresses) if (memcmp(s, x, 8) == 0) memset(s, 0, 8);   // une sonde = une seule position
    memcpy(adresses[p - 1], x, 8);
    memoire.putBytes("sondes", adresses, sizeof(adresses));
    Serial.printf("Sonde %d : %s\n", n, NOM_SONDE[p - 1]);
  } else {
    Serial.println(
      "i                    mesures\n"
      "h 2026-12-25 14:30   régler l'horloge (heure de Djibouti)\n"
      "l | p 2 1            liste des sondes | la sonde n° 2 est à la position 1\n"
      "f                    essai d'étanchéité H0 : taper au début, puis après 1 h\n"
      "m 1.8 110            essai H2 : 1,8 g de H2 pesés pour 110 Wh -> Wh/NL et rendement");
    if (MODE_SIMULATION) Serial.println("d                    appui sur le bouton\nz 1 | 2 | 3 | 4      fuite | plus d'eau | arrêt d'urgence | surpression");
  }
}

void lireClavier() {
  static char ligne[40];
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

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  for (int b : {BROCHE_ELECTROLYSEUR, BROCHE_VANNE, BROCHE_VENTILATEUR, BROCHE_BUZZER, BROCHE_LED}) {   // d'abord : tout coupé
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  for (int b : {BROCHE_ARRET_URGENCE, BROCHE_DETECTEUR, BROCHE_EAU, BROCHE_BOUTON, BROCHE_ANEMOMETRE}) pinMode(b, INPUT_PULLUP);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Station d'énergie (SIMULATION : aucune sortie commandée)" : "Station d'énergie");
  if (!HYDROGENE_AUTORISE) Serial.println("Hydrogène INTERDIT dans config.h : mesures d'énergie seulement.");
  Serial.println("Taper ? pour la liste des commandes.");
  if (!MODE_SIMULATION) {
    memoire.begin("station");
    batterie.soc = memoire.getFloat("soc", 50);
    if (memoire.getBytesLength("bilan") == sizeof(bilan)) memoire.getBytes("bilan", &bilan, sizeof(bilan));
    if (memoire.getBytesLength("sondes") == sizeof(adresses)) memoire.getBytes("sondes", adresses, sizeof(adresses));
    Wire.begin(21, 22);
    Wire.setTimeOut(50);
    pinMode(BROCHE_CS_SD, OUTPUT);
    digitalWrite(BROCHE_CS_SD, HIGH);
    SPI.begin(18, 19, 23);
    bus18b20.begin();
    bus18b20.setWaitForConversion(false);
    bus18b20.requestTemperatures();
    attachInterrupt(digitalPinToInterrupt(BROCHE_ANEMOMETRE), surVent, FALLING);
    lireIna226(0x44, SHUNT_BATTERIE);      // la première lecture règle le module
    lireIna226(0x45, SHUNT_ELECTROLYSEUR);
    delay(900);
    for (int i = 0; i < NB_SONDES; i++) tSondes[i] = lireSonde(adresses[i]);
    if (!lireHorloge()) Serial.println("Horloge absente ou pas réglée : commande h.");
    noterEvenement("ALLUMAGE");
  }
  // Chien de garde : bloqué 5 s, l'ESP32 redémarre, et ses sorties retombent à 0 (tout coupé).
  const esp_task_wdt_config_t garde = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static unsigned long derniere = millis();
  if (millis() - derniere >= 1000) {
    derniere += 1000;
    for (int i = 0; i < (MODE_SIMULATION ? 60 : 1); i++) uneSeconde();
  }
  suivreBouton();
  signaler();
  lireClavier();
  delay(1);
}
