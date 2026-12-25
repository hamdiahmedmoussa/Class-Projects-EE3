/*
  LA PASSERELLE : reçoit les alertes et envoie un SMS par le module 4G (commandes AT standard).
  L'accusé final ne repart vers le véhicule que lorsque le réseau a ACCEPTÉ le SMS.
  ⚠️ Pendant tout le projet : uniquement des téléphones de test, jamais les vrais secours.
*/
#pragma once
#include <Preferences.h>
#include <time.h>
#include "radio.h"

const int BROCHE_MARCHE_MODEM = 15, BROCHE_LED = 2, BROCHE_BUZZER = 25;
const char* const TELEPHONES[] = DESTINATAIRES;
const int NB_TELEPHONES = sizeof(TELEPHONES) / sizeof(TELEPHONES[0]);

Preferences memoire;
Dossiers dossiers;

void accuser(const Message& m) {
  Message a = m;
  a.type = ACCUSE;
  emettre(relais, a, millis());
}

String texteSms(const Message& m) {
  char t[200], position[80] = "position inconnue", heure[24] = "heure inconnue";
  if (m.drapeaux & POSITION_VALIDE) {
    const double la = m.latitude / 1e7, lo = m.longitude / 1e7;
    snprintf(position, sizeof(position), "%.5f,%.5f https://maps.google.com/?q=%.5f,%.5f", la, lo, la, lo);
  }
  if (m.heure) {
    const time_t h = m.heure;
    tm d;
    gmtime_r(&h, &d);
    strftime(heure, sizeof(heure), "%d/%m %H:%M:%S UTC", &d);
  }
  if (m.type == ANNULATION) {
    snprintf(t, sizeof(t), "%sALERTE ANNULEE par l'occupant - boitier %04lu", MENTION_ESSAI, (unsigned long)m.source);
  } else {
    snprintf(t, sizeof(t), "%s%s - boitier %04lu - %s - choc %.1f m/s%s - %s", MENTION_ESSAI, m.drapeaux & SOS_MANUEL ? "SOS MANUEL" : "ACCIDENT probable",
             (unsigned long)m.source, position, m.deltaV / 10.0, m.drapeaux & RETOURNE ? " RETOURNE" : "", heure);
  }
  return t;                                // 160 caractères sans accents au plus par SMS : le réseau coupe au-delà
}

// ================== MODEM 4G ==================
struct Sms {
  Message m;
  bool actif = false;
};
Sms fileSms[6];
enum class EtapeModem : uint8_t { Repos, Texte, Invite, Accepte, Reseau };
EtapeModem etape = EtapeModem::Repos;
int smsEnCours = -1, telephone = 0, acceptes = 0;
unsigned long etapeMs = 0, reseauOkMs = 0, dernierControle = 0;
String reponse;
bool reseauOk = false;

void envoyerAT(const String& commande, EtapeModem suivante) {
  reponse = "";
  Serial2.print(commande);
  etape = suivante;
  etapeMs = millis();
}

void finirSms() {
  const Message m = fileSms[smsEnCours].m;
  fileSms[smsEnCours].actif = false;
  smsEnCours = -1;
  etape = EtapeModem::Repos;
  const bool ok = acceptes > 0;
  smsFini(dossiers, m, ok);
  Serial.printf("%lu ms : SMS %s (%d sur %d)\n", millis(), ok ? "ACCEPTÉ par le réseau" : "ÉCHOUÉ, on attend la répétition du véhicule", acceptes, NB_TELEPHONES);
  if (!ok) return;
  memoire.putBytes("dossiers", &dossiers, sizeof(dossiers));   // après un redémarrage, pas de deuxième SMS
  accuser(m);
}
void telephoneSuivant(bool ok) {
  if (ok) acceptes++;
  if (++telephone >= NB_TELEPHONES) finirSms();
  else envoyerAT("AT+CMGF=1\r", EtapeModem::Texte);
}

void suivreModem() {
  while (Serial2.available() && reponse.length() < 300) reponse += (char)Serial2.read();
  const unsigned long duree = millis() - etapeMs;
  const bool erreur = reponse.indexOf("ERROR") >= 0;
  switch (etape) {
    case EtapeModem::Repos:
      for (int i = 0; i < 6 && smsEnCours < 0; i++) if (fileSms[i].actif) smsEnCours = i;
      if (smsEnCours >= 0) {
        telephone = acceptes = 0;
        Serial.printf("%lu ms : %s\n", millis(), texteSms(fileSms[smsEnCours].m).c_str());
        if (!SMS_REELS) {
          Serial.println("(SMS_REELS false : rien n'est envoyé)");
          acceptes = NB_TELEPHONES;
          finirSms();
        } else {
          envoyerAT("AT+CMGF=1\r", EtapeModem::Texte);
        }
      } else if (SMS_REELS && millis() - dernierControle > 60000) {
        dernierControle = millis();
        envoyerAT("AT+CREG?;+CEREG?\r", EtapeModem::Reseau);
      }
      break;
    case EtapeModem::Texte:
      if (reponse.indexOf("OK") >= 0) envoyerAT(String("AT+CMGS=\"") + TELEPHONES[telephone] + "\"\r", EtapeModem::Invite);
      else if (erreur || duree > 5000) telephoneSuivant(false);
      break;
    case EtapeModem::Invite:
      if (reponse.indexOf('>') >= 0) envoyerAT(texteSms(fileSms[smsEnCours].m) + "\x1A", EtapeModem::Accepte);
      else if (erreur || duree > 10000) telephoneSuivant(false);
      break;
    case EtapeModem::Accepte:
      if (reponse.indexOf("+CMGS:") >= 0) telephoneSuivant(true);
      else if (erreur || duree > 60000) telephoneSuivant(false);
      break;
    case EtapeModem::Reseau:                // « ,1 » : réseau de l'abonnement ; « ,5 » : itinérance
      if (reponse.indexOf("OK") < 0 && !erreur && duree < 5000) break;
      reseauOk = reponse.indexOf(",1") >= 0 || reponse.indexOf(",5") >= 0;
      if (reseauOk) reseauOkMs = millis();
      etape = EtapeModem::Repos;
      break;
  }
}

void demarrerPasserelle() {
  pinMode(BROCHE_LED, OUTPUT);
  pinMode(BROCHE_BUZZER, OUTPUT);
  relais.rang = 0;
  memoire.begin("passerelle");
  if (memoire.getBytesLength("dossiers") == sizeof(dossiers)) memoire.getBytes("dossiers", &dossiers, sizeof(dossiers));
  for (Dossier& d : dossiers.d) d.enCours = false;
  if (SMS_REELS) {
    Serial2.begin(115200, SERIAL_8N1, 16, 17);
    pinMode(BROCHE_MARCHE_MODEM, OUTPUT);   // impulsion de mise en marche (durée : fiche du module)
    digitalWrite(BROCHE_MARCHE_MODEM, HIGH);
    delay(1000);
    digitalWrite(BROCHE_MARCHE_MODEM, LOW);
  }
  Serial.printf("Passerelle, %d destinataire(s), SMS %s\n", NB_TELEPHONES, SMS_REELS ? "RÉELS" : "simulés");
}

void bouclerPasserelle() {
  Message m;
  if (suivreRadio(m) && recevoir(relais, m, millis(), 0, false)) {
    Serial.printf("%lu ms : ", millis());   // pour mesurer les délais (essai T11)
    afficherMessage("reçu", m);
    if (m.type == ETAT) {
      Serial.printf("  borne %04lu : batterie %.2f V, %s, %lu messages relayés%s\n", (unsigned long)m.source, m.latitude / 1000.0,
                    m.longitude == 0x7FFFFFFF ? "température inconnue" : (String(m.longitude / 10.0, 1) + " °C").c_str(), (unsigned long)m.heure,
                    m.drapeaux ? ", charge coupée" : "");
    }
    const Action a = decider(dossiers, m);
    if (a == Action::Reaccuser) accuser(m);
    if (a == Action::SmsAlerte || a == Action::SmsAnnulation) {
      Sms* place = nullptr;
      for (Sms& s : fileSms) if (!s.actif) place = &s;
      if (place) *place = Sms{m, true};
      else smsFini(dossiers, m, false);     // file pleine : la répétition du véhicule reviendra
    }
  }
  suivreFile();
  suivreModem();
  // Réseau mobile perdu depuis plus de 5 min : alarme sur place.
  const bool panne = SMS_REELS && millis() > 300000 && millis() - reseauOkMs > 300000;
  digitalWrite(BROCHE_LED, panne ? millis() % 500 < 250 : radioOk);
  digitalWrite(BROCHE_BUZZER, panne && millis() % 60000 < 200);
}

void commandePasserelle(const char*) {
  Serial.printf("Radio %s | réseau mobile %s | messages refusés %lu\n", radioOk ? "ok" : "ABSENTE", !SMS_REELS ? "non utilisé" : reseauOk ? "ok" : "ABSENT",
                (unsigned long)refuses);
}
