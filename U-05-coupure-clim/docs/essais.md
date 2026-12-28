# Fiches d'essais

Une fiche par essai : date, montage, mesures, ce qui a marché, ce qui n'a pas marché, conclusion.
Ajouter une photo ou une vidéo dans `docs/photos/` (sans aucun étudiant visible).
Un essai n'est **réussi** que si son **critère de réussite** est atteint ; sinon, noter pourquoi et
ce qu'on change.

Récapitulatif :

| N° | Essai | Critère de réussite | Statut |
|---|---|---|---|
| T0 | Tests des règles et de la sécurité sur ordinateur | « Tous les tests passent. » pour les 2 tests | **Réussi le 19/12/2026** (voir fiche) |
| T1 | Compilation pour ESP32 | Compilation sans erreur | **Réussi** le 26/12/2026 |
| T2 | Simulation sur l'ESP32 seul | Scénario complet visible en 3 min sur le téléphone | À faire |
| T3 | Protocole IR de la clim de l'université | Nom de protocole reconnu (pas `UNKNOWN`) | À faire |
| T4 | Portée de l'émetteur IR | Clim allumée et éteinte 10 fois sur 10 depuis l'emplacement prévu | À faire |
| T5 | Radar : personne immobile | Présence détectée 10 min sans interruption, personne assise immobile au point le plus loin | À faire |
| T6 | Radar : fausses présences | Salle vide, clim et ventilateurs en marche : « personne » dans les 2 min, et pendant 30 min | À faire |
| T7 | DHT22 contre thermomètre | Écart ≤ 1 °C | À faire |
| T8 | Scénario complet au labo | Les 4 règles observées, journal correct | À faire |
| T9 | Consommation du boîtier | ≤ 1,5 W à la prise | À faire |
| T10 | Puissance réelle de la clim d'essai | Valeur mesurée et reportée dans `PUISSANCE_CLIM_W` | À faire |
| T11 | Semaine de référence (observation) | 5 jours de cours enregistrés, kWh mesurés | À faire (autorisation) |
| T12 | Mois en mode actif | Aucune extinction devant des étudiants ; kWh et FDJ économisés calculés | À faire (autorisation) |
| T13 | Sécurité du tableau de bord | Sans mot de passe : refus ; commande depuis un autre site : refus (403) | À faire |
| T14 | Arrêt programmé, préavis et « prolonger » | Préavis entendu 10 min avant ; « prolonger » repousse de 30 min | À faire |

---

## T0 : tests sur ordinateur (règles et sécurité)

- **But :** vérifier les règles de décision (`regles.h`) et les vérifications de mots de passe
  (`securite.h`) sans matériel.
- **Commandes** (depuis `U-05-coupure-clim/`, avec un compilateur C++ de l'ordinateur) :
  ```bash
  g++ -std=c++17 -o test_regles tests/test_regles.cpp && ./test_regles
  g++ -std=c++17 -o test_securite tests/test_securite.cpp && ./test_securite
  ```
- **Critère de réussite :** chaque programme affiche « Tous les tests passent. »
- **Résultat (19/12/2026, g++ 13.3.0, Ubuntu, `-std=c++17 -Wall`) : réussi.**
  - `test_regles` : compilation sans avertissement ; 16 vérifications `assert` (règles : rien à faire,
    clim éteinte, délai 14/15 min, nuit, plage sans minuit, mode éco, priorité de l'extinction,
    surchauffe) ; affiche « Tous les tests passent. » (code de sortie 0).
  - `test_securite` : 4 `static_assert` (vérifiés à la compilation) ; affiche « Tous les tests
    passent. » (code de sortie 0).
  - Un essai complémentaire (hors dépôt) confirme le piège connu : avec `NUIT_DEBUT_H = NUIT_FIN_H = 0`,
    `estLaNuit()` renvoie « vrai » pour **1440 minutes sur 1440** : la clim ne s'éteindrait jamais.
    **Corrigé le 28/12/2026 :** début = fin veut dire « aucune plage protégée » (vérifié par `test_salle.cpp`).
  - Limite : ces tests ne couvrent ni le `.ino`, ni la page web, ni l'infrarouge.
- **Un 2e résultat de 11/12/2026** (vérification de syntaxe avec le compilateur xtensa) est mentionné dans
  les notes du dossier ; il n'a pas été refait ici.
- **Statut :** réussi (critère atteint).

## T1 : compilation pour ESP32

- **Commande :** copier `config.exemple.h` en `config.h`, changer les deux mots de passe, puis
  ```bash
  arduino-cli compile --fqbn esp32:esp32:esp32 firmware/coupure-clim
  ```
- **Environnement :** carte esp32:esp32 **4.0.0**, IRremoteESP8266 **2.9.0**, DHT sensor library
  **1.4.7**, Adafruit Unified Sensor **1.1.15**.
- **Critère de réussite :** compilation sans erreur.
- **Résultat (26/12/2026) :** au premier essai, une erreur empêchait le programme de compiler (appel `collectHeaders`) : corrigée.
  Ensuite, compilation réussie : vrais capteurs (`MODE_SIMULATION false`) 1 230 079 octets (93 %) ;
  simulation 1 044 091 octets (79 %) ; mémoire vive 16 %. Mots de passe d'exemple refusés, comme prévu.
- **À surveiller :** à 93 %, il reste ≈ 80 ko pour les fonctions à ajouter.
- **Statut :** réussi. Pas encore téléversé sur une carte.
- **Remarque :** avec les mots de passe de l'exemple, la compilation **doit échouer** (c'est voulu :
  `securite.h` l'interdit).

## T2 : simulation sur l'ESP32 seul

- **Montage :** ESP32 seul en USB, `MODE_SIMULATION true`.
- **Méthode :** téléverser, ouvrir le moniteur série (115200 bauds), ouvrir l'adresse affichée sur le
  téléphone, entrer l'identifiant et le mot de passe choisis. Observer 3 minutes.
- **Attendu :** mode éco (18 → 24 °C), départ de la personne simulée, compte à rebours, extinction
  15 « minutes » (secondes) plus tard, rallumage, compteur « clim évitée ».
- **Observations :** ___
- **Conclusion :**

## T3 : protocole infrarouge de la clim de l'université

- **Montage :** récepteur IR seul, `MODE_SIMULATION false`.
- **Méthode :** pointer la télécommande de la salle d'essai vers le récepteur, appuyer sur
  marche/arrêt puis sur « température + ». Lire le moniteur série.
- **Mesures :** marque et modèle de la clim : ___ ; protocole affiché : ___ ; état décodé correct (oui/non) : ___
- **Critère :** protocole reconnu par IRremoteESP8266. Si `UNKNOWN` : se rapprocher ; sinon noter la
  marque et chercher une autre méthode (enregistrement brut du signal).
- **Conclusion :**

## T4 : portée de l'émetteur IR

- **Méthode :** boîtier à l'emplacement prévu ; 10 fois « Allumer » puis « Éteindre » depuis le tableau
  de bord ; noter chaque bip de la clim. Recommencer à 4 m, 6 m, 8 m.
- **Mesures :** distance : ___ m ; réussites : ___ / 10 ; R = ___ Ω
- **Critère :** 10/10 depuis l'emplacement définitif. Sinon : R = 47 Ω (voir `calculs.md` §4) ou
  rapprocher le boîtier.
- **Conclusion :**

## T5 : radar, personne immobile

- **Méthode :** une personne assise, immobile (lecture), au point de la salle **le plus loin** du radar ;
  relever l'état « Quelqu'un est là » toutes les minutes pendant 10 min. Recommencer à 3 positions.
- **Mesures :** position / distance / nombre de minutes détectées sur 10 : ___
- **Critère :** 10/10 aux 3 positions. Sinon : régler les sensibilités (HLKRadarTool) ou ajouter un
  2e radar.
- **Conclusion :**

## T6 : radar, fausses présences

- **Méthode :** salle **vide**, clim et ventilateurs en marche, rideaux dans le souffle ; noter combien
  de temps le radar met à passer à « personne », puis s'il repasse à « présence » pendant 30 min.
- **Mesures :** délai de passage à « personne » : ___ s ; fausses présences en 30 min : ___
- **Critère :** « personne » en moins de 2 min, aucune fausse présence de plus de 1 min.
- **Conclusion :**

## T7 : DHT22 contre un thermomètre de référence

- **Méthode :** les deux côte à côte, 30 min de stabilisation, 3 relevés à 10 min d'écart.
- **Mesures :** DHT22 ___ / ___ / ___ °C ; référence ___ / ___ / ___ °C
- **Critère :** écart ≤ 1 °C (sinon : DHT22 trop près de l'ESP32 ? capteur défectueux ?).
- **Conclusion :**

## T8 : scénario complet au laboratoire

- **Méthode :** boîtier complet, vraie clim ; délai réglé à 5 min pour l'essai. Jouer : allumage à 20 °C
  (mode éco attendu), sortie de la salle (extinction après 5 min), retour et rallumage à la
  télécommande (le tableau de bord doit suivre), test de l'alerte (fenêtre ouverte).
- **Mesures :** heures notées dans le journal du boîtier vs heures réelles : ___
- **Critère :** les 4 règles s'appliquent comme prévu, journal juste à ± 1 min.
- **Conclusion :**

## T9 : consommation du boîtier

- **Méthode :** wattmètre USB (ou multimètre en série sur le 5 V) pendant 10 min.
- **Mesures :** courant moyen ___ mA sous ___ V ; à la prise : ___ W
- **Critère :** ≤ 1,5 W à la prise (estimation : ≈ 1,2 W).
- **Conclusion :**

## T10 : puissance réelle de la clim d'essai

- **Sécurité (secteur 220–230 V) :** ne jamais ouvrir un câble ni toucher un fil sous tension ; vérifier
  que le calibre du wattmètre est supérieur au courant de la clim ; voir README, rubrique 13.
- **Méthode :** wattmètre enfichable si la clim est sur prise ; sinon mesure par le **service
  technique** (pince ampèremétrique sur un seul conducteur, dans le tableau). Relever la puissance
  compresseur en marche et la consommation sur 1 h de cours.
- **Mesures :** puissance compresseur en marche : ___ W ; énergie sur 1 h : ___ kWh ; taux de charge : ___
- **Critère :** valeur reportée dans `PUISSANCE_CLIM_W`.
- **Conclusion :**

## T11 : semaine de référence (observation)

- **Préalable :** autorisation écrite de l'administration ; fonction « mode observation » écrite.
- **Méthode :** 5 jours de cours ; le boîtier note présence et état de la clim mais **n'éteint rien** ;
  relever la consommation chaque soir (compteur).
- **Mesures :** heures de clim allumée dans une salle vide : ___ h ; kWh consommés : ___
- **Conclusion :**

## T12 : mois en mode actif

- **Méthode :** même salle, mode actif ; relever les kWh chaque semaine ; noter toute plainte
  (« la clim s'est éteinte pendant le cours »).
- **Mesures :** heures évitées : ___ h ; kWh (référence − actif) : ___ ; FDJ économisés : ___ ;
  extinctions devant des étudiants : ___
- **Critère :** 0 extinction devant des étudiants ; économie mesurée et comparée à `calculs.md`.
- **Conclusion :**

## T13 : sécurité du tableau de bord

- **Méthode :** ouvrir la page sans mot de passe ; avec un mauvais mot de passe ; envoyer
  `POST /commande?action=eteindre` sans l'en-tête `X-Tableau` (par exemple avec `curl --digest`).
- **Attendu :** demande de mot de passe (401), puis refus 403 pour la commande sans en-tête.
- **Conclusion :**

## T14 : arrêt programmé, préavis et « prolonger » (étape 8)

- **Méthode :** heure d'arrêt réglée à « maintenant + 12 min » ; vérifier le buzzer et le message
  10 min avant ; appuyer sur « prolonger » ; vérifier le report de 30 min et l'arrêt final.
- **Critère :** préavis entendu, report effectif, arrêt à l'heure.
- **Conclusion :**
