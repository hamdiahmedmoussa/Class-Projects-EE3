# Historique des décisions

Résumé des séances de travail, pour qu'une nouvelle session (ou un nouveau membre) reprenne sans
tout redemander. Ajouter une entrée à chaque séance importante, la plus récente en haut.

## 28 décembre 2026 (suite) · Le robot P-00 vient quand on l'appelle

- Idée de Hamdi : avec un geste précis du gant, le robot localise la personne et la rejoint en évitant les obstacles. Placée sur P-00 plutôt que sur le drone, qui n'a ni
  capteurs de distance ni place pour l'ajouter.
- Choix : radio **UWB** (modules RYUW122), pas de GPS. « Viens » : pouce et auriculaire tendus 1 s. « Stop » : main grande ouverte.
- En simulation : 100 arrivées sur 100, à 1,07-1,35 m. Un défaut trouvé pendant les essais : le robot pouvait partir du mauvais côté ; il fait maintenant un tour complet
  d'abord, et recommence si la distance augmente.
- Option, hors budget : prix des modules à demander. Essais V1 à V4 ajoutés.

## 28 décembre 2026 (suite) · Documents pour tous les publics : U-05 sert de modèle

- Demande de Hamdi : des dossiers professionnels et détaillés, à transmettre à des étudiants comme à des professionnels.
- Trois documents de plus par projet : `docs/presentation.md` (en clair, 5 minutes), `docs/fonctionnement.md` (en détail), `docs/planning.md` (heures,
  calendrier, rôles, quoi montrer si le temps manque). Le README commence par « Par où commencer ? ». **Faits : les 21 projets** (28/12/2026).
- **Essai ROS 2 de P-00 (28/12/2026)** : il échouait parfois sur GitHub (« Liaison perdue avec les roues »). La cause était le banc d'essai, pas le robot : ses fausses
  cartes se taisaient plus d'une seconde. Elles tournent maintenant dans un processus à part : 12 passages réussis sur 12. **Ne pas allonger la limite d'une seconde** pour cacher un tel échec.
- Relecture de U-05 : passages dépassés corrigés, second transistor ajouté au matériel. Programme : fil du radar débranché = « quelqu'un ».
- U-03 : la limite d'une ouverture par minute vaut maintenant pour toute la ville (avant, par automate : un pirate pouvait ouvrir K1 et K5).
- P-00 : Hamdi garde la version complète (≈ 13 700 $).

## 28 décembre 2026 (suite) · Le robot complet (P-00) : tous les programmes sont écrits

- Énergie à bord (`firmware/robot_energie/`) : vrai robot 360 029 octets (27 %), simulation 339 301 octets (25 %). Bras (`firmware/robot_bras/`, repris de E-02) : vrai bras 319 993 octets (24 %), simulation 318 137 octets (24 %).
- Raspberry Pi (`logiciel/robot_ros2/`, ROS 2 Jazzy) : mission, décision de retour, accostage, échange de cartouche.
- En simulation : 100 accostages sur 100 à ± 2 cm, 3 cycles complets avec la réserve de 20 Wh respectée. Essais lancés par GitHub à chaque envoi.
- Décisions : une personne doit armer l'hydrogène sur place ; bouton sur GPIO 18 ; l'échange de cartouche est refusé tant que les positions du bras ne
  sont pas enregistrées ; après une urgence, seule une personne fait repartir le robot.
- **Plus aucun programme principal à écrire dans les 21 projets** (il reste des options, par exemple l'envoi de l'état de la station par Wi-Fi). Aucun n'a encore tourné sur une vraie carte. Suite : compléter les documents de chaque projet.

## 28 décembre 2026 (suite) · Liaison avec le drone (E-06)

- Écrit : `E-06-drone-doigts/logiciel/passerelle_tello/` (Python, aucune bibliothèque) et `src/drone/liaison.ts` dans l'application.
- 22 essais avec un faux drone et 19 tests de l'application réussis sur GitHub. Page fermée : arrêt après 0,27 s, atterrissage après 0,98 s.
- Décisions : vrai drone seulement avec `--voler` et la touche **A** avant chaque décollage ; vitesse 30 % ; Échap = atterrir, deux fois = moteurs coupés.
- Jamais essayé avec un vrai Tello, ni avec la caméra. Reste à écrire : P-00 (énergie à bord, bras, Raspberry Pi).

## 28 décembre 2026 (suite) · Programme du banc solaire complet (U-09)

- Écrit : `U-09-banc-pv/firmware/suivi-banc/` (4 panneaux, Isc, bilan du jour, brosse, carte SD, page). Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrai banc 1 142 778 octets (58 %), simulation 1 143 470 octets (58 %).
- Tests réussis, exécutés par GitHub : 90 jours simulés, perte due à la poussière retrouvée à 0,03 point près, 7 nettoyages. L'essai E1 est enfin complet.
- Décisions : fins de course **normalement fermés** ; la brosse ne bouge jamais seule au démarrage ; nettoyage automatique désactivé jusqu'aux essais E11 et E12.
- Jamais essayé sur une vraie carte. Restent à écrire : E-06 (liaison Tello), P-00 (énergie à bord, bras, Raspberry Pi).

## 28 décembre 2026 · Salle de classe (U-05) et ville qui se répare (U-03)

- U-05 : arrêt à heure fixe avec préavis, prolonger, mode observation, cumul par mois en FDJ, page de toutes les salles. Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrais capteurs 1 239 655 octets (63 %), simulation 1 054 435 octets (53 %).
  Découpage de mémoire « Minimal SPIFFS » obligatoire. Temps évité limité à 3 h par extinction.
- U-03 : auto-réparation complète en simulation (`logiciel/ville/`), 20 essais sur 20 en 1,4 s au plus ; 8 attaques bloquées sur 8. Programme des trois
  automates (`firmware/automate-poste/`). Compilation ESP32 (carte 4.0.0) réussie sur les serveurs de GitHub : vrai montage 997 121 octets (76 %), simulation 996 653 octets (76 %).
- **Compilation par GitHub** (idée de Hamdi) : `.github/workflows/compiler.yml` compile U-03 et U-05 et lance les essais Python à chaque envoi, en 3 minutes
  environ. Résultat dans l'onglet « Actions » du dépôt. Les autres programmes pourront y être ajoutés.
- Jamais essayés sur une vraie carte.

## 27 décembre 2026 · Programme complet du compteur (U-10) et planches de simulation

- U-10 : facture prévue, reconnaissance des appareils, puissance réelle, mémoire, horloge, alertes. Compilation ESP32 (carte 4.0.0) réussie : vraie mesure 1 181 415 octets (90 %), simulation 1 119 793 octets (85 %) ; tests des calculs réussis.
- 21 planches pour le jury (`docs/images/planche-simulation.png`), produites par `outils/planches/planche.py`. Les courbes viennent de la logique des
  programmes, ou des calculs du dossier quand le programme n'est pas écrit (U-03 en partie, U-09) ; c'est écrit au bas de chaque planche.
- La planche de U-10 a révélé un défaut (deux appareils qui changent ensemble) : corrigé.
- E-05 : la simulation confirme que la piste d'essai ne compense pas la consommation du véhicule.
- À demander : une facture EdD (tarif réel), nom et numéro de client cachés.
- Restent à écrire : U-05 (salle de classe), U-09 (banc complet), U-03 (rétablissement), E-06 (liaison Tello), P-00 (énergie à bord, Raspberry Pi).

## 27 décembre 2026 · Programme des roues du robot (P-00)

- Écrit : `P-00-robot-hydrogene/firmware/robot_traction/` et `tests/test_traction.cpp`. Compilation ESP32 (carte 4.0.0) réussie : vrai robot 364 143 octets (27 %), simulation 354 567 octets (27 %) ; tests de la logique réussis.
- Matériel retenu : 2 motoréducteurs 12 V à codeur, 2 BTS7960. Le modèle exact du moteur reste à choisir (réglages dans `config.h`).
- Câblage modifié : 10 kΩ vers la masse sur GPIO 32 et 33 ; pare-chocs NF en série ; BNO085 sur GPIO 13.
- Reste à écrire pour le robot : énergie à bord, bras, Raspberry Pi.
- Jamais essayé sur une vraie carte.

## 27 décembre 2026 · Capteur laser de l'énergie des vagues (E-09)

- Partie VL53L1X compilée le 27/12/2026 (bibliothèque Pololu 1.3.1) : vrai montage 427 853 octets (32 %), simulation 422 137 octets (32 %).
- Deux défauts corrigés : position périmée gardée si le laser se débranche ; démarrage figé si le laser est bloqué.
- Le dépôt garde `AVEC_VL53L1X false` et `MODE_SIMULATION true`.
- Jamais essayé avec le vrai capteur.

## 26 décembre 2026 · Compilation des programmes repris (U-03, U-05, U-10)

- Compilés pour ESP32 (carte 4.0.0) : U-03 973 556 octets (74 %) ; U-05 vrais capteurs 1 230 079 octets (93 %), simulation 1 044 091 octets (79 %) ; U-10 vraie mesure 1 060 793 octets (80 %), simulation 1 051 568 octets (80 %).
- U-05 : une erreur empêchait le programme de compiler (appel `collectHeaders`) : corrigée. U-03 : un appel obsolète remplacé.
- Les trois refusent de compiler avec les mots de passe d'exemple.
- U-05 : mémoire programme presque pleine avec les vrais capteurs, à prévoir avant d'ajouter des fonctions.
- Les tests des calculs n'ont pas été relancés ce jour-là (seulement leur syntaxe) ; dernier passage réussi le 19/12/2026.
- Jamais essayés sur une vraie carte.

## 25 décembre 2026 (suite) · Programme de la bobine Tesla musicale (E-04)

- Écrit : `E-04-bobine-tesla/firmware/interrupteur_musical/`, `logiciel/resonance.py` et `tests/`. Compilation ESP32-S3 (carte 4.0.0) réussie le 26/12/2026 : vraie utilisation 353 681 octets (26 %), essai sur table 341 529 (26 %), MIDI USB 430 301 (32 %) ; tests de la logique réussis.
- Quatre barrières sur chaque rafale (150 µs, 10 %), arrêt automatique après 3 min. Par défaut, essai sur table : la fibre reste éteinte.
- Aucun essai de la bobine sans encadrant (E6 à E11).
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme de la batterie de sable (E-10)

- Écrit : `E-10-batterie-sable/firmware/batterie_sable/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrai montage 400 761 octets (30 %), simulation 396 165 octets (30 %) ; tests de la logique réussis.
- Sécurités ajoutées : relais statique collé, pas de courant, consigne maximale par palier (150 °C dans le dépôt ; au-dessus, encadrant).
- Câblage à compléter : 10 kΩ vers la masse sur GPIO 15, 21 et 22.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme de l'énergie des vagues (E-09)

- Écrit : `E-09-energie-vagues/firmware/houle_mesure/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026, sans la partie VL53L1X : vrai montage 424 905 octets (32 %), simulation 422 085 octets (32 %) ; tests de la logique réussis.
- Puissance moyenne par classe de hauteur de vague ; moteur interdit en mode MER.
- Partie VL53L1X écrite mais **non compilée** : la bibliothèque de Pololu n'est pas installée sur le PC.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme du Stirling solaire (E-08)

- Écrit : `E-08-stirling-solaire/firmware/stirling_mesures/`, `logiciel/trace_pv.py` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrais capteurs 437 423 octets (33 %), simulation 425 139 octets (32 %) ; tests de la logique réussis.
- Corrections du dossier : 3° d'erreur d'angle changent le travail mesuré de ≈ 5 % (le dossier disait que non) ; l'AS5600 doit être relié aussi à l'I²C.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme du volant d'inertie (E-07)

- Écrit : `E-07-volant-inertie/firmware/volant_banc/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrai banc 348 255 octets (26 %), simulation 333 191 octets (25 %) ; tests de la logique réussis.
- Vitesse maximale par phase ; le dépôt garde `PHASE 1` (1 000 tr/min, sans disque).
- Câblage à compléter : 1 kΩ vers la masse sur GPIO 25 et 26, sinon ESP32 débranché = moteur à fond (à vérifier en E1).
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programmes de la route qui recharge (E-05)

- Écrit : `E-05-route-recharge/firmware/` (piste et véhicule) et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : piste 1 020 511 octets (77 %), véhicule 1 056 393 octets (80 %), simulations 418 657 et 1 047 197 octets ; tests de la logique réussis.
- Extinction : 0,45 s sans puissance reçue, 1 s sans nouveau capteur (0,5 s seul empêchait de rouler à 0,1 m/s).
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programmes de la main bionique (E-03)

- Écrit : `E-03-main-bionique/firmware/` (brassard et main), `logiciel/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : brassard 979 873 octets (74 %), main 1 008 081 octets (76 %), simulations 991 268 et 1 004 865 octets ; tests de la logique réussis.
- Les enregistrements des volontaires (`donnees/`) ne sont **jamais publiés** ; volontaires codés V01, V02…
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programmes du hoverboard magnétique (E-01)

- Écrit : `E-01-hoverboard-magnetique/firmware/` (banc et télécommande) et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : banc 446 999 octets (34 %), planche 1 021 703 (77 %), simulation 431 131 (32 %), télécommande 962 129 (73 %) ; tests de la logique réussis.
- Mode simulation par défaut. Reste : essai de simulation sur carte, puis banc avec un seul rotor.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme de la station hydrogène (P-00)

- Écrit : `P-00-robot-hydrogene/firmware/station_energie/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 439 686 octets (33 %), simulation 386 110 octets (29 %) ; tests de la logique réussis.
- `HYDROGENE_AUTORISE false` dans le dépôt : aucun hydrogène sans encadrant ni procédure écrite signée. Production seulement par un appui de 3 s sur place.
- Programme du robot non écrit : son matériel n'est pas choisi.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme de la sentinelle des routes (U-08)

- Écrit : `U-08-sentinelle-routes/firmware/sentinelle/`, `logiciel/` et `tests/`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 dans les quatre rôles : véhicule 440 653 octets (33 %), borne 368 165 (28 %), passerelle 375 987 (28 %), test de portée 354 350 (27 %) ; tests de la logique réussis.
- Un seul programme, le rôle se choisit dans `config.h` (véhicule, borne, passerelle, test de portée). `config.h` (clé, téléphones) n'est **jamais publié**.
- Corrections du dossier : chaque répétition a un nouveau numéro de message, avec un numéro d'accident pour n'envoyer qu'un SMS ; la verticale vient du MPU-6050.
- Mode observation et SMS simulés par défaut.
- Jamais essayé sur une vraie carte.

## 25 décembre 2026 (suite) · Programme du réfrigérateur à vaccins (U-07)

- Écrit : `U-07-frigo-vaccins/firmware/frigo_vaccins/` et `tests/test_frigo.cpp`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 218 313 octets (92 %), simulation 1 142 938 octets (87 %) ; tests de la logique réussis.
- Corrections du dossier : la nuit, une seule mesure sous 2 °C déclenche l'alarme GEL (sinon 10 min au lieu de 5) ; 30 jours de mesures au lieu de 90 (mémoire) ; le programme ne peut pas couper la charge de la pile.
- La nuit, le Wi-Fi est coupé : l'alarme sonne sur place seulement. SMS non écrit (option).
- Reste : essai E0 en simulation sur un ESP32 seul, puis E1 et E12.

## 25 décembre 2026 (suite) · Programme de l'éolienne de toit (U-06)

- Écrit : `U-06-eolienne-toit/firmware/eolienne_toit/`, `logiciel/analyse_vent.py` et leurs tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : éolienne 462 390 octets (35 %), station de vent 459 482 octets (35 %), simulation 409 794 octets (31 %) ; tests de la logique réussis.
- Décisions : un seul programme au lieu de deux (`STATION_SEULE` pour la campagne de vent) ; pas de Wi-Fi ; `DEFAUT` gardé en mémoire après une coupure ; bilan d'un lever de soleil au suivant.
- Schéma corrigé : les charges se branchent côté régulateur du shunt de la batterie, sinon leur consommation n'est pas comptée.
- Reste : essai E0 en simulation sur un ESP32 seul, puis E1 et E2 (station de vent).

## 25 décembre 2026 (suite) · Programme de la clim solaire (U-04) et CSV de U-02

- Écrit : `U-04-clim-solaire-hybride/firmware/clim_maquette/` et `tests/test_clim.cpp`, même méthode que U-01 et U-02. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 210 508 octets (92 %), simulation 1 145 512 octets (87 %) ; tests de la logique réussis.
- Décisions : journée sans soleil → froid restant à 10 h puis réseau ; détection d'un relais réseau collé ; le programme alerte au-dessus de 45 °C sur la batterie mais ne peut pas couper la charge solaire (dossier corrigé). Programme de la pièce réelle (phase 3) remis à plus tard : il dépend de la marque du climatiseur.
- U-02 : fichiers CSV avec virgule décimale pour Excel en français (`SIGNE_DECIMAL`). Recompilé (vrai montage, 90 %).
- Reste pour U-04 : essai E0 sur un ESP32 seul.
- Projets encore sans programme : P-00, U-06, U-07, U-08, E-01, E-03, E-04, E-05, E-07, E-08, E-09, E-10.

## 25 décembre 2026 (suite) · Programme de la station eau solaire (U-01)

- Écrit : `U-01-eau-solaire/firmware/station_eau/` et `tests/test_station.cpp`, même méthode que U-02. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 437 818 octets (33 %), simulation 384 726 octets (29 %) ; tests de la logique réussis.
- Décisions : pas de Wi-Fi (donc pas de mot de passe, `config.h` publié) ; journée de mesure de 6 h à 6 h ; une bouteille vidée est reconnue et ne fausse pas la production ; CSV avec virgule décimale pour Excel en français.
- Reste : essai en simulation sur un ESP32 seul, puis M0 (étalonnages).

## 25 décembre 2026 · Programme du réservoir intelligent (U-02)

- Décision : écrire les programmes manquants **un projet à la fois**, en commençant par U-02.
- Écrit : `U-02-reservoir-intelligent/firmware/reservoir/` et `tests/test_reservoir.cpp`. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : simulation 1 133 746 octets (86 %), vrai montage 1 187 618 octets (90 %) ; tests de la logique réussis.
- Méthode réutilisable : pas de g++ sur le poste, donc la logique est en `constexpr` et les tests en `static_assert` ; le compilateur de l'ESP32 les **exécute** pendant la compilation. Vérifié en abîmant le code de 5 façons : 5 échecs détectés.
- Écarts avec l'architecture prévue (raisons dans le README, rubrique 10) : simulation intégrée au programme au lieu du montage Wokwi complet, 10 jours de mesures détaillées au lieu de 60, INA226 et DS3231 lus sans bibliothèque.
- Reste : essai E0 (ESP32 seul), puis les capteurs (E1 à E3).

## 19 décembre 2026 (suite) · Harmonisation des servos (E-02)

- Décision : **une seule table de canaux PCA9685 pour tout le bras**, celle de la main déjà câblée : 0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base (9 et 10 libres). **Une seule loi d'impulsion : 500-2500 µs** (servos diymore).
- Fait dans `E-02-bras-main/firmware/bras_gestes/limites.h` : `CANAUX = {8, 7, 6, 5, 0, 1, 2, 3, 4}`, `US_MIN = 500`, `US_MAX = 2500`, utilisés par `ecrireAngle()`. Le message USB et la page web ne changent pas. `main_robotique_pca9685` : seul un commentaire est ajouté.
- Pas de fichier commun `servos.h` : l'Arduino IDE ne compile pas un fichier hors du dossier du programme. Les valeurs sont écrites aux deux endroits, avec un commentaire.
- Compilation de `bras_gestes` réussie (318 905 octets, 24 %). Test du protocole : syntaxe vérifiée, pas exécuté (pas de g++).
- Reste : recopier les limites des doigts après l'essai E4, et faire l'essai C2 (servos sans rien d'attaché) avant d'attacher un fil.

## 19 décembre 2026 · Dossiers complets des projets

- **Modèle A-Z** : `MODELE_PROJET.md` (18 rubriques + `CLAUDE.md`, `docs/materiel|calculs|fabrication|essais`, `photos/`). Les 21 dossiers le suivent ; U-08 et E-10 ont été complétés (fichiers manquants créés).
- Les projets ont été **rédigés à partir du dossier de présentation**. Les équipes ne sont pas dans le dépôt (liste chez le coordinateur).
- **Code repris** du dépôt `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie` : U-03 ← labo-ot, U-05 ← coupure-clim, U-09 ← suivi-solaire, U-10 ← compteur-energie, E-02 ← bras-gestes, E-06 ← drone-gestes.
- **Relecture** de U-01 à U-08, U-10, E-01, E-05 à E-10 (P-00, U-09, E-02 à E-04 déjà relus, non modifiés). Aucun essai sur matériel ni achat n'a eu lieu ; les fiches d'essais sont « à faire ». Compilations ESP32 réussies et consignées : E-02 (programme de la main et du gant, 11/12/2026) et U-09 (suivi-solaire, 19/12/2026, 81 % de la flash) ; pour les autres programmes repris, la compilation reste à faire.
- **Vérification des noms** (19/12/2026) : aucun nom ni numéro d'étudiant de la liste de la promotion n'apparaît dans le dépôt, ni dans son historique git (seul le coordinateur est cité, volontairement).
- **Vérifications de code faites ici** (19/12/2026) : U-03 : 13 tests Python réussis + test C++ hôte réussi ; U-05 : tests C++ hôte réussis (16 assert + 4 static_assert) ; U-10 : tests C++ hôte réussis (7 assert + 4 static_assert) ; E-06 : 15 tests réussis via Bun avec un module de remplacement de vitest (pas npm). Compilation ESP32 non vérifiée ici.
- **Principales corrections** :
  - U-03 : puissance de la résistance de défaut ≈ 23-26 W (pas 30 W) ; fusible temporisé ne protège pas la résistance ; 6 INA219 au lieu de 5.
  - U-04 : LiFePO4 12,4 V = presque vide, alimentation réseau portée à ≈ 13,3 V ; puissance réelle de la clim ; sécurité fluide frigorigène.
  - U-02 : seuils de fuite (4 L) ; U-06 : incohérences de mât à résoudre par un plan coté.
  - U-08 : portées 8,0 km / 3,6 km, délais X9/T14 ; U-10 : consommation du boîtier, k_U, « compilation du 11/12 » retirée (non consignée) ; U-05 : idem, et défaut de `estLaNuit()` si début = fin.
  - E-01 : forces et puissances recalculées, Earnshaw ajouté ; E-05 : SD de l'IR2184 et alimentation 12 V des drivers, rendements recalculés ; E-07 : énergie de charge ≈ 1,9 kJ, rendement aller-retour ≈ 20 %, vitesse d'éclatement ; E-08 : lunettes teinte 10 minimum (pas 5), Beale, puissance électrique 0,15-1,3 W ; E-09 : puissance des vagues de mer réelles, câble corrigé, sécurité mer ; E-10 : charge solaire ≈ 180-220 °C avec un panneau (pas 250-300 °C), budget ≈ 687 USD.
  - U-01 : règle de la pression de vapeur ; U-07 : volumes d'XPS et glace.
- **« À compléter » par les équipes (communs à presque tous)** : dates, budget disponible et qui paie, matériel du fablab (imprimante 3D PETG, atelier), fournisseurs et prix réels à Djibouti, autorisations de lieu d'essai, numéros d'urgence, plans et photos, licence du code d'origine, validation des règles de sécurité par les encadrants. Spécifiques : plan coté du mât (U-06), compilation ESP32 à refaire et consigner (U-05, U-10, U-03), frigoriste et attestation (U-04, U-07), tarif électricité EdD (U-10), réglementation radio 863-870 MHz (U-08), réglementation drones (E-06), table des marées (E-09), confirmation de la fiche de l'IR2184 (E-05).

## 11 décembre 2026 (suite) · Gant de commande (E-02)

Détail complet : `E-02-bras-main/docs/gant.md`.

| Sujet | Décision | Raison |
|---|---|---|
| Capteurs | 4 capteurs de flexion 4,5" + 1 de 2,2" (pouce), en pont diviseur sur 3V3, résistances 15 kΩ / 47 kΩ | R ≈ √(R tendu × R plié) donne le plus grand écart de tension (estimation : ≈ 700 points ADC) |
| Broches | 32, 33, 34, 35, 36 (ADC1), comme les potentiomètres de la main | L'ADC2 ne marche pas avec le Wi-Fi/ESP-NOW |
| Liaison | ESP-NOW en diffusion, 50 paquets/s de 9 octets, numéro `GROUPE` identique des deux côtés | Pas de box, pas d'adresse MAC à recopier ; le groupe évite de mélanger deux binômes |
| Calcul côté gant | Le gant envoie des % (0 = tendu, 100 = plié), déjà lissés | Même échelle que la main : la main n'a presque rien à changer |
| Calibration du gant | Bouton BOOT ou `c` : 5 s à ouvrir/fermer, min/max en mémoire ; refusée si un capteur bouge trop peu | Chaque capteur et chaque main sont différents ; utilisable sans PC |
| Perte du gant | Après 300 ms sans paquet, la main **garde sa position** | Ne pas lâcher l'objet ; `x` et l'arrêt d'urgence restent là |
| Alimentation du gant | Batterie externe USB pour commencer | Le plus simple et le plus sûr |

- Code : `firmware/gant_esp_now/` (nouveau) et touche `g` ajoutée à `firmware/main_robotique_pca9685/`
  (fonction de réception prévue pour les deux formes de l'API ESP-NOW). **Compilation vérifiée le
  11/12/2026** avec arduino-cli 1.6.0, carte esp32:esp32 **4.0.0**, Adafruit PWM Servo Driver 3.0.3 :
  aucune erreur ni avertissement (gant : 73 % de la flash, main : 75 %). La forme « version 2 » de la
  réception n'a pas été compilée. **Pas encore essayé sur le matériel.**
- Wokwi ne simule qu'une carte : la liaison ESP-NOW ne se teste que sur le matériel. Le gant seul peut
  se tester sur Wokwi avec des potentiomètres.
- Fiches d'essais G1 à G6 ajoutées dans `docs/essais.md`.
- **Essai G0 réussi sur Wokwi** (gant seul, 5 potentiomètres à glissière, `firmware/gant_esp_now/diagram.json`) :
  calibration refusée si rien ne bouge, enregistrée sinon ; mesures 0 / 50 / 100 % justes ; 0 envoi raté.
  La simulation est lente (2 à 11 % du temps réel).
- À faire : commander le matériel du gant (liste dans `docs/materiel.md`), puis essais G1 à G6.

## 11 décembre 2026 · Création du dépôt et main robotique (E-02)

### Organisation

- Création de ce dépôt public pour les projets de classe, séparé du dépôt personnel
  `engineering-project` (qui contient aussi des projets hors dossier de classe).
- Un dossier par projet, nommé comme dans le dossier de présentation ; modèle : `E-02-bras-main/`.
- Les noms des étudiants et les équipes (proposition non confirmée par la promotion) ne sont **pas**
  mis dans ce dépôt public. Ils sont à redemander à Hamdi si besoin.
- Les fichiers sources des PDF du dossier de présentation n'existent plus. Pour modifier un PDF,
  demander à Hamdi de le renvoyer, puis le reconstruire (HTML/CSS rendu en PDF A4, style sobre :
  noir et blanc, une seule police serif type Source Serif 4, pas de police mono, pas de capitales espacées).

### E-02 · Bras et main robotiques : décisions

| Sujet | Décision | Raison |
|---|---|---|
| Ordre | La main d'abord, puis poignet, coude, épaule | La main est la partie la plus délicate ; le bras se dimensionne sur sa masse |
| Lien main / bras | La main + l'avant-bras forment un module relié au bras par 4 fils (6 V, GND, SDA, SCL) | Développer et tester la main seule |
| Mécanique | Doigts à tendons (fil de pêche tressé 20-30 kg), servos dans l'avant-bras, base InMoov | Main légère, pas chère, imprimable |
| Articulations | 3 phalanges et 3 articulations par doigt, un seul fil par doigt qui plie les trois ensemble | Le doigt s'enroule seul autour de l'objet (main sous-actionnée) |
| Retour des doigts | **Recommandé : 2 fils par doigt** (méthode InMoov) au lieu de l'élastique actuel | Toute la force du servo sert à serrer, le servo ne force pas au repos, pas d'élastique qui fatigue à la chaleur |
| Matière | PETG plutôt que PLA | Le PLA ramollit vers 55-60 °C |
| Commande | Potentiomètres maintenant, gant à capteurs de flexion ensuite (2ᵉ ESP32, ESP-NOW) | — |
| Électronique | ESP32 + PCA9685 (I²C, canaux 0-4 doigts, canal 5 poignet) | Le PCA9685 suffit pour tout le bras |
| Alimentation | 6 V / 6 A séparée, GND communs, interrupteur d'arrêt d'urgence ; 6 V / 10 A serait mieux | Chaque servo peut tirer ~2,5 A s'il force |

### E-02 : réponses aux questions de Hamdi

- **Fluidité :** oui. 50 mises à jour par seconde, résolution ≈ 0,44° avec le PCA9685. Les tremblements
  venaient du bruit de l'ADC en mode manuel : corrigés par un lissage et une zone morte de 2 %.
- **Charge (estimations, à vérifier par l'essai E5) :** prise enveloppante 300 à 500 g, pince
  pouce-index 100 à 200 g, objet suspendu jusqu'à ~1 kg. La limite vient du frottement des fils et du
  bras de levier, pas du servo. Calculs : `E-02-bras-main/docs/calculs.md`.

### E-02 : code

- `firmware/main_robotique_wokwi/` : version de Hamdi, testée sur Wokwi.
- `firmware/main_robotique_pca9685/` : version pour le montage réel, écrite le 11/12/2026. Ajouts :
  filtre des potentiomètres, démarrage main ouverte, calibration au clavier enregistrée en mémoire,
  arrêt logiciel `x`, détection du PCA9685. **Compilation vérifiée seulement : pas encore essayée sur
  le matériel ni sur Wokwi.**

### Points ouverts

- Confirmer la présence d'une imprimante 3D au fablab.
- À l'arrivée du matériel : essais E1 (un servo seul), E2 (courant), puis calibration E4.
- Choisir élastique ou 2 fils avant d'imprimer.
- Le projet `bras-gestes` (bras piloté par webcam, dépôt `engineering-project`, branche
  `claude/projets-ingenierie`) utilise d'autres canaux (0-3 bras, 4-8 doigts) et 500-2400 µs :
  harmoniser avant de relier la main au bras.
- Une copie du rapport existe aussi dans `engineering-project`, branche `claude/main-robotique`
  (peut être supprimée).

### Prochaines étapes proposées

1. Le gant (2ᵉ ESP32 + 5 capteurs de flexion, liaison sans fil).
2. Puis les autres projets déjà commencés : E-06 (drone), U-03 (ville qui se répare seule),
   U-01 (dessalement).

## 28 décembre 2026 (suite) · Le parcours des 21 projets

- Décision de Hamdi : un seul prototype par projet, les pièces passent au projet suivant, on avance du plus simple au plus difficile sur 3 ans.
- [`PARCOURS.md`](PARCOURS.md) : ordre, achats restants, pièces partagées, démontage et remontage. Début : U-05, U-03, E-02, U-09 (≈ 655 $).
- Économie estimée : 23 % sur les 20 projets (≈ 9 309 $ au lieu de ≈ 12 014 $). P-00 garde sa version complète.
- À faire : vérifier et adapter le programme de U-09 pour 2 panneaux ; rythme à tenir ≈ 9 séances de 3 h par semaine.
