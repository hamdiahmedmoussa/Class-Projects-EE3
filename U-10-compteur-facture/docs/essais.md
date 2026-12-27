# Fiches d'essais (U-10)

Une fiche par essai : date, montage, mesures, conclusion. Ajouter une photo ou une vidéo dans
`docs/photos/`. Un essai n'est **réussi** que si le critère de réussite est atteint ; sinon noter
pourquoi et ce qui a été changé avant de recommencer.

**Règle de sécurité commune :** aucun essai n'ouvre un tableau électrique. Les essais sur un appareil
se font sur la **rallonge dédoublée préparée par un électricien** ; l'essai T8 commence par une pose
faite par l'électricien (README, rubrique 13).

---

## T0 : tests des calculs sur ordinateur

- **But :** vérifier `valeurEfficace()`, `courantEfficace()`, `energieKWh()` et les vérifications de mots
  de passe sans ESP32.
- **Méthode :**
  ```bash
  g++ -std=c++17 -o test_mesure tests/test_mesure.cpp && ./test_mesure
  g++ -std=c++17 -o test_securite tests/test_securite.cpp && ./test_securite
  ```
- **Critère de réussite :** les deux programmes affichent « Tous les tests passent. »
- **Date :** 19/12/2026
- **Statut : fait, réussi.**
- **Résultat :** g++ 13.3.0 (Ubuntu), commande exacte `g++ -std=c++17 -Wall` sur chaque fichier.
  `tests/test_mesure.cpp` : affiche « Tous les tests passent. », code de sortie 0, aucun avertissement
  (7 vérifications `assert` : valeur efficace de 0,5 V, 15 A, 16,5 A avec calibration 1,1, signal plat → 0 A,
  deux énergies = 1 kWh, 0 échantillon). `tests/test_securite.cpp` : « Tous les tests passent. », code 0
  (4 vérifications faites par le compilateur, `static_assert`). Les deux programmes se compilent donc
  sans erreur.
  Contrôle indépendant en Python : sinusoïde de 0,5 V efficace sur 10 périodes → 0,5 V ; à 49,8 Hz → 0,50095 V (+ 0,19 %).
- **Conclusion :** les calculs de `mesure.h` et les vérifications de `securite.h` sont corrects sur
  ordinateur. Cela ne prouve rien sur la carte ESP32 ni sur la pince réelle.

## T1 : compilation du programme

- **But :** vérifier que le programme repris compile pour l'ESP32.
- **Méthode :** copie du dossier `firmware/compteur-energie/` dans un dossier de travail, `config.h` créé
  à partir de `config.exemple.h` avec des mots de passe d'essai (non publiés), puis
  `arduino-cli compile --fqbn esp32:esp32:esp32 compteur-energie` (carte esp32 4.0.0).
- **Critère de réussite :** compilation sans erreur ; occupation de la mémoire affichée.
- **Statut : réussi** le 26/12/2026.
- **Résultat :** vraie mesure 1 060 793 octets (80 %), simulation 1 051 568 octets (80 %) ;
  mémoire vive 18 % et 16 %. Mots de passe d'exemple refusés, comme prévu.
- **Conclusion :** le programme compile. Pas encore téléversé sur une carte.

## T2 : mode simulation et tableau de bord

- **Montage :** ESP32 seul, USB. `MODE_SIMULATION true`.
- **Méthode :** téléverser ; lire l'adresse dans le Moniteur série (115200 bauds) ; l'ouvrir sur un
  téléphone du même Wi-Fi ; puis couper le Wi-Fi de la box et vérifier le réseau `Compteur-Energie`.
- **Mesures :** mot de passe demandé : oui / non ; mauvais mot de passe refusé : oui / non ;
  courbe qui monte et descend : oui / non ; facture prévue en FDJ après ≈ 1 min : oui / non ; appareils allumés et éteints : oui / non ;
  réseau du boîtier : oui / non
- **Critère de réussite :** tous « oui ».
- **Statut : à faire.**
- **Date / conclusion :**

## T3 : pince à vide et consommation du boîtier

- **Montage :** étape 1 de `fabrication.md`, pince branchée, **aucun câble dans la pince**.
- **Méthode :** relever le courant affiché pendant 5 min ; mesurer la consommation du boîtier avec un
  testeur USB (ou la prise wattmètre sur le chargeur).
- **Mesures :** tension du point milieu : ___ V ; courant affiché à vide (max sur 5 min) : ___ A ;
  consommation du boîtier : ___ W
- **Critère de réussite :** 0 A affiché (bruit sous `SEUIL_BRUIT_A`) ; boîtier ≤ 1 W.
- **Statut : à faire.**
- **Date / conclusion :**

## T4 : calibration sur un appareil résistif

- **Montage :** SCT-013-030 sur un conducteur de la rallonge dédoublée ; bouilloire (≈ 2 kW) ;
  pince multimètre sur le même conducteur ; prise wattmètre en amont.
- **Méthode :** relever 3 fois le courant affiché et le courant de référence ; calculer
  `CALIBRATION = référence ÷ affiché` ; téléverser ; refaire 3 mesures.
- **Mesures :**

  | | Référence (A) | Affiché avant (A) | Affiché après (A) | Écart après (%) |
  |---|---|---|---|---|
  | 1 | | | | |
  | 2 | | | | |
  | 3 | | | | |

  `CALIBRATION` retenue : ___ ; tension de la prise : ___ V
- **Critère de réussite :** écart ≤ 3 % après calibration.
- **Statut : à faire.**
- **Date / conclusion :**

## T5 : linéarité

- **Méthode :** une charge à la fois : lampe (≈ 60 W), ventilateur, fer, bouilloire, clim mobile ;
  deux charges ensemble pour dépasser 10 A si la rallonge le permet (≤ 16 A).

  | Charge | Référence (A) | Affiché (A) | Écart (%) | Puissance wattmètre (W) | Puissance affichée (W) |
  |---|---|---|---|---|---|
  | | | | | | |

- **Critère de réussite :** écart de courant ≤ 3 % de 1 à 15 A. Noter l'écart de **puissance** pour les
  appareils à moteur (attendu : surestimation de la v1, `calculs.md` § 6).
- **Statut : à faire.**
- **Date / conclusion :**

## T6 : mesure de la tension (version 2)

- **Méthode :** adaptateur 9 V AC et multimètre sur deux prises du même circuit ; 10 relevés sur la
  journée (la tension varie avec la charge du réseau).
- **Mesures :** tension multimètre : ___ V ; tension affichée : ___ V ; facteur `k_U` retenu : ___
- **Critère de réussite :** écart ≤ 2 % sur les 10 relevés.
- **Statut : à faire.**
- **Date / conclusion :**

## T7 : puissance active et facteur de puissance (version 2)

- **Méthode :** comme T5, en comparant P et FP avec la prise wattmètre ; régler la correction de phase
  sur un appareil résistif (FP doit être ≈ 1,00), puis vérifier sur un ventilateur et une clim.

  | Charge | P wattmètre (W) | P affichée (W) | Écart (%) | FP wattmètre | FP affiché |
  |---|---|---|---|---|---|
  | | | | | | |

- **Critère de réussite :** écart de P ≤ 5 % ; FP à ± 0,05.
- **Statut : à faire.**
- **Date / conclusion :**

## T8 : maison entière sur 24 h

- **Préalable :** pose de la SCT-013-000 par l'électricien (`fabrication.md`, étape 6), encadrant
  présent, accord de l'occupant.
- **Méthode :** relever l'index du compteur EdD (photo) et l'énergie du boîtier au début ; idem 24 h
  plus tard.
- **Mesures :** index EdD début / fin : ___ / ___ kWh → ___ kWh ; boîtier : ___ kWh ; écart : ___ %
- **Critère de réussite :** écart ≤ 10 % (v1), ≤ 5 % (v2).
- **Statut : à faire.**
- **Date / conclusion :**

## T9 : reconnaissance des appareils

- **Méthode :** apprendre chaque appareil (mode apprentissage, appareil seul) ; puis pendant
  plusieurs jours, noter à la main chaque allumage / extinction des appareils suivis (heure, appareil)
  et comparer au journal du boîtier.

  | Appareil | ΔP appris (W) | Événements réels | Bien attribués | Taux (%) |
  |---|---|---|---|---|
  | Climatiseur | | | | |
  | Chauffe-eau | | | | |
  | Réfrigérateur | | | | |

  Type de climatiseur (inverter ou non) : ___
- **Critère de réussite :** ≥ 80 % pour chacun des 3 appareils principaux (au moins 20 événements par
  appareil).
- **Statut : à faire.**
- **Date / conclusion :**

## T10 : coupure de courant

- **Méthode :** noter l'énergie affichée, débrancher le boîtier 1 min, rebrancher.
- **Mesures :** énergie avant / après : ___ / ___ kWh ; date et heure justes après redémarrage : oui / non
- **Critère de réussite :** perte ≤ l'énergie des 10 dernières minutes ; date juste sans internet.
- **Statut : à faire.**
- **Date / conclusion :**

## T11 : prévision de la facture

- **Préalable :** grille tarifaire EdD réelle saisie (à compléter) ; date du dernier relevé EdD saisie.
- **Méthode :** noter la facture prévue aux 10e, 20e et 25e jours ; comparer à la facture reçue.

  | Jour | Énergie prévue (kWh) | Facture prévue (FDJ) |
  |---|---|---|
  | 10 | | |
  | 20 | | |
  | 25 | | |
  | Facture réelle | | |

- **Critère de réussite :** écart ≤ 10 % au 20e jour.
- **Statut : à faire.**
- **Date / conclusion :**

## T12 : alerte de consommation anormale

- **Méthode :** abaisser pour l'essai le seuil « chauffe-eau allumé trop longtemps » à 10 min ; allumer
  le chauffe-eau ; chronométrer l'apparition de l'alerte (page, LED, buzzer si monté). Remettre le seuil.
- **Mesures :** délai d'alerte : ___ min ; alerte visible sur la page : oui / non ; LED : oui / non
- **Critère de réussite :** alerte en moins de 15 min après le dépassement.
- **Statut : à faire.**
- **Date / conclusion :**

## T13 : endurance chaleur et poussière

- **Méthode :** boîtier en place 7 jours ; noter la température du local (thermomètre) et le nombre
  de redémarrages (compteur à ajouter dans la page).
- **Mesures :** température max du local : ___ °C ; redémarrages : ___ ; dérive du courant à vide : ___ A
- **Critère de réussite :** aucun redémarrage inattendu ; courant à vide toujours 0 A.
- **Statut : à faire.**
- **Date / conclusion :**
