/*
  L'ÉNERGIE À BORD DU ROBOT · ESP32 + 6 INA226 + vanne d'hydrogène + hacheur de freinage

  100 fois par seconde : tension du bus → hacheur ; arrêt d'urgence → vanne coupée aussitôt.
  Chaque seconde       : sécurité, hydrogène consommé (loi de Faraday), batterie, énergies.
  2 fois par seconde   : état envoyé au Raspberry Pi par USB.

  L'arrêt d'urgence coupe AUSSI la vanne par le câblage : ce programme n'est que la deuxième barrière.
  Bibliothèques : OneWire, DallasTemperature. Moniteur série à 115200 bauds, taper ? pour l'aide.
*/
#include <Preferences.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "bord.h"
#include "materiel.h"

Bord bord;
Tampon tampon;
Hacheur hacheur;
Preferences memoire;
MesureDC voies[NB_VOIES];
Mesures mesures;
double wh[NB_VOIES] = {0}, whFreinage = 0;                 // depuis l'allumage ; freinage : énergie rendue par les moteurs
bool urgenceVue = false, piPresent = false;
float litresGardes = 0;

// ================== SIMULATION ==================
struct {
  bool fuite = false, urgence = false, chaude = false, panneCapteur = false, sansGaz = false;
  float bus = 13.2f, pileC = 32;
} simu;

void simuler() {
  const float consommeW = 25;
  const bool gaz = vanneOuverte(bord) && !simu.sansGaz;
  MesureDC& p = voies[PILE];
  p.watts = relaisFerme(bord) ? 28 : 0;
  p.volts = !gaz ? 1 : relaisFerme(bord) ? NB_CELLULES * 0.65f : NB_CELLULES * 0.95f;
  p.amperes = p.watts / p.volts;
  voies[DCDC] = {13.4f, p.watts * 0.9f / 13.4f, p.watts * 0.9f};
  simu.bus = 12.4f + tampon.soc / 100;
  const float batterieW = voies[DCDC].watts - consommeW;
  voies[BATTERIE] = {simu.bus, batterieW / simu.bus, batterieW};
  voies[TRACTION] = {simu.bus, 6 / simu.bus, 6};
  voies[BRAS_G] = voies[BRAS_D] = {simu.bus, 2.5f / simu.bus, 2.5f};
  simu.pileC += ((relaisFerme(bord) ? 48 : 32) - simu.pileC) * 0.01f;
  mesures.arretUrgenceRelache = !simu.urgence;
  mesures.mq8 = simu.panneCapteur ? ABSENT : simu.fuite ? 2.0f : 0.6f;
  mesures.pression = vanneOuverte(bord) ? 0.4f : 0.1f;
  mesures.pileC = simu.chaude ? 80 : simu.pileC;
  mesures.cartoucheC = 30;
}

// ================== SORTIES ==================
/** La SEULE fonction qui commande l'hydrogène. En simulation, elle ne commande rien. */
void appliquer(bool toutCouper) {
  if (MODE_SIMULATION) return;
  const bool permis = HYDROGENE_AUTORISE && !toutCouper;
  digitalWrite(BROCHE_RELAIS, permis && relaisFerme(bord));
  digitalWrite(BROCHE_VANNE, permis && vanneOuverte(bord));
  digitalWrite(BROCHE_VENTILATEUR, ventiler(bord));
}

void lireTout() {
  if (MODE_SIMULATION) return simuler();
  for (int v = 0; v < NB_VOIES; v++) if (v != BATTERIE) voies[v] = lireIna226((Voie)v);
  mesures.mq8 = lireMq8();
  mesures.pression = lirePression();
  mesures.pileC = lireSonde(0);
  mesures.cartoucheC = lireSonde(1);
  bus18b20.requestTemperatures();                          // prête à la seconde suivante
}

// ================== CHAQUE SECONDE ==================
void seconde() {
  lireTout();
  if (!MODE_SIMULATION) mesures.arretUrgenceRelache = !urgenceVue && digitalRead(BROCHE_ARRET_URGENCE) == LOW;
  urgenceVue = false;
  mesures.pileV = voies[PILE].volts;
  mesures.pileA = voies[PILE].amperes;

  const Etat avant = bord.etat;
  etapeBord(bord, mesures, HYDROGENE_AUTORISE || MODE_SIMULATION, NB_CELLULES);
  appliquer(false);
  if (bord.etat != avant && !piPresent) Serial.printf("Pile : %s%s%s\n", nomEtat(bord.etat), bord.cause == Cause::Aucune ? "" : " : ", bord.cause == Cause::Aucune ? "" : nomCause(bord.cause));

  tampon.etape(voies[BATTERIE].volts, voies[BATTERIE].amperes, CAPACITE_AH);
  for (int v = 0; v < NB_VOIES; v++) {
    if (!present(voies[v].watts)) continue;
    wh[v] += voies[v].watts / 3600;
    if (v == TRACTION && voies[v].watts < 0) whFreinage -= voies[v].watts / 3600;
  }
  // Gardé en mémoire permanente tous les 0,5 NL : une coupure de courant ne fait pas oublier le niveau.
  if (!MODE_SIMULATION && fabsf(bord.litres - litresGardes) >= 0.5f) {
    litresGardes = bord.litres;
    memoire.putFloat("litres", litresGardes);
  }
}

/** $E,état,cause,refus,armé,litres,soc,sûr,Wh restants,bus V,batterie A,pile W,traction W,bras G W,bras D W,pile °C*HH */
void envoyerEtat() {
  char t[160];
  snprintf(t, sizeof(t), "E,%d,%d,%d,%d,%.2f,%.1f,%d,%.1f,%.2f,%.2f,%.1f,%.1f,%.1f,%.1f,%.1f", (int)bord.etat, (int)bord.cause, (int)bord.refus, bord.arme, bord.litres,
           tampon.soc, tampon.sur, energieRestante(bord.litres, tampon.soc, CAPACITE_AH), voies[BATTERIE].volts, voies[BATTERIE].amperes, voies[PILE].watts,
           voies[TRACTION].watts, voies[BRAS_G].watts, voies[BRAS_D].watts, mesures.pileC);
  Serial.printf("$%s*%02X\n", t, sommeTrame(t));
}

// ================== COMMANDES ==================
void afficher() {
  Serial.printf("Pile : %s%s%s | %s | hydrogène %.1f NL | batterie %.0f %%%s | reste %.0f Wh\n", nomEtat(bord.etat), bord.cause == Cause::Aucune ? "" : " : ",
                bord.cause == Cause::Aucune ? "" : nomCause(bord.cause), bord.arme ? "armée" : "pas armée", bord.litres, tampon.soc, tampon.sur ? "" : " (estimation)",
                energieRestante(bord.litres, tampon.soc, CAPACITE_AH));
  if (bord.refus != Refus::Aucun) Serial.printf("Dernier refus : %s\n", nomRefus(bord.refus));
  for (int v = 0; v < NB_VOIES; v++) Serial.printf("  %-12s %6.2f V %7.2f A %7.1f W %8.2f Wh\n", NOMS[v], voies[v].volts, voies[v].amperes, voies[v].watts, wh[v]);
  Serial.printf("  freinage récupéré %.3f Wh | pile %.0f °C, cartouches %.0f °C, pression %.2f bar, MQ-8 %.2f V | « nan » = capteur absent\n", whFreinage, mesures.pileC,
                mesures.cartoucheC, mesures.pression, mesures.mq8);
}
void executer(const char* l) {
  float x;
  int n;
  if (l[0] == '$') {                                       // Raspberry Pi : $P,1 ou $P,0 (pile), $C,litres (cartouches changées)
    if (!trameJuste(l)) return;
    if (sscanf(l, "$P,%d*", &n) == 1) { piPresent = true; demanderPi(bord, n == 1); }
    else if (sscanf(l, "$C,%f*", &x) == 1) { piPresent = true; Serial.println(nouveauxLitres(bord, x) ? "$c,1*7E" : "$c,0*7F"); }
    return;
  }
  if (sscanf(l, "n %f", &x) == 1) Serial.println(nouveauxLitres(bord, x) ? "Niveau d'hydrogène noté." : "Refusé : pile à l'arrêt, et entre 0 et 80 NL.");
  else if (l[0] == 'i') afficher();
  else if (MODE_SIMULATION && l[0] == 'b') bouton(bord, mesures);
  else if (MODE_SIMULATION && sscanf(l, "z %d", &n) == 1 && n >= 1 && n <= 5) {
    bool* const pannes[] = {&simu.fuite, &simu.urgence, &simu.chaude, &simu.panneCapteur, &simu.sansGaz};
    *pannes[n - 1] = !*pannes[n - 1];
    Serial.println(*pannes[n - 1] ? "Panne simulée." : "Panne terminée.");
  } else {
    Serial.println("i état | n 80 noter 80 NL dans les cartouches (pile à l'arrêt)");
    if (MODE_SIMULATION) Serial.println("b bouton tenu 3 s | z 1 fuite | z 2 arrêt d'urgence | z 3 pile chaude | z 4 MQ-8 débranché | z 5 plus de gaz (z encore : fin)");
  }
}
void lireSerie() {
  static char ligne[48];
  static size_t n = 0;
  static bool tropLongue = false;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      ligne[n] = '\0';
      if (n && !tropLongue) executer(ligne);
      n = 0;
      tropLongue = false;
    } else if (n < sizeof(ligne) - 1) ligne[n++] = c;
    else tropLongue = true;
  }
}
void lireBouton() {
  static uint32_t depuis = 0;
  static bool fait = false;
  if (digitalRead(BROCHE_BOUTON) == HIGH) { depuis = millis(); fait = false; }
  else if (!fait && millis() - depuis >= 3000) { fait = true; bouton(bord, mesures); }
}

// ================== DÉMARRAGE ET BOUCLE ==================
void setup() {
  for (int b : {BROCHE_VANNE, BROCHE_RELAIS, BROCHE_HACHEUR, BROCHE_VENTILATEUR, BROCHE_BUZZER, BROCHE_LED}) {   // d'abord : tout coupé
    pinMode(b, OUTPUT);
    digitalWrite(b, LOW);
  }
  pinMode(BROCHE_ARRET_URGENCE, INPUT_PULLUP);
  pinMode(BROCHE_BOUTON, INPUT_PULLUP);
  Serial.setTxBufferSize(1024);
  Serial.begin(115200);
  delay(300);
  Serial.println(MODE_SIMULATION ? "Énergie P-00 : SIMULATION, rien n'est commandé." : HYDROGENE_AUTORISE ? "Énergie P-00 : HYDROGÈNE AUTORISÉ, encadrant présent." : "Énergie P-00 : hydrogène interdit, mesures seulement.");
  if (MODE_SIMULATION) {
    bord.litres = 80;
    bord.allumageS = CHAUFFE_MQ8_S - 10;                   // chauffe écourtée : 10 s au lieu de 5 min
  } else {
    Wire.begin(21, 22, 400000);
    Wire.setTimeOut(10);
    memoire.begin("energie", false);
    bord.litres = litresGardes = memoire.getFloat("litres", 0);
    if (!(bord.litres >= 0 && bord.litres <= 80)) bord.litres = 0;
    bus18b20.begin();
    bus18b20.setWaitForConversion(false);
    Serial.println("Sondes trouvées (à recopier dans config.h, dans l'ordre pile, cartouches) :");
    DeviceAddress a;
    for (int i = 0; bus18b20.getAddress(a, i); i++) {
      for (int k = 0; k < 8; k++) Serial.printf("%s0x%02X", k ? ", " : "  {", a[k]);
      Serial.println("}");
    }
    bus18b20.requestTemperatures();
  }
  const esp_task_wdt_config_t garde = {.timeout_ms = 3000, .idle_core_mask = 0, .trigger_panic = true};
  if (esp_task_wdt_reconfigure(&garde) != ESP_OK) esp_task_wdt_init(&garde);
  esp_task_wdt_add(nullptr);
  Serial.println("Taper ? pour les commandes.");
}

void loop() {
  esp_task_wdt_reset();
  lireSerie();
  if (!MODE_SIMULATION) lireBouton();
  const uint32_t ms = millis();
  static uint32_t pas = 0, uneSeconde = 0, etat = 0;

  if (ms - pas >= 10) {
    const uint32_t dt = ms - pas;
    pas = ms;
    if (!MODE_SIMULATION) {
      // L'arrêt d'urgence n'attend pas la seconde suivante ; il est retenu jusqu'à elle, même s'il n'a duré qu'un instant.
      if (digitalRead(BROCHE_ARRET_URGENCE) == HIGH) { urgenceVue = true; appliquer(true); }
      voies[BATTERIE] = lireIna226(BATTERIE);
      digitalWrite(BROCHE_HACHEUR, hacheur.etape(voies[BATTERIE].volts, dt));
    }
  }
  if (ms - uneSeconde >= 1000) { uneSeconde += 1000; seconde(); }
  if (piPresent && ms - etat >= 500) { etat = ms; envoyerEtat(); }

  const bool alarme = bord.etat == Etat::Alarme;
  digitalWrite(BROCHE_LED, alarme ? ms / 200 % 2 : vanneOuverte(bord));
  if (!MODE_SIMULATION) digitalWrite(BROCHE_BUZZER, alarme && ms / 500 % 2);
}
