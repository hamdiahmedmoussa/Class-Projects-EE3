# Fiches d'essais (E-10, batterie de sable)

Une fiche par essai, avec les **mêmes numéros et les mêmes critères de réussite** que le tableau de la
rubrique 12 du `README.md`. **Aucun essai n'a été fait** (19/12/2026) : tous les statuts sont « à faire » et
les champs « Mesures » restent vides jusqu'à l'essai. Ne jamais y écrire une valeur qui n'a pas été mesurée.

Règles communes :

- Remplir la fiche **le jour même** : date, montage, mesures, photos (dans `docs/photos/`, nommées
  `AAAA-MM-JJ_E7_courbe.jpg`), conclusion. Pas de visage ni de nom d'étudiant sur les photos (dépôt public).
- **Tout essai au-dessus de 150 °C (E6 à E11) : un encadrant présent**, liste de contrôle de la rubrique 13 du
  `README.md` cochée avant la chauffe. Jamais de chauffe sans surveillance.
- Les valeurs « attendues » viennent de `calculs.md` : ce sont des **estimations**. L'écart entre estimation
  et mesure est noté dans la rubrique 16 du `README.md`.

| N° | Essai | Critère de réussite (résumé) | Statut |
|---|---|---|---|
| S0 | Simulation Wokwi | Toutes les sécurités coupent la chauffe ; CSV correct | À faire |
| E0 | Étalonnage et coupures | Écarts ≤ 2 °C ; puissance ± 3 % ; 2 coupures ouvrent | À faire |
| E1 | Préparation du sable | Humidité ≤ 0,5 % ; 1 450-1 650 kg/m³ | À faire |
| E2 | Capacité thermique du sable | `c` ≈ 750-850 J/(kg·K), 3 mesures à ± 10 % | À faire |
| E3 | Fil chauffant à l'air libre | R ≈ 2,95 Ω ± 5 % ; perles intactes ; bornes froides | À faire |
| E4 | Petite maquette à 150 °C | 150 °C atteints ; capacité apparente à ± 20 % de E2 | À faire |
| E5 | Contrôles à froid | 2 × ≈ 3,1 Ω ; > 1 MΩ ; 6 + 1 thermocouples ; air sort | À faire |
| E6 | Paliers 150 °C puis 250 °C | Pertes ≈ 52 W et ≈ 97 W ; plus de fumée après la 1re chauffe | À faire |
| E7 | Palier 300 °C | ≥ 300 °C en ≤ 8 h ; ≈ 120 W ; paroi ≤ 60 °C ; bilan ± 15 % | À faire |
| E8 | Conservation 12-24 h | `τ`, `UA` mesurés ; T1 ≥ 120 °C après 12 h | À faire |
| E9 | Restitution par l'air | Air ≥ 150 °C pendant ≥ 1 h ; énergie restituée mesurée | À faire |
| E10 | Cycle solaire jour / nuit | Température, énergie stockée, restituée, rendement mesurés | À faire |
| E11 | Bonus : 400 °C | 400 °C sans défaut ; pertes à 400 °C | À faire |
| E12 | Bonus : comparaison des matériaux | Tableau `c`, ρ, `τ` par matériau | À faire |

---

## S0 : simulation Wokwi

- **Statut :** à faire. **Dépend de :** programme écrit (`firmware/batterie_sable/`, pas encore créé).
- **But :** vérifier la machine d'états et **chaque** sécurité logicielle sans rien chauffer.
- **Montage :** ESP32 simulé ; températures T1 à T6 remplacées par des potentiomètres (mode `SIMULATION`
  de `config.h`) ; LED pour la chauffe et l'alarme. Le MAX31855 et le PZEM-017 ne sont pas des composants de
  base de Wokwi (à vérifier).
- **Méthode :** provoquer un par un : T5 > 700 °C ; un thermocouple sable > consigne + 50 °C ou > 450 °C ;
  lecture absente 5 s (défaut MAX31855) ; paroi > 70 °C ; T1 qui ne monte pas en 30 min à 100 % ; PZEM muet
  10 s ; bouton / commande `x` ; redémarrage de l'ESP32 (doit repartir en `ATTENTE`).
- **Critère de réussite :** chaque sécurité coupe la chauffe (sauf PZEM muet : alarme seulement) ; `DEFAUT`
  reste bloqué jusqu'à `reset` et disparition du défaut ; une ligne CSV correcte toutes les 10 s.
- **Mesures :** sécurités testées : ___ / 8 ; défauts : ___
- **Conclusion :**

## E0 : étalonnage et coupures

- **Statut :** à faire. **Dépend de :** matériel électronique reçu.
- **But :** connaître l'erreur de chaque thermocouple et du wattmètre ; prouver que les deux coupures et
  l'arrêt d'urgence ouvrent le circuit **avant** d'y brancher le fil chauffant.
- **Montage :** thermocouples dans un verre de glace fondante (eau + glace pilée, 0 °C) puis dans l'eau
  bouillante (≈ 100 °C à corriger selon l'altitude et la pression, Djibouti ≈ niveau de la mer) ; PZEM-017 sur
  une charge factice (résistance de puissance ou ampoule) comparé à un multimètre ; REX-C100 sur la charge
  factice avec son thermocouple chauffé (eau chaude ou briquet loin de tout).
- **Méthode :** relever T1 à T6 (et T7 sur le REX) à 0 et ≈ 100 °C ; calculer la correction (gain, décalage)
  pour `config.h` ; comparer U et I du PZEM au multimètre ; ouvrir le contacteur par le REX-C100, par l'arrêt
  d'urgence, par le bouton coup-de-poing ; vérifier qu'il **ne se referme pas seul**.
- **Critère de réussite :** écarts ≤ 2 °C après correction ; puissance à ± 3 % ; les deux coupures
  (REX-C100 et arrêt d'urgence) ouvrent le circuit.
- **Mesures :** écart à 0 °C (T1…T6) : ___ ; à ≈ 100 °C : ___ ; écart PZEM / multimètre : ___ % ; temps
  d'ouverture du contacteur : ___ ; refermeture spontanée : oui / non
- **Conclusion :**

## E1 : préparation et caractérisation du sable

- **Statut :** à faire. **Dépend de :** seaux, tamis (1 mm et 0,2 mm), balance 5 kg, four ≈ 120 °C.
- **Méthode :** noter l'origine ; tamiser (0,2 à 1 mm), laver à l'eau douce jusqu'à eau claire, sécher au
  soleil puis à 120 °C jusqu'à masse constante (deux pesées à 30 min d'écart, écart < 0,1 %) ; peser avant et
  après séchage ; masse d'un litre (récipient de 1 L, remplissage sans tassement).
- **Critère de réussite :** humidité résiduelle ≤ 0,5 % ; masse volumique apparente ≈ 1 450-1 650 kg/m³.
- **Mesures :** origine : ___ ; masse avant / après séchage : ___ / ___ g ; humidité : ___ % ; masse d'un litre :
  ___ g ; salinité (eau de rinçage claire ?) : ___
- **Conclusion :**

## E2 : capacité thermique du sable

- **Statut :** à faire. **Dépend de :** E1, thermos 1 L, balance, thermomètres étalonnés (E0).
- **Méthode (des mélanges) :** chauffer une masse `m_s` de sable sec à `T_s` connue (≈ 100-120 °C, au four),
  la verser dans une masse `m_e` d'eau à `T_e` dans le thermos, relever la température finale `T_f`.
  `c = (m_e · c_eau + C_thermos) · (T_f − T_e) / [m_s · (T_s − T_f)]`, avec `c_eau` = 4 186 J/(kg·K) ;
  `C_thermos` mesurée avec un essai à vide (eau chaude + eau froide). Répéter 3 fois.
- **Critère de réussite :** `c` ≈ 750-850 J/(kg·K) attendu ; 3 mesures concordantes à ± 10 %.
- **Mesures :** essai 1 / 2 / 3 : `c` = ___ / ___ / ___ J/(kg·K) ; `C_thermos` : ___ J/K
- **Conclusion :** (remplace l'hypothèse `c` = 800 de `calculs.md`)

## E3 : fil chauffant à l'air libre

- **Statut :** à faire. **Dépend de :** fil Kanthal, perles, alimentation de laboratoire.
- **Montage :** fil enfilé de perles sur un support en briques réfractaires ou en céramique, **dehors**,
  rien d'inflammable autour, gants et lunettes.
- **Méthode :** mesurer la résistance à froid (fil seul, puis avec queues froides) ; 5 min à 10 V, puis 5 min
  à 20 V ; observer la couleur du fil ; toucher (hors tension, après refroidissement) les bornes ; température
  du relais statique sur son dissipateur (thermomètre infrarouge).
- **Critère de réussite :** R du fil seul ≈ 2,95 Ω ± 5 % (≈ 3,1 Ω avec les queues) ; perles intactes ; aucun
  échauffement des bornes.
- **Mesures :** R fil seul : ___ Ω ; R avec queues : ___ Ω ; courant à 20 V : ___ A ; couleur du fil : ___ ;
  température du relais statique : ___ °C
- **Conclusion :**

## E4 : petite maquette à 150 °C

- **Statut :** à faire. **Dépend de :** E0, E3.
- **Montage :** boîte en acier de ≈ 2 L, ≈ 3 kg de sable sec, 1 boucle de fil en perles, isolation sommaire,
  2 thermocouples, alimentation de laboratoire à puissance réduite, **dehors**.
- **Méthode :** chauffer jusqu'à 150 °C (jamais plus), noter température et puissance toutes les minutes,
  couper, enregistrer le refroidissement. Capacité apparente = énergie électrique fournie moins pertes,
  divisée par l'écart de température.
- **Critère de réussite :** 150 °C atteints ; capacité thermique apparente cohérente avec E2 à ± 20 %.
- **Mesures :** durée : ___ min ; énergie : ___ Wh ; capacité apparente : ___ J/K ; écart avec E2 : ___ %
- **Conclusion :**

## E5 : contrôles à froid du réservoir

- **Statut :** à faire. **Dépend de :** réservoir complet monté (étapes 1 à 9 de `fabrication.md`).
- **Méthode :** résistance de chaque circuit (multimètre, cordons soustraits) ; isolement fil / marmite
  (mégohmmètre 500 V ou multimètre en MΩ) ; lecture de T1 à T6 par l'ESP32 et de T7 sur le REX-C100 ; air
  soufflé dans le tube (soufflante à 20 %) ; pesée du sable ; contrôle de l'évent.
- **Critère de réussite :** 2 × ≈ 3,1 Ω (queues comprises) ; > 1 MΩ ; T1 à T6 lus par l'ESP32 et T7 sur le
  REX-C100, tous ≈ ambiante ± 2 °C ; l'air sort du tube.
- **Mesures :** R circuit A / B : ___ / ___ Ω ; isolement A / B : ___ / ___ MΩ ; masse de sable : ___ kg ;
  débit à froid : ___ L/s
- **Conclusion :**

## E6 : paliers 150 °C puis 250 °C

- **Statut :** à faire. **Dépend de :** E5. **Encadrant présent** (> 150 °C).
- **Méthode :** première chauffe dehors, couvercle entrouvert : 120 °C puis 150 °C, maintien 1 h (fumées du
  liant, vapeur d'eau) ; refroidir, refermer, recontrôler E5 ; puis 250 °C, maintien 1 h (puissance moyenne =
  pertes), puis refroidissement 2 h. Relever aussi l'écart perle (T5) / sable (T1) pour régler les seuils de
  700 °C (ESP32) et 650 °C (REX-C100).
- **Critère de réussite :** pertes ≈ 52 W à 150 °C et ≈ 97 W à 250 °C (estimation) ; aucune fumée après la
  première chauffe ; isolement toujours > 1 MΩ.
- **Mesures :** puissance moyenne de maintien à 150 / 250 °C : ___ / ___ W ; `UA` = P / (T − T_air) : ___ W/K ;
  écart T5 − T1 à 250 °C : ___ K ; fumées : ___
- **Conclusion :**

## E7 : palier 300 °C

- **Statut :** à faire. **Dépend de :** E6. **Encadrant présent.**
- **Méthode :** charge depuis l'ambiante avec 1 circuit (alimentation de labo, ≈ 280 W) ; relever la durée pour
  150 / 250 / 300 °C ; maintien 1 h à 300 °C ; paroi extérieure au thermomètre infrarouge (à l'ombre) ; énergie
  électrique au PZEM-017 ; bilan : électricité = chaleur stockée + pertes.
- **Critère de réussite :** ≥ 300 °C en ≤ 8 h (estimation 6,3 h) ; pertes ≈ 120 W (estimation) ; paroi ≤ 60 °C
  partout (hors sorties de tube) ; bilan d'énergie à ± 15 %.
- **Mesures :** durées 150 / 250 / 300 °C : ___ / ___ / ___ h ; puissance de maintien : ___ W ; paroi max : ___ °C ;
  énergie fournie : ___ kWh ; énergie stockée : ___ kWh ; écart du bilan : ___ %
- **Conclusion :**

## E8 : conservation sur 12 à 24 h

- **Statut :** à faire. **Dépend de :** E7. Local fermé ou zone balisée pendant la nuit, accord de l'université
  (**lieu à compléter**).
- **Méthode :** charge de jour à 300 °C, puis chauffe coupée, contacteur ouvert, tube bouché ; enregistrement
  CSV toutes les 10 s pendant ≥ 36 h sans trou ; tracer `ln(T − T_air)` en fonction du temps : pente = −1/τ,
  `UA = C / τ`.
- **Critère de réussite :** `τ` et `UA` mesurés ; T1 ≥ 120 °C après 12 h (estimation ≈ 127 °C) ; fichier CSV
  sans trou de mesure (exigence X10).
- **Mesures :** `τ` : ___ h ; `UA` : ___ W/K (comparer à E6 / E7) ; T1 après 12 h : ___ °C ; après 24 h : ___ °C ;
  trous dans le CSV : ___
- **Conclusion :** (répond à la question du dossier : combien de temps le sable garde sa chaleur)

## E9 : restitution par l'air

- **Statut :** à faire. **Dépend de :** E7, soufflante, filtre d'entrée. **Encadrant présent** (air de sortie
  jusqu'à ≈ 285 °C).
- **Méthode :** étalonner le débit (méthode du sac à froid, 4 ou 5 valeurs de PWM) ; sable à 300 °C ; faire
  passer l'air, relever T6 (sortie), température d'entrée, tachymètre ; puissance `ṁ · 1 005 · (T6 − T_entrée)`
  et énergie restituée (somme sur le temps). Démonstration : 1 L d'eau dans une casserole sur la sortie d'air
  (tuyau métallique orienté vers le haut, loin des personnes).
- **Critère de réussite :** air de sortie ≥ 150 °C pendant ≥ 1 h ; énergie restituée mesurée et comparée à
  l'estimation (≈ 0,5-0,7 kWh).
- **Mesures :** débit à 100 % : ___ L/s ; T6 au départ : ___ °C ; durée à T6 ≥ 150 °C : ___ min ; puissance
  de départ : ___ W ; énergie restituée : ___ kWh ; temps pour chauffer 1 L d'eau de 35 à 100 °C : ___ min
- **Conclusion :**

## E10 : cycle solaire jour / nuit

- **Statut :** à faire. **Dépend de :** E9, panneau solaire (prêt de l'université ?).
- **Méthode :** relever l'étiquette du panneau (U_mp, I_mp, U_co) ; adapter la longueur de fil si besoin
  (`calculs.md`, §3.4) ; panneau branché en direct sur un circuit (puis, si deux panneaux sont disponibles, un
  par circuit, **jamais en série**) ; charge de 9 h à 16 h, irradiance notée (pyranomètre ou estimation) ;
  restitution le soir ; bilan : énergie solaire → stockée → restituée.
- **Critère de réussite :** température atteinte, énergie solaire stockée, énergie restituée et rendement
  global **mesurés** (estimation avec 1 panneau : ≈ 180-200 °C en fin de première journée ; 300 °C demande deux
  panneaux).
- **Mesures :** puissance max au PZEM : ___ W ; énergie de la journée : ___ kWh ; T1 à 16 h : ___ °C ;
  énergie restituée : ___ kWh ; rendement : ___ %
- **Conclusion :**

## E11 : bonus, 400 °C

- **Statut :** à faire. **Dépend de :** E10 réussi. **Encadrant présent.** Deux circuits sur deux sources
  (T5 déplacé sur le circuit B si besoin).
- **Méthode :** charge à 400 °C (≈ 3,9 h estimées avec 2 × 280 W), maintien 1 h, pertes ; contrôle visuel des
  sorties de cuivre et des bornes ; seuil du REX-C100 revu au besoin (≤ 900 °C).
- **Critère de réussite :** 400 °C atteints sans défaut ni dégradation visible ; pertes à 400 °C mesurées
  (estimation ≈ 164 W).
- **Mesures :** durée : ___ h ; pertes à 400 °C : ___ W ; défauts : ___ ; état du fil (résistance après) : ___ Ω
- **Conclusion :**

## E12 : bonus, comparaison des matériaux

- **Statut :** à faire. **Dépend de :** E2, E8.
- **Méthode :** même protocole (E2 pour `c`, refroidissement pour `τ`) avec 2 ou 3 matériaux : sable de plage
  lavé, sable d'oued, basalte concassé.
- **Critère de réussite :** tableau `c`, masse volumique, `τ` par matériau rempli.

| Matériau | `c` (J/(kg·K)) | ρ (kg/m³) | `τ` (h) |
|---|---|---|---|
| Sable de plage lavé | | | |
| Sable d'oued | | | |
| Basalte concassé | | | |

- **Conclusion :**
