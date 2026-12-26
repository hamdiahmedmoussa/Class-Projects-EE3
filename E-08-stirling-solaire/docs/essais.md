# Fiches d'essais (E-08)

Le protocole est **écrit avant les essais** (exigence du dossier). Remplir une fiche par essai : date,
heure, conditions (ciel, vent, température de l'air, rayonnement direct estimé), montage, mesures, ce qui
a marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans `docs/photos/` et le fichier CSV du
journal quand il existe. **Aucun essai n'a encore été fait** (19/12/2026).

Règles pour tous les essais :

- **Essais au soleil concentré (E2, E3, E4, E14, E15, E16) : encadrant présent** (Dr Fathi Farah Fadoul
  ou Mme Hamda Abdi Atteyeh, ou personne désignée) **et au moins deux autres personnes** ; lunettes ou
  masque de soudage **teinte 10 minimum** (la teinte 5 ne suffit pas) pour toute personne présente dès que
  la parabole est découverte ; on ne regarde jamais l'antenne ni les miroirs ; zone interdite balisée
  (rayon ≥ 3 m autour du foyer + cône côté soleil), extincteur et couverture anti-feu sur place. Liste de
  contrôle du README (rubrique 13) cochée avant de commencer. Défocalisation : tourner la parabole hors du
  soleil depuis l'arrière ; housse en secours.
- Essais sur flamme (E5, E9 à E13) : à l'atelier, extincteur à portée, accord de l'encadrant.
- Les trois mesures promises par le dossier : **température au point focal**, **vitesse du moteur**,
  **puissance électrique produite**.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi avant
  de passer à l'essai suivant.
- Toujours noter l'heure : le rayonnement direct change dans la matinée.

---

## S0 : simulation Wokwi du programme d'enregistrement

- **Statut :** à faire
- **But :** vérifier la logique du programme avant d'avoir le matériel.
- **Montage :** une carte ESP32 seule, `MODE_SIMULATION true` (valeurs inventées), puis `false` sans aucun capteur : le programme doit
  tourner et tout annoncer absent. Les alarmes et la vitesse sont vérifiées par `tests/test_stirling.cpp`.
- **Critère de réussite :** toutes les réactions conformes.

| Scénario | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Démarrage, un capteur débranché | Message « capteur absent », le reste fonctionne | | |
| Bouton d'index appuyé toutes les 125 ms | 480 tr/min affichés | | |
| « Tête chaude » > 500 °C (potentiomètre) | Alarme + « DÉFOCALISER » + ligne dans le journal | | |
| Vitesse > 1 200 tr/min | Alarme | | |
| Commande `d` | Journal démarré, 1 ligne par seconde | | |
| Commande `p` | Fichier de cycle (pression, angle) enregistré | | |
| Bouton repère | Marqueur dans la ligne CSV | | |

- **Conclusion :**

---

## E0 : étalonnage des capteurs

- **Statut :** à faire
- **But :** connaître et corriger l'erreur de chaque capteur avant les mesures.
- **Méthode :**
  1. Thermocouples (3 MAX31855) : glace fondante (0 °C) puis eau bouillante (≈ 100 °C au niveau de la mer).
  2. DS18B20 : les 5 dans le même bain d'eau tiède bien brassé, à 3 températures ; noter l'écart de chacune
     à la moyenne (appairage entrée / sortie pour le calcul de la chaleur rejetée). Noter leurs adresses.
  3. INA219 : comparer tension et courant à un multimètre sur une résistance connue (3 points).
  4. MPX4250AP : lecture comparée à la pression atmosphérique du jour (station météo de l'aéroport ou
     baromètre) ; vérifier que la sortie suit en soufflant doucement dans le tube.
  5. AS5600 : volant tourné à la main, angle lu contre repères tous les 90°.
- **Mesures :**

| Capteur | Référence | Valeur lue | Écart | Correction retenue |
|---|---|---|---|---|
| TC1 à 0 °C / 100 °C | | | | |
| TC2 à 0 °C / 100 °C | | | | |
| TC3 à 0 °C / 100 °C | | | | |
| DS18B20 n°1 à 5 (bain) | | | | |
| INA219 n°1 tension / courant | | | | |
| MPX4250AP | | | | |
| AS5600 0° / 90° / 180° / 270° | | | | |

- **Critère de réussite :** thermocouples ± 2 °C, DS18B20 appairées à ± 0,1 °C après correction, INA219
  ± 2 %, pression ± 1,5 kPa.
- **Conclusion :**

---

## E1 : géométrie et foyer de l'antenne

- **Statut :** à faire
- **But :** connaître la surface utile et la position du foyer.
- **Méthode :** mesurer largeur, hauteur, profondeur ; position du support de LNB ; surface d'ouverture
  (projection de l'antenne vue depuis la direction du faisceau). Pour une antenne à foyer central :
  `f = D² / (16 c)` (D diamètre, c profondeur).
- **Mesures :** largeur …… cm ; hauteur …… cm ; profondeur …… cm ; distance centre de l'antenne - support de
  LNB …… cm ; surface d'ouverture estimée …… m².
- **Critère de réussite :** foyer localisé à ± 1 cm (confirmé en E2), surface connue à ± 5 %.
- **Conclusion :**

---

## E2 : température au point focal

- **Statut :** à faire
- **But :** première mesure promise ; vérifier la concentration et repérer les miroirs mal collés.
- **Montage :** cible acier 100 × 100 × 3 mm peinte en noir au foyer, thermocouple K Inconel + MAX31855 ;
  mini-cellule dans son tube ; lunettes ou masque teinte 10 ; la tache se regarde sur écran (webcam ou
  téléphone derrière un filtre teinte 10), jamais à l'œil nu.
- **Méthode :** parabole couverte, pointer, **découvrir bande de miroirs par bande** (jamais tout d'un
  coup : le flux et la température montent par paliers) ; recaler toutes les 2 min ; noter la température
  toutes les 10 s jusqu'à stabilisation ou **arrêt à 900 °C** ; mesurer le diamètre de la tache (photo +
  cible graduée gravée sur une autre plaque acier). Recommencer en avançant et en reculant la cible de
  ± 2 cm.

| Heure | DNI estimé (W/m²) | Position de la cible (mm) | T max (°C) | Temps pour atteindre T max (s) | Diamètre de la tache (mm) |
|---|---|---|---|---|---|
| | | 0 | | | |
| | | + 20 | | | |
| | | − 20 | | | |

- **Critère de réussite :** **≥ 500 °C** ; tache ≤ 40 mm à la meilleure position.
- **Conclusion :**

---

## E3 : puissance au foyer (calorimètre) et rendement optique

- **Statut :** à faire
- **But :** mesurer la puissance concentrée et le rendement optique.
- **Montage :** bloc aluminium 0,486 kg (C ≈ 436 J/K) face noire au foyer, flancs isolés ; thermocouple au
  centre ; DNI estimé par la mini-cellule.
- **Méthode :** bloc refroidi à ≈ T_air − 5 °C ; découvrir la parabole ; enregistrer chaque seconde ;
  couvrir dès T_air + 15 °C ; pente `dT/dt` entre ces deux bornes ; `P_foyer = C × (dT/dt) / 0,92`.
  3 répétitions ; puis nettoyer les miroirs et recommencer (effet de la poussière).

| N° | Heure | DNI (W/m²) | dT/dt (°C/s) | P_foyer (W) | P_sol = DNI × A (W) | η_opt |
|---|---|---|---|---|---|---|
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |
| Après nettoyage | | | | | | |

- **Critère de réussite :** **P_foyer ≥ 120 W** à ≈ 800 W/m² et **η_opt ≥ 33 %** (estimation 58 %).
- **Conclusion :**

---

## E4 : tenue de visée

- **Statut :** à faire
- **But :** savoir tous les combien recaler la parabole.
- **Méthode :** cible acier graduée au foyer (sans thermocouple), parabole bien pointée à t = 0 puis laissée
  fixe ; noter la position du centre de la tache toutes les 30 s pendant 5 min (vidéo à travers le filtre
  teinte 10). Recommencer à 9 h, 12 h et 15 h.

| Heure | Dérive mesurée (mm/min) | Temps avant que la tache sorte d'un cercle de 58 mm (min) |
|---|---|---|
| | | |

- **Critère de réussite :** dérive mesurée (estimation ≈ 2,6 mm/min) et intervalle de recalage défini ;
  recalage manuel réalisable en < 20 s grâce au pointeur solaire.
- **Conclusion :**

---

## E5 : kit moteur de référence

- **Statut :** à faire
- **But :** valider la mesure de vitesse et de puissance électrique sur un moteur qui marche.
- **Montage :** kit sur lampe à alcool ; aimant + capteur Hall ; sortie du petit générateur sur INA219 et
  rhéostat ; tachymètre laser de comparaison.
- **Mesures :** vitesse ESP32 …… tr/min ; tachymètre …… tr/min ; tension …… V ; courant …… mA ;
  puissance …… W ; température du cylindre chaud (IR) …… °C.
- **Critère de réussite :** vitesse ESP32 = tachymètre ± 2 % ; puissance mesurée et cohérente avec la
  notice du kit.
- **Conclusion :**

---

## E6 : étanchéité et frottement du piston moteur

- **Statut :** à faire
- **But :** vérifier le point dur annoncé par le dossier.
- **Méthode :** cylindre vertical, propre et sec. (a) Fond bouché (bouchon + joint), piston posé en haut :
  chronométrer la descente sur 20 mm. (b) Fond ouvert : le piston doit tomber librement sans point dur ;
  le tourner de 90° et recommencer. Noter l'alésage et le diamètre du piston mesurés.

| Essai | Diamètre alésage (mm) | Diamètre piston (mm) | Jeu diamétral (mm) | Temps sur 20 mm, bouché (s) | Libre, ouvert ? |
|---|---|---|---|---|---|
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |

- **Critère de réussite :** **≥ 60 s** bouché (estimation : ≈ 80 s pour 0,06 mm de jeu, plusieurs minutes
  pour 0,02-0,04 mm) et glissement libre ouvert.
- **Conclusion :**

---

## E7 : étanchéité de la tête chaude et du moteur assemblé

- **Statut :** à faire
- **Méthode :** (a) tête chaude seule bouchée, ≈ 0,3 bar, eau savonneuse ; (b) moteur assemblé : tourner le
  volant lentement à la main et sentir le « rebond » (l'air comprimé repousse) ; bouchon de la prise de
  pression retiré : le rebond doit disparaître (preuve que c'est bien l'air).
- **Critère de réussite :** aucune bulle ; rebond net, qui dure au moins une demi-seconde quand on lâche le
  volant au point de compression.
- **Conclusion :**

---

## E8 : rotation à froid et calage

- **Statut :** à faire
- **Méthode :** prise de pression ouverte (pas de compression) : couple de frottement mesuré avec une
  ficelle enroulée sur la poulie (r = 20 mm) et un peson tiré lentement ; vérifier le calage à 90°
  (positions des deux pistons relevées tous les 45°).
- **Mesures :** force pour faire tourner …… g → couple …… N·m ; calage mesuré …… °.
- **Critère de réussite :** couple de frottement ≤ 0,01 N·m (à affiner) ; calage 90° ± 5°.
- **Conclusion :**

---

## E9 : premier fonctionnement sur flamme

- **Statut :** à faire
- **But :** faire tourner le moteur seul, sans soleil.
- **Montage :** moteur sur banc, brûleur à butane sous le fond de la tête chaude, eau en circulation,
  enregistrement.
- **Méthode :** chauffer ; essayer de lancer à la main tous les 50 °C à partir de 200 °C ; noter la
  température de démarrage ; puis régler la flamme pour 3 températures (≈ 300, 400, 450 °C, jamais
  > 500 °C) et noter la vitesse stabilisée à vide.

| T tête chaude (°C) | T culasse froide (°C) | Vitesse à vide (tr/min) | Remarques |
|---|---|---|---|
| Démarrage : | | | |
| ≈ 300 | | | |
| ≈ 400 | | | |
| ≈ 450 | | | |

- **Critère de réussite :** démarre seul après une impulsion et tourne **≥ 10 min** ; vitesse 300 à
  800 tr/min ; pas d'alarme de survitesse (> 1 200 tr/min).
- **Si le moteur ne démarre pas :** vérifier le sens de lancement, la compression (E7), le frottement
  (E8), le jeu du déplaceur aux fonds, puis les fuites (eau savonneuse sur les joints à chaud, avec
  précaution).
- **Conclusion :**

---

## E10 : diagramme pression-volume

- **Statut :** à faire
- **Méthode :** commande `p` à chaque palier de E9 ; tracer p en fonction de V (script Python) ; calculer
  W = aire de la boucle ; P_ind = W × f.

| T tête chaude (°C) | Vitesse (tr/min) | p min (kPa) | p max (kPa) | W (J/cycle) | P_ind (W) |
|---|---|---|---|---|---|
| | | | | | |

- **Critère de réussite :** boucle fermée parcourue dans le **sens moteur** ; W ≈ 0,15 à 0,4 J par cycle ;
  p entre ≈ 80 et 130 kPa (le modèle idéal donne la limite large).
- **Conclusion :**

---

## E11 : puissance à l'arbre (frein de Prony)

- **Statut :** à faire
- **Méthode :** ficelle sur la poulie r = 20 mm, deux pesons ; serrer par paliers jusqu'au calage ; à chaque
  palier : F₁, F₂, vitesse ; `P = (F₁ − F₂) × 9,81 / 1 000 × 0,020 × ω` (forces en grammes).

| Palier | F₁ (g) | F₂ (g) | Vitesse (tr/min) | Couple (N·m) | P_arbre (W) |
|---|---|---|---|---|---|
| | | | | | |

- **Critère de réussite :** courbe puissance / vitesse tracée ; puissance maximale ≈ 0,3 à 2,3 W (estimation) ; rendement
  mécanique P_arbre / P_ind calculé.
- **Conclusion :**

---

## E12 : caractérisation de la génératrice

- **Statut :** à faire
- **Méthode :** génératrice entraînée par une perceuse (vitesse au tachymètre laser) : tension à vide à
  4 vitesses → K_e ; résistance interne au multimètre (rotor bloqué, plusieurs positions) ; courant à vide
  en moteur sous 12 V → couple de frottement `C_f = K_t × I₀`. Comparer les deux génératrices achetées.

| Génératrice | K_e (mV par tr/min) | R_i (Ω) | I₀ (mA) | C_f (mN·m) | C_f ramené au vilebrequin (× 3) |
|---|---|---|---|---|---|
| A | | | | | |
| B | | | | | |

- **Critère de réussite :** C_f ramené ≤ 30 % du couple moteur mesuré en E11 ; sinon changer de
  génératrice ou de rapport.
- **Conclusion :**

---

## E13 : puissance électrique sur flamme

- **Statut :** à faire
- **Méthode :** tête chaude stabilisée à ≈ 450 °C ; rhéostat de 100 Ω vers 5 Ω par paliers de 30 s ;
  noter tension, courant, vitesse ; s'arrêter avant le calage.

| R charge (Ω) | U (V) | I (mA) | P_élec (W) | Vitesse moteur (tr/min) |
|---|---|---|---|---|
| | | | | |

- **Critère de réussite :** courbe P_élec(R) avec un maximum ; **charge optimale** notée ; P_élec max
  ≥ 0,3 W.
- **Conclusion :**

---

## E14 : moteur au foyer solaire

- **Statut :** à faire
- **But :** **première électricité solaire sans panneau**.
- **Montage :** moteur au bout du bras, bouclier en place, eau qui circule, charge optimale de E13 + LED,
  enregistrement ; poignée de défocalisation accessible par l'arrière, housse prête.
- **Méthode :** découvrir progressivement ; lancer le moteur quand la tête chaude dépasse la température de
  démarrage de E9 ; recaler toutes les 2-3 min ; noter T, vitesse, P_élec chaque seconde (journal) ;
  **défocalisation chronométrée** à la fin : (a) rotation de la parabole hors du soleil depuis l'arrière,
  (b) housse posée par deux personnes.

| Heure | DNI (W/m²) | T tête chaude (°C) | Vitesse (tr/min) | P_élec (W) | T eau entrée / sortie (°C) |
|---|---|---|---|---|---|
| | | | | | |

- **Temps de défocalisation mesuré :** rotation …… s ; housse …… s ; alarme > 500 °C testée : oui / non.
- **Critère de réussite :** **P_élec ≥ 0,3 W** (objectif 1 W) ; tête chaude ≤ 500 °C ; défocalisation
  < 10 s.
- **Conclusion :**

---

## E15 : bilan énergétique et rendements

- **Statut :** à faire
- **Méthode :** une matinée de ciel clair : E3 (calorimètre) au début, puis le moteur au foyer pendant
  ≥ 1 h ; diagramme p-V et frein de Prony sur des périodes courtes ; débit d'eau mesuré au seau
  (3 fois) ; chaleur rejetée `Q_f = ṁ × 4 186 × ΔT` ; `Q_entrée ≈ P_arbre + Q_f`.

| Grandeur | Estimation (`calculs.md`) | Mesure | Écart |
|---|---|---|---|
| P_sol (W) | ≈ 360 | | |
| P_foyer (W) / η_opt | ≈ 210 / 58 % | | |
| Q_entrée (W) | ≈ 100 | | |
| P_ind (W) / η cycle | ≈ 1,5-3 / ≈ 2 % | | |
| P_arbre (W) / η moteur | ≈ 1,2 / ≈ 1,2 % | | |
| P_élec (W) / η génératrice | ≈ 0,65 / ≈ 55 % | | |
| η global | ≈ 0,18 % | | |
| η Carnot (T gaz estimées) | ≈ 47 % | | |
| Pompe (W) → P nette (W) | ≈ 3 → négative | | |

- **Critère de réussite :** tableau entièrement rempli, chaque écart > 30 % expliqué.
- **Conclusion :**

---

## E16 : endurance et démonstration

- **Statut :** à faire
- **Méthode :** 30 à 60 min de fonctionnement continu au soleil, recalages notés ; inspection après
  refroidissement (peinture, soudure, piston, courroie).
- **Critère de réussite :** **≥ 15 min** sans arrêt ; aucune dégradation visible ; présentation possible
  devant les enseignants.
- **Conclusion :**
