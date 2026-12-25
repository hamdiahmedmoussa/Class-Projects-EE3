/*
  LA STATION DE MESURE DE L'EAU SOLAIRE (projet U-01) · ESP32
  Chaque minute : températures, humidités, soleil, salinité et poids de l'eau produite, sur carte SD.
  Chaque matin à 6 h : le bilan de la journée (litres, rendement, kWh par litre).

  Fichiers :
    physique.h, bilan.h, surveillance.h, simulation.h   la logique, testée sans carte (tests/)
    materiel.h                                          les capteurs
    enregistrement.h                                    la carte SD
    config.h                                            les réglages

  ⚠️ L'eau produite n'est PAS potable avant l'analyse en laboratoire (essai T2) et l'accord des encadrants.

  Moniteur série, 115200 bauds, fin de ligne « Nouvelle ligne ». Taper ? pour la liste des commandes.
*/
#include <Preferences.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "physique.h"
#include "bilan.h"
#include "surveillance.h"
#include "simulation.h"
#include "materiel.h"
#include "enregistrement.h"

/** Étalonnages, gardés en mémoire. */
struct Etalonnages {
  int32_t zero[2] = {0, 0};
  float grammesParPoint[2] = {0, 0};      // 0 = balance pas encore étalonnée : masse absente
  float wattsParAmpere = 1000 / 0.18f;    // ESTIMATION (0,18 A en plein soleil), à régler en M0
  float facteurTds = 1;
  uint8_t sondes[NB_SONDES][8] = {};      // adresse du DS18B20 placé à chaque position
  char essai[9] = "libre";
  ModeVentilateur ventilateur = VENTILATEUR_ARRET;
} reglages;

Preferences memoire;
Bilan bilan;
Pesee pesees[2];
Mesures mesures;
Simulation simu;
uint32_t capteursVus = 0;
uint16_t alarmes = 0;
bool ventilateur = false;

Moyenne courantCellule, puissance;        // une valeur par seconde, moyenne sur la minute
long long derniereMesureS = 0;            // à l'horloge ; sert à mesurer les coupures de courant
unsigned long derniereMesureMs = 0;
long long simuS = HEURE_PLAUSIBLE + 6 * 3600;

long long maintenant() { return MODE_SIMULATION ? simuS : lireHorloge(); }

// ================== MÉMOIRE ==================
struct Sauvegarde {                       // pour reprendre la journée après une coupure
  Bilan bilan;
  Pesee pesees[2];
  long long quandS;
};

template <typename T> bool charger(const char* nom, T& x) {
  return memoire.getBytesLength(nom) == sizeof(T) && memoire.getBytes(nom, &x, sizeof(T)) == sizeof(T);
}
void garderReglages() {
  if (!MODE_SIMULATION) memoire.putBytes("reglages", &reglages, sizeof(reglages));
}
void garderJournee() {
  if (MODE_SIMULATION || !derniereMesureS) return;
  Sauvegarde s;
  s.bilan = bilan;
  s.pesees[0] = pesees[0];
  s.pesees[1] = pesees[1];
  s.quandS = derniereMesureS;
  memoire.putBytes("journee", &s, sizeof(s));
}

// ================== MESURES ==================
/** Chaque seconde : le soleil (nuages) et la consommation (Wi-Fi, ventilateur) varient vite. */
void mesureRapide() {
  float v, a;
  if (lireIna219(0x40, v, a)) ajouter(courantCellule, a > 0 ? a : 0);
  if (lireIna219(0x41, v, a)) ajouter(puissance, a > 0 ? v * a : 0);
}

Mesures lireCapteurs() {
  Mesures m;
  lireSht31(Wire, 0x44, m.tAir, m.hrAir);
  lireSht31(Wire, 0x45, m.tCaisson, m.hrCaisson);
  lireSht31(Wire1, 0x44, m.tSortie, m.hrSortie);
  m.tAbsorbeur = lireThermocouple();
  for (int i = 0; i < NB_SONDES; i++) m.sondes[i] = lireSonde(reglages.sondes[i]);
  for (int i = 0; i < 2; i++) {
    int32_t brut;
    if (reglages.grammesParPoint[i] != 0 && lireBalance(i, brut)) m.masse[i] = (brut - reglages.zero[i]) * reglages.grammesParPoint[i];
  }
  // La bouteille est à l'ombre : son eau est à peu près à la température de l'air.
  m.tds = salinite(lireVolts(BROCHE_TDS), present(m.tAir) ? m.tAir : 25, reglages.facteurTds);
  m.eclairement = valeur(courantCellule) * reglages.wattsParAmpere;
  m.puissance = valeur(puissance);
  m.batterie = lireBatterie();
  courantCellule = Moyenne{};
  puissance = Moyenne{};
  return m;
}

// ================== BILAN ==================
void afficherBilan(const Bilan& b) {
  if (b.jour < 0) {
    Serial.println("Pas encore de bilan : l'horloge n'est pas réglée.");
    return;
  }
  char date[11];
  dateDuJour(b.jour, date);
  Serial.printf("--- Bilan du %s, essai %s (%.1f h mesurées%s)\n", date, reglages.essai, b.minutes / 60, complete(b) ? "" : ", journée incomplète");
  const double surfaces[2] = {SURFACE_1_M2, SURFACE_2_M2};
  for (int i = 0; i < 2; i++) {
    const Indicateurs r = indicateurs(b, i, surfaces[i]);
    Serial.printf("Bouteille %d : %.3f L, %.2f L/m2, rendement %.1f %%, %.2f kWh de soleil par litre\n", i + 1, r.litres,
                  r.litresParM2, r.rendementPct, r.kwhSolaireParL);
  }
  Serial.printf("Soleil %.2f kWh/m2 | électricité %.1f Wh, %.4f kWh/L | TDS %.0f mg/L | absorbeur max %.1f °C\n",
                b.soleilWh / 1000, b.electriciteWh, kwhElectriqueParL(b), valeur(b.tds), b.absorbeurMax);
  Serial.printf("Nuit : %.1f °C, %.0f %% HR, %.1f g d'eau par m3 | ventilateur %.1f h\n", valeur(b.tNuit), valeur(b.hrNuit),
                valeur(b.eauAirNuit), b.minutesVentilateur / 60);
}

void chaqueMinute() {
  const long long t = maintenant();
  float minutes = MODE_SIMULATION ? 1 : (millis() - derniereMesureMs) / 60000.0f;
  if (!MODE_SIMULATION && derniereMesureMs == 0) {
    // Première mesure depuis l'allumage : la coupure a duré ce que dit l'horloge.
    minutes = t && derniereMesureS && t > derniereMesureS ? (t - derniereMesureS) / 60.0f : 1;
  }
  derniereMesureMs = millis();

  mesures = MODE_SIMULATION ? avancerSimulation(simu, t % 86400 / 60, ventilateur) : lireCapteurs();
  const int heure = t ? (int)(t % 86400 / 3600) : -1;
  const bool nuit = faitNuit(heure, mesures.eclairement);
  ventilateur = ventilateurVoulu(ventilateur, reglages.ventilateur, nuit, mesures.batterie, t);
  digitalWrite(BROCHE_VENTILATEUR, ventilateur && !MODE_SIMULATION);

  // Nouvelle journée : le bilan de la veille est écrit (même après une coupure à 6 h).
  if (t && bilan.jour != numeroJour(t)) {
    if (bilan.jour >= 0) {
      afficherBilan(bilan);
      if (!MODE_SIMULATION) ajouterLigne("/bilans.csv", ENTETE_BILANS, ligneBilan(bilan, reglages.essai).texte);
    }
    bilan = Bilan{};
    bilan.jour = numeroJour(t);
  }
  if (t) {
    ajouterMesure(bilan, pesees, mesures, minutes, nuit, ventilateur);
    derniereMesureS = t;
  }

  const uint16_t avant = alarmes;
  alarmes = chercherAlarmes(mesures, capteursVus, BOUTEILLE_PLEINE_G) | (t ? 0 : HEURE_INCONNUE) | (avant & CARTE_SD);
  const Ligne l = ligneMesures(t, mesures, ventilateur, alarmes);
  if (!MODE_SIMULATION) {
    char chemin[40] = "/sans_date.csv";
    if (t) {
      char date[11];
      dateDuJour(bilan.jour, date);
      snprintf(chemin, sizeof(chemin), "/%s_%s.csv", date, reglages.essai);
    }
    alarmes &= ~CARTE_SD;
    if (!ajouterLigne(chemin, ENTETE_MESURES, l.texte)) alarmes |= CARTE_SD;
  }
  for (int i = 0; i < NB_ALARMES; i++) {
    if ((alarmes & ~avant) >> i & 1) Serial.printf("!!! ALARME : %s\n", NOM_ALARME[i]);
  }
  if (!MODE_SIMULATION || t % 3600 < 60) Serial.println(l.texte);   // en simulation : une ligne par heure simulée

  static int depuisSauvegarde = 0;
  if (++depuisSauvegarde >= 10) {
    depuisSauvegarde = 0;
    garderJournee();
  }
}

// ================== COMMANDES ==================
void aide() {
  Serial.println(
    "i                    dernières mesures\n"
    "b                    bilan de la journée en cours\n"
    "h 2026-12-25 14:30   régler l'horloge (heure de Djibouti)\n"
    "n A4                 nom de l'essai (lettres et chiffres), utilisé dans le nom du fichier\n"
    "t 1                  tare de la balance 1 (bouteille vide posée)\n"
    "c 1 500              étalonner la balance 1 avec 500 g posés, après la tare\n"
    "e 950                étalonner le soleil : il y a 950 W/m2 en ce moment\n"
    "s 320                étalonner le TDS : la sonde trempe dans une eau à 320 mg/L\n"
    "l                    liste des sondes DS18B20\n"
    "p 3 6                la sonde n° 3 de la liste est à la position 6\n"
    "v 0 | v 1 | v 2      ventilateur : arrêt | toutes les nuits | une nuit sur deux (essai B3)");
  if (MODE_SIMULATION) Serial.println("z 1 | z 2 | z 3      simuler : mèches sèches | fuite d'eau de mer | sonde débranchée");
}

void listerSondes() {
  const int nb = bus18b20.getDeviceCount();
  Serial.printf("%d sonde(s) sur le fil. Chauffe-en une avec la main pour la reconnaître.\n", nb);
  for (int i = 0; i < nb; i++) {
    DeviceAddress a;
    if (!bus18b20.getAddress(a, i)) continue;
    Serial.printf("  n° %d  ", i + 1);
    for (uint8_t o : a) Serial.printf("%02X", o);
    Serial.printf("  %.1f °C", bus18b20.getTempC(a));
    for (int k = 0; k < NB_SONDES; k++) {
      if (memcmp(a, reglages.sondes[k], 8) == 0) Serial.printf("  position %d (%s)", k + 1, NOM_SONDE[k]);
    }
    Serial.println();
  }
  Serial.print("Positions :");
  for (int k = 0; k < NB_SONDES; k++) Serial.printf(" %d=%s", k + 1, NOM_SONDE[k]);
  Serial.println();
}

/** Les commandes qui touchent aux capteurs ou aux étalonnages. Renvoie faux si la commande est mal écrite. */
bool commandeCapteurs(char c, const char* reste) {
  int n = 0, p = 0;
  float x = 0;
  int32_t brut;
  switch (c) {
    case 'h': {
      int a, mo, j, h, mi;
      if (sscanf(reste, "%d-%d-%d %d:%d", &a, &mo, &j, &h, &mi) != 5) return false;
      if (a < 2026 || a > 2099 || mo < 1 || mo > 12 || j < 1 || j > 31 || h < 0 || h > 23 || mi < 0 || mi > 59) return false;
      reglerHorloge(a, mo, j, h, mi);
      Serial.println(lireHorloge() ? "Horloge réglée." : "L'horloge DS3231 ne répond pas.");
      return true;
    }
    case 't':
    case 'c':
      if (sscanf(reste, "%d %f", &n, &x) < (c == 't' ? 1 : 2) || n < 1 || n > 2 || (c == 'c' && x < 50)) return false;
      if (!lireBalance(n - 1, brut)) {
        Serial.println("Cette balance ne répond pas.");
        return true;
      }
      if (c == 't') {
        reglages.zero[n - 1] = brut;
      } else {
        const int32_t ecart = brut - reglages.zero[n - 1];
        if (abs(ecart) < 1000) {
          Serial.println("La masse posée ne change presque rien : tare faite ? masse bien posée ?");
          return true;
        }
        reglages.grammesParPoint[n - 1] = x / ecart;
      }
      pesees[n - 1] = Pesee{};            // ce changement n'est pas de l'eau produite
      Serial.println("Enregistré.");
      break;
    case 'e':
      if (sscanf(reste, "%f", &x) != 1 || x < 100 || x > 1300) return false;
      if (!(mesures.eclairement > 20)) {
        Serial.println("La cellule ne voit pas assez de soleil (attends aussi une mesure complète).");
        return true;
      }
      reglages.wattsParAmpere *= x / mesures.eclairement;
      mesures.eclairement = x;
      Serial.printf("Enregistré : %.0f W/m2 par ampère.\n", reglages.wattsParAmpere);
      break;
    case 's':
      if (sscanf(reste, "%f", &x) != 1 || x < 20 || x > 1000) return false;
      if (!(mesures.tds > 5)) {
        Serial.println("La sonde TDS ne mesure rien (trempe-t-elle ? attends une mesure complète).");
        return true;
      }
      reglages.facteurTds *= x / mesures.tds;
      mesures.tds = x;
      Serial.printf("Enregistré : facteur %.3f.\n", reglages.facteurTds);
      break;
    case 'l':
      listerSondes();
      return true;
    case 'p': {
      DeviceAddress a;
      if (sscanf(reste, "%d %d", &n, &p) != 2 || p < 1 || p > NB_SONDES) return false;
      if (n < 1 || !bus18b20.getAddress(a, n - 1)) {
        Serial.println("Pas de sonde avec ce numéro (commande l).");
        return true;
      }
      for (auto& s : reglages.sondes) if (memcmp(s, a, 8) == 0) memset(s, 0, 8);   // une sonde = une seule position
      memcpy(reglages.sondes[p - 1], a, 8);
      Serial.printf("Sonde %d : %s.\n", n, NOM_SONDE[p - 1]);
      break;
    }
    default:
      return false;
  }
  garderReglages();
  return true;
}

void executer(const char* ligne) {
  const char c = ligne[0];
  const char* reste = ligne + 1;
  int n = 0;
  bool ok = true;
  if (c == 'i') {
    Serial.println(ENTETE_MESURES);
    Serial.println(ligneMesures(maintenant(), mesures, ventilateur, alarmes).texte);
    for (int i = 0; i < NB_ALARMES; i++) if (alarmes >> i & 1) Serial.printf("ALARME : %s\n", NOM_ALARME[i]);
  } else if (c == 'b') {
    afficherBilan(bilan);
  } else if (c == 'n') {
    char nom[9] = "";
    ok = sscanf(reste, " %8[A-Za-z0-9]", nom) == 1;
    if (ok) {
      strcpy(reglages.essai, nom);
      garderReglages();
      Serial.printf("Essai : %s\n", nom);
    }
  } else if (c == 'v') {
    ok = sscanf(reste, "%d", &n) == 1 && n >= 0 && n <= 2;
    if (ok) {
      reglages.ventilateur = (ModeVentilateur)n;
      garderReglages();
      Serial.println("Enregistré, pris en compte à la prochaine mesure.");
    }
  } else if (c == 'z' && MODE_SIMULATION) {
    ok = sscanf(reste, "%d", &n) == 1 && n >= 1 && n <= 3;
    bool* panne[] = {&simu.mechesSeches, &simu.fuiteSel, &simu.sondePerdue};
    if (ok) {
      *panne[n - 1] = !*panne[n - 1];
      Serial.println(*panne[n - 1] ? "Panne simulée." : "Panne terminée.");
    }
  } else if (c == '?') {
    aide();
  } else if (MODE_SIMULATION) {
    Serial.println("Commande inconnue, ou sans effet en simulation. Taper ?");
  } else {
    ok = commandeCapteurs(c, reste);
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
  pinMode(BROCHE_VENTILATEUR, OUTPUT);
  digitalWrite(BROCHE_VENTILATEUR, LOW);
  pinMode(BROCHE_LED, OUTPUT);
  setCpuFrequencyMhz(80);                 // bien assez rapide, et moins de consommation
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Station eau solaire (SIMULATION : valeurs inventées)" : "Station eau solaire");
  Serial.println("Taper ? pour la liste des commandes.");
  if (!MODE_SIMULATION) {
    memoire.begin("station");
    charger("reglages", reglages);
    preparerMateriel();
    Sauvegarde s;
    if (charger("journee", s)) {
      bilan = s.bilan;
      pesees[0] = s.pesees[0];
      pesees[1] = s.pesees[1];
      derniereMesureS = s.quandS;
    }
    Serial.printf("%d sonde(s) DS18B20 | horloge %s\n", bus18b20.getDeviceCount(), lireHorloge() ? "ok" : "À RÉGLER (commande h)");
  }
  // Chien de garde : bloqué 30 s (une carte SD peut être lente), l'ESP32 redémarre et reprend la journée.
  const esp_task_wdt_config_t garde = {.timeout_ms = 30000, .idle_core_mask = 0, .trigger_panic = true};
  esp_task_wdt_reconfigure(&garde);
  enableLoopWDT();
}

void loop() {
  static unsigned long derniereSeconde = 0;
  static int seconde = 0;
  if (!MODE_SIMULATION) {
    suivreBalance(0);
    suivreBalance(1);
  }
  if (millis() - derniereSeconde >= 1000) {
    derniereSeconde += 1000;
    if (MODE_SIMULATION) {
      simuS += 60;                        // une minute simulée par seconde
      chaqueMinute();
    } else {
      mesureRapide();
      if (seconde == 57) bus18b20.requestTemperatures();   // prêtes 0,75 s plus tard
      if (++seconde >= 60) {
        seconde = 0;
        chaqueMinute();
      }
    }
  }
  digitalWrite(BROCHE_LED, alarmes && millis() % 1000 < 100);
  lireClavier();
  delay(1);
}
