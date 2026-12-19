# Fiches d'essais (U-03)

Une fiche par essai. Le protocole est écrit **avant** l'essai ; on remplit ensuite la date, le montage, les
mesures, ce qui a marché ou non, et la conclusion. Joindre une photo, une capture de l'analyseur logique
ou le journal dans `photos/` quand c'est possible. Les valeurs attendues viennent de [`calculs.md`](calculs.md)
et sont des **estimations**.

Rappel : essais électriques avec l'arrêt d'urgence à portée de main ; essais d'attaque **uniquement sur la
maquette**, sur le réseau isolé, avec l'accord d'un encadrant (voir §13 du rapport).

---

## T0 : tests automatiques du laboratoire Modbus (logiciel PC)

- **Statut :** fait (11/12/2026 et 19/12/2026)

- **But :** vérifier que le code repris fonctionne sur nos ordinateurs.
- **Méthode :** dans `logiciel/labo-ot/` : `python -P -m unittest discover -s tests -t .`
- **Critère de réussite :** 13 tests sur 13 réussis.
- **Date :** 11/12/2026 — **Machine :** Windows 11, Python 3.14.7.
- **Résultat (11/12/2026) :**
  - avec `PYTHONIOENCODING=utf-8` : **13/13 réussis** (0,11 s) ;
  - sans cette variable, sortie redirigée (console en cp1252) : **11/13**, 2 erreurs dans `test_scenario`
    (`test_2_a_travers_le_pare_feu_l_attaque_echoue`, `test_3_meme_en_usurpant_l_adresse_les_autres_regles_tiennent`) :
    le pare-feu plante sur `UnicodeEncodeError` en affichant « → » dans son alerte, puis ferme la connexion.
- **Deuxième passage, 19/12/2026** (Linux, Python 3.13.18, commande `python3 -P -m unittest discover -s tests -t .`) :
  **13 tests, 13 réussis (OK)**, 0,06 s ; avec `PYTHONIOENCODING=cp1252` : **13 tests, 2 erreurs** (les mêmes deux
  tests de `test_scenario`, `UnicodeEncodeError` sur « \u2192 »).
- **Conclusion :** le code est correct ; problème d'affichage seulement sous Windows. Lancer avec
  `PYTHONIOENCODING=utf-8` (ou `python -X utf8`) en attendant une correction. **Réussi (avec contournement).**

## T0b : compilation de l'automate ESP32 du laboratoire

- **Statut :** fait le 11/12/2026 (rapporté par le coordinateur) ; non vérifié ici

- **Méthode :** `arduino-cli compile --fqbn esp32:esp32:esp32 firmware/automate-esp32` (carte esp32 4.0.0,
  arduino-cli 1.6.0), avec un `config.h` d'essai (copie hors du dépôt).
- **Critère de réussite :** compile avec un mot de passe changé ; **refuse** de compiler avec celui de l'exemple.
- **Date :** 11/12/2026.
- **Résultat (11/12/2026, rapporté par le coordinateur ; **non vérifié le 19/12/2026** : arduino-cli absent) :** compilation réussie (973 596 octets = 74 % de la mémoire programme ; 51 356 octets = 15 % de
  la mémoire vive). Avec le `config.h` d'exemple : erreur « static assertion failed: Change
  RESEAU_LABO_MOT_DE_PASSE dans config.h. », comme prévu.
- **Conclusion :** **réussi.** Pas encore téléversé sur une carte.

## T0c : test C++ de `poste.h` sur ordinateur

- **Statut :** fait le 19/12/2026

- **Méthode :** `g++ -std=c++17 -o test firmware/tests/test_poste.cpp && ./test`
- **Critère de réussite :** le programme affiche que tous les tests passent.
- **Résultat :** non vérifié le 11/12/2026 (g++ absent de l'ordinateur). **19/12/2026** (Linux, g++ 13.3.0) :
  compilation sans erreur, le programme affiche **« Tous les tests passent. »**, code de sortie 0.
- **Conclusion :** **réussi** : la logique Modbus de `poste.h` est correcte sur ordinateur. Cela ne prouve rien
  sur la carte ESP32 (essai T1).

## T1 : laboratoire avec l'automate ESP32 et 3 LED

- **Statut :** à faire

- **But :** refaire les 3 expériences de `labo-ot` avec un vrai équipement Modbus.
- **Montage :** ESP32 + 3 LED (GPIO25, 26, 27, résistances 220 Ω) ; PC connecté au Wi-Fi « Labo-OT ».
- **Méthode :** voir §10 du rapport : pare-feu `--automate 192.168.4.1:502`, supervision, puis attaque directe
  et attaque via le pare-feu.
- **Critère de réussite :** attaque directe → les 3 LED s'éteignent ; via le pare-feu → LED allumées, alertes au journal.
- **Mesures :** temps de réponse d'une lecture en direct : ___ ms ; via le pare-feu : ___ ms
- **Observations :**
- **Conclusion :**

## T2 : logique de rétablissement en simulation

- **Statut :** à faire

- **But :** valider `flisr.py` sans matériel.
- **Méthode :** tests `tests/test_flisr.py` (à écrire) sur le simulateur `reseau.py`.
- **Critère de réussite :** pour chaque cas, le plan de manœuvres est exact et dans le bon ordre.

| Cas | Plan attendu | Quartiers sains réalimentés attendus | Résultat |
|---|---|---|---|
| Défaut en Q1 | Ouvrir K2, fermer K3 | Q2, Q3, Q4 | |
| Défaut en Q2 | Ouvrir K2, refermer K1 (K3 reste ouvert) | Q1, Q3, Q4 | |
| Défaut en Q3 | Ouvrir K4, refermer K5 | Q1, Q2, Q4 | |
| Défaut en Q4 | Ouvrir K4, fermer K3 | Q1, Q2, Q3 | |
| Défaut fugitif | Aucun (le réenclenchement suffit) | Tous | |
| Un automate ne répond pas | Arrêt de la séquence, alerte, aucun bouclage | Selon le cas | |

- **Conclusion :**

## T3 : mesures des INA219 et courants réels

- **Statut :** à faire

- **But :** vérifier les capteurs et remplacer les estimations de `calculs.md` par des mesures.
- **Méthode :** pour chaque INA219, comparer à un multimètre en série : 1 quartier, 2 quartiers, 4 quartiers,
  défaut (≤ 2 s).
- **Critère de réussite :** écart < 5 % (ou < 10 mA aux faibles courants).

| Point | Multimètre (A) | INA219 (A) | Écart (%) |
|---|---|---|---|
| 1 quartier (≈ 0,2 A attendu) | | | |
| 2 quartiers (≈ 0,4 A) | | | |
| 4 quartiers (≈ 0,8 A) | | | |
| Défaut (≈ 2,2-2,6 A) | | | |

- **Puissance dans la résistance de défaut :** ___ W (estimation : ≈ 23 à 26 W)

- **Tension au nœud le plus loin, 4 quartiers par un seul poste :** ___ V (attendu ≥ 11,4 V)
- **Conséquence :** seuil retenu ___ A (estimation : 1,2 A)
- **Conclusion :**

## T4 : protection locale (disjoncteur de tête)

- **Statut :** à faire

- **But :** exigences X1 et X2.
- **Montage :** poste A, K1, Q1, résistance de défaut ; analyseur logique sur Q1 et sur l'interrupteur de défaut.
- **Méthode :** 10 défauts ; mesurer sur l'analyseur le temps entre la fermeture de l'interrupteur et la
  disparition de la tension en Q1. Puis 30 min à pleine charge (4 quartiers par un seul poste), sans défaut.
- **Critère de réussite :** coupure < 20 ms pour les 10 défauts ; 0 déclenchement intempestif en 30 min.

| Essai | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| Temps de coupure (ms) | | | | | | | | | | |

- **Déclenchements intempestifs en 30 min :** ___ ; **température de la résistance après l'essai :** ___ °C
- **Conclusion :**

## T5 : auto-réparation de la maquette

- **Statut :** à faire

- **But :** exigences X3, X4, X5 (le cœur du projet).
- **Méthode :** défaut permanent (interrupteur maintenu ≤ 10 s, puis retiré et indicateurs acquittés).
  4 positions × 5 répétitions. Temps de rétablissement = de la fermeture de l'interrupteur de défaut au retour
  de la tension sur le **dernier** quartier sain (analyseur logique), comparé au chronomètre du contrôleur.
- **Critère de réussite :** bon tronçon isolé 20/20 ; 3 quartiers sur 4 réalimentés à chaque fois ;
  temps ≤ 5 s (estimation : ≈ 1,1 à 3 s).

| Position | Essai | Tronçon isolé | Quartiers réalimentés | Temps analyseur (s) | Temps contrôleur (s) |
|---|---|---|---|---|---|
| Q1 | 1 à 5 | | | | |
| Q2 | 1 à 5 | | | | |
| Q3 | 1 à 5 | | | | |
| Q4 | 1 à 5 | | | | |

- **Temps moyen :** ___ s ; **temps maximal :** ___ s ; **écart avec l'estimation :**
- **Conclusion :**

## T6 : défaut fugitif

- **Statut :** à faire

- **But :** exigence X6.
- **Méthode :** fermer l'interrupteur de défaut ≈ 0,2 s seulement (avant la fin de la temporisation de 0,5 s).
- **Critère de réussite :** K1 (ou K5) se referme au réenclenchement, aucun organe n'est ouvert, tous les
  quartiers sont réalimentés en ≈ 0,5 s. 5 répétitions.
- **Mesures :** durée de coupure : ___ / ___ / ___ / ___ / ___ s
- **Conclusion :**

## T7 : attaques à travers le pare-feu

- **Statut :** à faire

- **But :** exigences X7, X8, X9. **Uniquement sur la maquette, réseau isolé, accord d'un encadrant.**
- **Méthode :** rejouer chaque scénario ; puis envoyer 50 commandes légitimes depuis la supervision et le
  contrôleur (dont 5 séquences de rétablissement complètes) ; mesurer le temps de réponse direct et via le pare-feu.
- **Critère de réussite :** 100 % des scénarios bloqués ; 0 commande légitime bloquée ; < 20 ms ajoutées.

| Scénario | Ce que fait l'attaquant | Attendu | Bloqué ? | Règle qui a bloqué |
|---|---|---|---|---|
| A1 | Écrit depuis une adresse inconnue | Bloqué | | |
| A2 | Abaisse les seuils de protection (sabotage discret) | Bloqué | | |
| A3 | Ouvre tous les organes en une commande | Bloqué | | |
| A4 | Ferme K3 alors que les deux côtés sont sous tension | Bloqué | | |
| A5 | Referme un disjoncteur verrouillé avant l'isolement (referme sur le défaut) | Bloqué | | |
| A6 | Usurpe l'adresse de la supervision puis fait A2 et A3 | Bloqué | | |
| A7 | Mitraille des écritures (plus que la limite par minute) | Bloqué | | |
| A8 | Envoie des trames mal formées ou une fonction de diagnostic | Bloqué | | |

- **Commandes légitimes bloquées :** ___ / 50
- **Temps de réponse moyen :** direct ___ ms ; via le pare-feu ___ ms ; retard ajouté ___ ms
- **Conclusion :**

## T8 : isolement du réseau du laboratoire

- **Statut :** à faire

- **Méthode :** depuis un ordinateur sur un **autre** réseau (et depuis le PC de supervision, sans passer par
  le pare-feu dans la version Raspberry Pi), tenter de lire un automate.
- **Critère de réussite :** aucun automate joignable hors du chemin prévu.
- **Résultat :**
- **Conclusion :**

## T9 : endurance et chaleur

- **Statut :** à faire

- **Méthode :** 2 h de fonctionnement, 20 défauts répartis ; noter la température du coffret, du convertisseur
  et de la résistance de défaut (thermomètre infrarouge) ; noter la température de la salle.
- **Critère de réussite :** 20/20 rétablissements réussis ; aucune dérive des mesures ; coffret < 50 °C.

| Heure | Température salle (°C) | Coffret (°C) | Convertisseur (°C) | Rétablissements réussis |
|---|---|---|---|---|
| | | | | |

- **Conclusion :**
