/*
  L'ÉOLIENNE DE TOIT (projet U-06) · ESP32
  Mesure le vent, desserre ou serre le frein, compte l'énergie le jour et la nuit, et alimente
  d'abord les usages prioritaires. Avec STATION_SEULE (config.h), c'est la station de vent de la
  campagne de mesure.

  Fichiers :
    vent.h, frein.h, energie.h, simulation.h   la logique, testée sans carte (tests/)
    materiel.h, journal.h                      capteurs, carte SD
    config.h                                   réglages

  ⚠️ Rotor en mouvement : zone balisée de 5 m, arrêt d'urgence à portée de main, encadrant présent.
  ⚠️ Avant toute intervention : frein à disque serré ET goupille posée. Le frein électrique ne suffit pas.

  Moniteur série, 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour la liste des commandes.
  Bouton : appui de 3 s = maintenance (frein serré), encore 3 s = réarmement.
  LED : clignote en marche, fixe = frein serré.
*/
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "vent.h"
#include "frein.h"
#include "energie.h"
#include "simulation.h"
#include "materiel.h"
#include "journal.h"

struct Reglages {
  float a = 0.667f, b = 0;                 // étalonnage de l'anémomètre (essai E1)
  uint8_t sondes[2][8] = {};
} reglages;

Preferences memoire;
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
bool ecranPresent = false;

StatVent vent;
Frein frein;
Batterie batterie;
Charges charges;
Bilan bilan;
Simulation simu;
Tachymetre tachyVent, tachyRotor;
MesuresFrein mesures;
MesureDC eolien, solaire, accu;
float tBatterie = ABSENT, tBoitier = ABSENT, direction = ABSENT;
double eolienMinuteW = 0, solaireMinuteW = 0, toursMinute = 0;   // moyennes de la minute, pour la courbe de puissance
int nEolien = 0, nSolaire = 0, nTours = 0;
bool nuit = false;
uint32_t secondes = 0;
long long simuS = HEURE_PLAUSIBLE + 15 * 3600;

long long maintenant() { return MODE_SIMULATION ? simuS : lireHorloge(); }

// ================== SORTIES ==================
/** LA SEULE fonction qui touche au frein. HIGH = desserré. */
void appliquerFrein() { digitalWrite(BROCHE_FREIN, desserre(frein) && !MODE_SIMULATION && !STATION_SEULE); }
void appliquerCharges() {
  const bool permis = !MODE_SIMULATION && !STATION_SEULE;
  digitalWrite(BROCHE_PRIORITAIRE, permis && charges.prioritaire);
  digitalWrite(BROCHE_SECONDAIRE, permis && charges.secondaire);
}

// ================== MÉMOIRE ==================
struct Sauvegarde {
  Bilan bilan;
  float soc;
  bool defaut;                             // un DEFAUT ne doit pas s'effacer avec une coupure de courant
  Cause cause;
  int survitesses;
};
void sauver() {
  if (MODE_SIMULATION) return;
  const Sauvegarde s = {bilan, batterie.soc, frein.etat == Etat::Defaut, frein.cause, frein.survitessesDuJour};
  memoire.putBytes("journee", &s, sizeof(s));
}
void restaurer() {
  Sauvegarde s;
  if (memoire.getBytesLength("reglages") == sizeof(reglages)) memoire.getBytes("reglages", &reglages, sizeof(reglages));
  if (memoire.getBytesLength("journee") != sizeof(s)) return;
  memoire.getBytes("journee", &s, sizeof(s));
  bilan = s.bilan;
  batterie.soc = s.soc;
  frein.survitessesDuJour = s.survitesses;
  if (s.defaut) passer(frein, Etat::Defaut, s.cause);
}

void noterEvenement(const char* etat, const char* cause) {
  const long long t = maintenant();
  Serial.printf("%s  %s%s%s  (vent 10 min %.1f, rafale %.1f m/s, rotor %.0f tr/min)\n", texteHeure(t, true).c_str(), etat,
                *cause ? " : " : "", cause, mesures.moyenne10, mesures.rafale, mesures.tours);
  if (MODE_SIMULATION) return;
  String l = texteDate(t) + ";" + texteHeure(t, true) + ";" + etat + ";" + cause;
  l += caseCsv(mesures.moyenne10, 1) + caseCsv(mesures.rafale, 1) + caseCsv(mesures.tours, 0) + caseCsv(eolien.volts, 1) + caseCsv(accu.volts, 2);
  ajouterLigne("/evenements.csv", ENTETE_EVENEMENTS, l);
}

// ================== MESURES ==================
void mesurerSimulation() {
  simuS++;
  avancerSimulation(simu, desserre(frein), (simuS % 86400) / 3600.0f);
  mesures.vent = simu.anemometreCasse ? 0 : simu.vent;
  mesures.tours = simu.hallCasse ? 0 : simu.tours;
  direction = 90;
  eolien.volts = simu.busV;
  eolien.watts = simu.eolienW;
  solaire.watts = simu.solaireW;
  solaire.amperes = simu.solaireW / 14;
  accu.volts = 13.3f;
  accu.amperes = (simu.eolienW + simu.solaireW - 0.5f - (charges.prioritaire ? 10 : 0) - (charges.secondaire ? 10 : 0)) / 13.3f;
}

void mesurerReel() {
  mesures.vent = vitesseVent(lireFrequence(anemometre, tachyVent), reglages.a, reglages.b);
  mesures.tours = lireFrequence(hall, tachyRotor) * 60;
  direction = lireDirection();
  if (!STATION_SEULE) {
    eolien = lireIna228();
    solaire = lireIna226(0x41);
    accu = lireIna226(0x44);
  }
  if (secondes % 10 == 8) bus18b20.requestTemperatures();   // prêtes 0,75 s plus tard
  if (secondes % 10 == 0) {
    tBatterie = lireSonde(reglages.sondes[0]);
    tBoitier = lireSonde(reglages.sondes[1]);
  }
}

// ================== TÂCHES ==================
void chaqueMinute(long long t) {
  const MinuteVent m = finirMinute(vent);
  const double p = nEolien ? eolienMinuteW / nEolien : (double)ABSENT;
  const double tours = nTours ? toursMinute / nTours : (double)ABSENT;
  String l = texteDate(t) + ";" + texteHeure(t, false);
  l += caseCsv(m.moyenne, 2) + caseCsv(m.ecart, 2) + caseCsv(m.rafale, 1) + caseCsv(m.direction, 0);
  l += caseCsv(mesures.moyenne10, 2) + caseCsv(turbulence10(vent), 3) + caseCsv(m.secondes, 0) + caseCsv(nuit, 0);
  l += caseCsv(tours, 1) + caseCsv(lambda(tours, m.moyenne), 2) + caseCsv(p, 2) + caseCsv(eolien.volts, 1);
  l += caseCsv(nSolaire ? solaireMinuteW / nSolaire : (double)ABSENT, 1) + caseCsv(accu.amperes, 2) + caseCsv(accu.volts, 2);
  l += caseCsv(STATION_SEULE ? ABSENT : batterie.soc, 0) + caseCsv(tBatterie, 1) + caseCsv(tBoitier, 1);
  l += String(";") + (STATION_SEULE ? "STATION" : nomEtat(frein.etat)) + caseCsv(charges.prioritaire, 0) + caseCsv(charges.secondaire, 0);
  eolienMinuteW = solaireMinuteW = toursMinute = 0;
  nEolien = nSolaire = nTours = 0;

  if (MODE_SIMULATION) {
    if (secondes % 600 == 0) Serial.println(l);
  } else if (!ajouterLigne(t ? "/" + texteDate(t) + ".csv" : String("/sans_date.csv"), ENTETE_MINUTES, l)) {
    Serial.println("!!! Carte SD absente ou pleine : la minute n'est pas enregistrée.");
  }
  if (secondes % 600 == 0) sauver();
}

void verifierJour(long long t, const Soleil& s) {
  const long j = numeroJour(t, s);
  if (bilan.jour == j) return;
  if (bilan.jour >= 0) {
    const String l = ligneBilan(bilan);
    Serial.println(ENTETE_BILANS);
    Serial.println(l);
    if (!MODE_SIMULATION) ajouterLigne("/bilans.csv", ENTETE_BILANS, l);
  }
  bilan = Bilan{};
  bilan.jour = j;
  frein.survitessesDuJour = 0;
}

void uneSeconde(float dureeS) {
  secondes++;
  if (MODE_SIMULATION) mesurerSimulation();
  else mesurerReel();
  const long long t = maintenant();

  ajouterVent(vent, mesures.vent, direction);
  mesures.ventMinute += (mesures.vent - mesures.ventMinute) / 60;   // moyenne glissante d'environ une minute
  mesures.moyenne10 = moyenne10(vent);
  mesures.rafale = vent.rafale;

  if (!STATION_SEULE) {
    mesures.electriqueOk = present(eolien.volts) && present(solaire.volts + solaire.watts) && present(accu.volts);
    if (MODE_SIMULATION) mesures.electriqueOk = true;
    mesures.busV = eolien.volts;
    mesures.eolienW = eolien.watts;
    mesures.batterieV = accu.volts;
    mesures.batterieC = tBatterie;
    const Etat avant = frein.etat;
    etapeFrein(frein, mesures);
    appliquerFrein();                      // d'abord le frein, ensuite l'écriture sur la carte (lente)
    if (frein.etat != avant) {
      if (frein.etat != Etat::Marche) bilan.freinages++;
      noterEvenement(nomEtat(frein.etat), nomCause(frein.cause));
      sauver();
    }
    if (present(accu.amperes)) compterCharge(batterie, accu.amperes, accu.volts, dureeS);
    deciderCharges(charges, batterie.soc);
    appliquerCharges();
    if (vitesseFreineeTropHaute(frein, mesures.tours) && secondes % 60 == 0)
      Serial.println("!!! Le rotor tourne à plus de 60 tr/min malgré le frein : le bloquer à la main par vent faible.");
  }

  if (t) {
    const time_t x = t;
    tm d;
    gmtime_r(&x, &d);
    const Soleil s = leverCoucher(d.tm_yday + 1, LATITUDE, LONGITUDE, 3);
    nuit = faitNuit((t % 86400) / 3600.0f, s, solaire.amperes);
    verifierJour(t, s);
    Instant i;
    i.nuit = nuit;
    i.marche = desserre(frein);
    i.vent = mesures.vent;
    i.rafale = mesures.rafale;
    i.tours = mesures.tours;
    i.eolienW = eolien.watts;
    i.solaireW = solaire.watts;
    i.batterieW = accu.amperes * accu.volts;
    i.soc = batterie.soc;
    ajouterInstant(bilan, i, dureeS);
    if (tBoitier > bilan.boitierMax || !present(bilan.boitierMax)) bilan.boitierMax = tBoitier;
    if (tBatterie > bilan.batterieMaxC || !present(bilan.batterieMaxC)) bilan.batterieMaxC = tBatterie;
  }
  if (present(eolien.watts)) { eolienMinuteW += eolien.watts; nEolien++; }
  if (present(solaire.watts)) { solaireMinuteW += solaire.watts; nSolaire++; }
  if (!STATION_SEULE) { toursMinute += mesures.tours; nTours++; }
  if (secondes % 60 == 0) chaqueMinute(t);
}

// ================== ÉCRAN, BOUTON, CLAVIER ==================
void afficherEcran() {
  if (!ecranPresent) return;
  ecran.clearDisplay();
  if (!nuit || digitalRead(BROCHE_BOUTON) == LOW) {   // éteint la nuit, sauf bouton appuyé
    ecran.setTextColor(SSD1306_WHITE);
    ecran.setCursor(0, 0);
    ecran.setTextSize(2);
    ecran.printf("%.1f m/s\n", mesures.vent);
    ecran.setTextSize(1);
    ecran.setCursor(0, 20);
    ecran.printf("10min %.1f raf %.1f\n", mesures.moyenne10, mesures.rafale);
    if (STATION_SEULE) {
      ecran.printf("Direction %.0f\n%s\n", direction, carteOk ? "Carte SD ok" : "CARTE SD ABSENTE");
    } else {
      ecran.printf("Rotor %.0f  %.0f W\n", mesures.tours, mesures.eolienW);
      ecran.printf("Nuit %.0f Wh  Bat %.0f%%\n", bilan.eolienNuitWh, batterie.soc);
      ecran.println(nomEtat(frein.etat));
    }
  }
  ecran.display();
}

void basculerMaintenance() {
  if (frein.etat == Etat::Maintenance || frein.etat == Etat::Defaut) rearmer(frein);
  else demanderMaintenance(frein);
  appliquerFrein();
  noterEvenement(nomEtat(frein.etat), "demande manuelle");
  sauver();
}

void suivreBouton() {
  static unsigned long debut = 0;
  static bool fait = false;
  if (STATION_SEULE || digitalRead(BROCHE_BOUTON) == HIGH) {
    debut = 0;
    fait = false;
    return;
  }
  if (!debut) debut = millis();
  if (!fait && millis() - debut >= 3000) {
    fait = true;
    basculerMaintenance();
  }
}

void listerSondes() {
  const int nb = bus18b20.getDeviceCount();
  Serial.printf("%d sonde(s). Chauffe-en une avec la main pour la reconnaître.\n", nb);
  for (int i = 0; i < nb; i++) {
    DeviceAddress a;
    if (bus18b20.getAddress(a, i)) Serial.printf("  n° %d  %.1f °C\n", i + 1, bus18b20.getTempC(a));
  }
}

void executer(const char* ligne) {
  const char c = ligne[0];
  const char* reste = ligne + 1;
  bool ok = true;
  if (c == 'i') {
    Serial.printf("Vent %.2f m/s (%.2f Hz), 10 min %.2f, rafale %.2f, direction %.0f | v = %.4f x f + %.3f\n", mesures.vent, tachyVent.hz,
                  mesures.moyenne10, mesures.rafale, direction, reglages.a, reglages.b);
    Serial.printf("Rotor %.0f tr/min | éolien %.1f V %.2f A %.1f W | solaire %.2f A %.1f W | batterie %.2f V %.2f A %.0f %%\n", mesures.tours,
                  eolien.volts, eolien.amperes, eolien.watts, solaire.amperes, solaire.watts, accu.volts, accu.amperes, batterie.soc);
    Serial.printf("Frein : %s %s | batterie %.1f °C, boîtier %.1f °C | %s | carte SD %s | « nan » = pas mesuré\n", nomEtat(frein.etat),
                  nomCause(frein.cause), tBatterie, tBoitier, nuit ? "nuit" : "jour", carteOk ? "ok" : "ABSENTE");
  } else if (c == 'b') {
    Serial.println(ENTETE_BILANS);
    if (bilan.jour >= 0) Serial.println(ligneBilan(bilan));
  } else if ((c == 'm' || c == 'r') && !STATION_SEULE) {
    const bool arrete = frein.etat == Etat::Maintenance || frein.etat == Etat::Defaut;
    if ((c == 'r') == arrete) basculerMaintenance();
    else Serial.println(c == 'm' ? "Déjà à l'arrêt." : "Rien à réarmer.");
  } else if (c == 'h' && !MODE_SIMULATION) {
    int a, mo, j, h, mi;
    ok = sscanf(reste, "%d-%d-%d %d:%d", &a, &mo, &j, &h, &mi) == 5 && a >= 2026 && a <= 2099 && mo >= 1 && mo <= 12 && j >= 1 && j <= 31 &&
         h >= 0 && h <= 23 && mi >= 0 && mi <= 59;
    if (ok) {
      reglerHorloge(a, mo, j, h, mi);
      Serial.println(lireHorloge() ? "Horloge réglée." : "L'horloge DS3231 ne répond pas.");
    }
  } else if (c == 'c' && !MODE_SIMULATION) {
    float a, b;
    ok = sscanf(reste, "%f %f", &a, &b) == 2 && a > 0.3f && a < 1.5f && b > -1 && b < 2;
    if (ok) {
      reglages.a = a;
      reglages.b = b;
      memoire.putBytes("reglages", &reglages, sizeof(reglages));
      Serial.println("Étalonnage enregistré.");
    }
  } else if (c == 'l' && !MODE_SIMULATION) {
    listerSondes();
  } else if (c == 'p' && !MODE_SIMULATION) {
    int n, p;
    DeviceAddress a;
    ok = sscanf(reste, "%d %d", &n, &p) == 2 && n >= 1 && p >= 1 && p <= 2 && bus18b20.getAddress(a, n - 1);
    if (ok) {
      memcpy(reglages.sondes[p - 1], a, 8);
      memoire.putBytes("reglages", &reglages, sizeof(reglages));
      Serial.println(p == 1 ? "Sonde de la batterie." : "Sonde du boîtier.");
    }
  } else if (c == 'w' && MODE_SIMULATION) {
    float v;
    ok = sscanf(reste, "%f", &v) == 1 && v >= 0 && v <= 40;
    if (ok) simu.ventMoyen = v;
  } else if (c == 'z' && MODE_SIMULATION) {
    bool* panne[] = {&simu.anemometreCasse, &simu.hallCasse, &simu.batterieDebranchee};
    const int n = atoi(reste);
    ok = n >= 1 && n <= 3;
    if (ok) {
      *panne[n - 1] = !*panne[n - 1];
      Serial.println(*panne[n - 1] ? "Panne simulée." : "Panne terminée.");
    }
  } else {
    Serial.println(
      "i                    mesures          b   bilan de la journée\n"
      "m                    maintenance : frein serré\n"
      "r                    réarmer après une maintenance ou un défaut\n"
      "h 2026-12-25 14:30   régler l'horloge (heure de Djibouti)\n"
      "c 0.667 0            étalonnage de l'anémomètre : v = a x f + b (essai E1)\n"
      "l | p 2 1            liste des sondes | la sonde n° 2 est sur la batterie (1) ou dans le boîtier (2)");
    if (MODE_SIMULATION) Serial.println("w 18                 vent moyen de 18 m/s\nz 1 | z 2 | z 3      anémomètre cassé | capteur du rotor cassé | batterie débranchée");
  }
  if (!ok) Serial.println("Commande mal écrite. Taper ? pour voir des exemples.");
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
  pinMode(BROCHE_FREIN, OUTPUT);           // d'abord : frein serré, charges coupées
  digitalWrite(BROCHE_FREIN, LOW);
  pinMode(BROCHE_PRIORITAIRE, OUTPUT);
  pinMode(BROCHE_SECONDAIRE, OUTPUT);
  appliquerCharges();
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  pinMode(BROCHE_LED, OUTPUT);
  setCpuFrequencyMhz(80);                  // moins de consommation (exigence X11)

  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Éolienne (SIMULATION : frein toujours serré)" : STATION_SEULE ? "Station de vent" : "Éolienne");
  Serial.println("Taper ? pour la liste des commandes.");
  Wire.begin(21, 22);
  Wire.setTimeOut(50);
  Wire.beginTransmission(0x3C);
  ecranPresent = Wire.endTransmission() == 0 && ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);
  if (!MODE_SIMULATION) {
    memoire.begin("eolienne");
    restaurer();
    preparerMateriel();
    if (!lireHorloge()) Serial.println("Horloge absente ou pas réglée : commande h.");
    noterEvenement("ALLUMAGE", esp_reset_reason() == ESP_RST_TASK_WDT ? "programme bloque, chien de garde" : "");
  }

  // Chien de garde : bloqué 5 s, l'ESP32 redémarre, et le frein se serre pendant ce temps.
  const esp_task_wdt_config_t garde = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static unsigned long derniereSeconde = millis(), dernierEcran = 0;
  const unsigned long m = millis();
  if (m - derniereSeconde >= 1000) {
    const float duree = (m - derniereSeconde) / 1000.0f;
    derniereSeconde = m;
    if (MODE_SIMULATION) {
      for (int i = 0; i < 60; i++) uneSeconde(1);
    } else {
      uneSeconde(duree);
    }
  }
  if (m - dernierEcran >= 2000) {
    dernierEcran = m;
    afficherEcran();
  }
  digitalWrite(BROCHE_LED, STATION_SEULE ? m % 5000 < 50 : !desserre(frein) || m % 1000 < 100);
  suivreBouton();
  lireClavier();
  delay(1);
}
