# Fiches d'essais (U-07)

Le protocole est **écrit avant les essais** (demande du dossier de présentation). Remplir une fiche par
essai : date, heure, air ambiant, ciel (soleil, nuages, poussière), montage, mesures, ce qui a marché,
ce qui n'a pas marché. Ajouter une photo ou une vidéo dans `docs/photos/` et le fichier CSV du journal
quand il existe. **Aucun essai n'a encore été fait** (19/12/2026) : toutes les fiches ci-dessous sont à l'état « À faire » et les tableaux sont vides.

Règles pour tous les essais :

- **Aucun vrai vaccin** : flacons témoins uniquement.
- Le circuit frigorifique n'est touché que par le frigoriste (E5).
- Les deux mesures promises par le dossier : **heures entre 2 et 8 °C sans soleil** et **énergie
  consommée par jour**. Toujours noter la température ambiante moyenne, pour pouvoir ramener les
  résultats à 35 °C et 43 °C (voir `calculs.md`).
- **Sécurité** : lire la rubrique 13 du README avant chaque essai ; un encadrant présent pour E5, E6,
  E7 (en particulier le pontage du thermostat) et la première mise en route ; panneau couvert ou
  sectionneur ouvert avant toute intervention électrique.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation : chercher pourquoi avant de continuer.

---

## E0 : simulation Wokwi

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier la logique du programme avant d'avoir le matériel.
- **Montage :** un ESP32 seul (réel ou Wokwi) avec `firmware/frigo_vaccins/` et `MODE_SIMULATION true`, horloge accélérée
  (1 h = 1 min). Touches : `s` plus de soleil, `d` sonde LIMITE débranchée, `g` produit à 1,5 °C, `o` couvercle ouvert, `a` couper
  le son. Les seuils sont déjà vérifiés par le compilateur ; le sommeil de la nuit ne se teste qu'avec le vrai montage (E12).
- **Méthode :** dérouler les scénarios du tableau.
- **Critère de réussite :** toutes les décisions conformes ; jamais deux autorisations du compresseur
  à moins de 5 min (simulées) ; alarme GEL en ≤ 5 min simulées.

| Scénario | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Matin, soleil, glace absente, produit à 5 °C | Compresseur autorisé | | |
| `LIMITE` descend à −1 °C | Compresseur interdit ; relancé seulement au-dessus de +1 °C | | |
| `FOND` à 2 °C | Compresseur interdit + alarme | | |
| Produit à 2,8 °C | Compresseur interdit | | |
| Produit à 1,5 °C pendant 5 min | Alarme GEL | | |
| Produit à 8,5 °C pendant 30 min | Alarme CHAUD | | |
| Sonde `LIMITE` débranchée | Défaut capteur, compresseur interdit | | |
| Plus de puissance panneau (nuit) | Passage en régime nuit, réveil toutes les 5 min, journal sans trou | | |
| Bouton appuyé pendant une alarme | Alarme acquittée (buzzer coupé, événement gardé au journal) | | |

- **Conclusion :**

## E1 : étalonnage des mesures

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** connaître la précision de chaque capteur (exigence X9 : ± 0,3 °C au compartiment).
- **Méthode :**
  1. Toutes les sondes (TMP117 dans un sachet étanche) dans un même bain bien mélangé, à 3 points :
     **eau + glace pilée** (0,0 °C, point de référence le plus sûr), eau à ≈ 8 °C, eau à ≈ 25 °C.
     Thermomètre de référence au même endroit. Attendre 10 min de stabilité à chaque point.
  2. INA228 : charge résistive à 1 A, 3 A, 5 A sur une alimentation ; comparer au multimètre en série
     (courant) et en parallèle (tension) ; comparer l'énergie comptée sur 1 h à P × t.
- **Critère de réussite :** écart ≤ 0,3 °C après correction pour toutes les sondes du compartiment,
  ≤ 0,5 °C pour les autres ; énergie ± 3 %.

| Capteur | 0 °C | ≈ 8 °C | ≈ 25 °C | Écart max | Correction retenue |
|---|---|---|---|---|---|
| TMP117 haut (0x48) | | | | | |
| TMP117 bas (0x49) | | | | | |
| DS18B20 PRODUIT | | | | | |
| DS18B20 LIMITE | | | | | |
| DS18B20 FOND | | | | | |
| DS18B20 HAUT | | | | | |
| DS18B20 COFFRE | | | | | |
| DS18B20 EXT | | | | | |
| DS18B20 BOITIER | | | | | |
| INA228 (1 A / 3 A / 5 A) | | | | | |

- **Conclusion :**

## E2 : caisson seul (coefficient UA)

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** mesurer la fuite de chaleur réelle du caisson (estimation UA ≈ 0,68 W/K).
- **Montage :** caisson vide fermé, résistance 10 Ω 50 W sur un petit dissipateur posée au centre,
  alimentée en 12 V (≈ 14 W, mesurer U et I), petit ventilateur intérieur pour mélanger l'air,
  sondes `COFFRE` (intérieur) et `EXT`.
- **Méthode :** chauffer jusqu'au **régime établi** (température intérieure stable à ± 0,2 °C pendant
  2 h, compter ≈ 12-24 h). UA = P / (T_int − T_ext). Puis couper le chauffage et enregistrer le
  refroidissement (constante de temps).
- **Critère de réussite :** UA ≤ 0,9 W/K. Si UA > 0,9 W/K : chercher les fuites (joint du couvercle,
  passages) avant de continuer.

| P (W) | T_int (°C) | T_ext (°C) | UA (W/K) | Remarques |
|---|---|---|---|---|
| | | | | |

- **Conclusion :**

## E3 : l'eau à 4 °C (sans compresseur)

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier le principe physique et la température du compartiment avant d'acheter le
  circuit frigorifique.
- **Montage :** bain rempli, compartiment en place avec flacons témoins ; ≈ 10-15 kg de glace faite
  dans un congélateur (bouteilles PET ou sachets bien fermés) placés dans la zone de glace, le long des
  parois, **jamais contre le compartiment**. Toutes les sondes enregistrent toutes les 5 min.
- **Méthode :** 48 h d'enregistrement couvercle fermé (une ouverture rapide par jour pour vérifier la
  glace). Noter le profil de température : `HAUT`, `LIMITE`, `FOND`, compartiment haut et bas, flacon.
- **Critère de réussite :** `FOND` entre 3,5 et 4,5 °C tant qu'il reste de la glace ; compartiment
  (flacon) entre 3 et 7 °C ; écart haut/bas du compartiment noté.
- **Si le compartiment est trop froid** (< 3 °C) : agrandir le manchon isolant ; **trop chaud**
  (> 7 °C) : réduire le manchon, vérifier le joint du couvercle, essayer le ventilateur intérieur.

| Heure | HAUT | LIMITE | FOND | Comp. haut | Comp. bas | Flacon | EXT | Glace restante (vue) |
|---|---|---|---|---|---|---|---|---|
| | | | | | | | | |

- **Conclusion :**

## E4 : autonomie passive (sans compresseur)

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** mesurer les **heures entre 2 et 8 °C** avec une masse de glace connue, et en déduire le
  froid réellement stocké. C'est la validation du dimensionnement de la glace.
- **Montage :** comme E3, glace **pesée** (≈ 14 kg, sortie du congélateur à une température notée).
- **Méthode :** enregistrer jusqu'à ce que le flacon dépasse 8 °C. Ne pas ouvrir (sauf ouvertures
  programmées, notées). Calculer : froid stocké réel ≈ UA (E2) × Σ(T_ext − T_int) × durée.
- **Critère de réussite :** durée mesurée ≥ 24 h ; écart avec l'estimation (ramenée à la température
  ambiante réelle) expliqué.

| Glace (kg) | T_ext moyenne | Début (date, heure) | Flacon > 8 °C (date, heure) | Heures entre 2 et 8 °C | Estimation pour cette T_ext |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

## E5 : circuit frigorifique (fiche du frigoriste)

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** garder la trace du travail du professionnel et vérifier le premier fonctionnement.
- **À remplir par le frigoriste :** nom de l'entreprise (pas de nom de personne dans ce dépôt public :
  **chez le coordinateur**), fluide, masse chargée, pression d'essai d'étanchéité et durée, niveau de
  vide atteint, longueur du capillaire / réglage du détendeur, pressions en marche.
- **Méthode équipe :** marche sur une **alimentation de laboratoire** 24 V (≥ 6 A, prise avec terre, loin
  de l'eau) ou le panneau en plein soleil pendant 2 h, bain plein ; mesurer puissance, températures, et observer la glace qui se
  forme autour du serpentin.
- **Critère de réussite :** aucune fuite ; glace visible sur tout le serpentin ; puissance électrique
  dans la plage attendue (≈ 60-130 W) ; aucun bruit ni vibration anormale.

| Grandeur | Valeur |
|---|---|
| Fluide / masse | |
| Essai d'étanchéité | |
| Vide atteint | |
| Puissance électrique en marche | |
| Température du serpentin (au toucher interdit : sonde) | |
| Glace formée en 2 h (jauge) | |

- **Conclusion :**

## E6 : entraînement direct sur le panneau

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier le fonctionnement **sans batterie** et mesurer l'**énergie consommée par jour**.
- **Méthode :** 3 journées de soleil, réglage normal ; noter l'heure du premier démarrage et du dernier
  arrêt, le nombre de démarrages, la puissance (INA228), la jauge de glace à 8 h et à 17 h.
- **Calculs :** glace formée = montée du niveau / 0,47 mm par kg ; froid produit ≈ glace × 92,8 Wh/kg
  + fuite du jour ; COP ≈ froid produit / énergie électrique.
- **Critère de réussite :** démarrage seul le matin, sans batterie ; énergie/jour mesurée ; glace/jour
  ≥ fuite du jour (le stock ne diminue pas un jour de soleil).

| Jour | T_ext moy. | 1er démarrage | Dernier arrêt | Nb démarrages | Énergie (Wh) | Jauge 8 h → 17 h (mm) | Glace (kg) | COP estimé |
|---|---|---|---|---|---|---|---|---|
| | | | | | | | | |

- **Conclusion :**

## E7 : sécurités

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier que **rien ne peut geler les vaccins** et que les alarmes fonctionnent (X2, X8).
- **Méthode :**
  1. Refroidir la sonde `LIMITE` (et le bulbe) avec un verre d'eau + glace + sel : le compresseur doit
     être interdit par l'ESP32 **et** par le thermostat mécanique (tester chacun seul : ESP32 débranché
     puis thermostat ponté **temporairement**, avec un encadrant : pont court, repéré par une étiquette
     rouge, ≤ 10 min, **seulement avec des flacons témoins**, retiré aussitôt et noté dans la fiche).
  2. ESP32 débranché en plein soleil : le compresseur tourne et s'arrête par le thermostat mécanique.
  3. Débrancher une sonde : défaut capteur, compresseur interdit.
  4. Flacon « produit » mis dans un bain à 1 °C : alarme GEL en ≤ 5 min ; puis à 9 °C : alarme CHAUD
     en ≤ 30 min.
  5. Couvercle ouvert 3 min : bip.
- **Critère de réussite :** toutes les réactions conformes ; temps mesurés notés.

| Test | Réaction attendue | Temps mesuré | OK ? |
|---|---|---|---|
| Limite de glace (ESP32) | | | |
| Limite de glace (thermostat seul) | | | |
| ESP32 débranché | | | |
| Sonde débranchée | | | |
| Alarme GEL | | | |
| Alarme CHAUD | | | |
| Couvercle ouvert | | | |

- **Conclusion :**

## E8 : 7 jours automatiques

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** prouver le fonctionnement normal (X1, X2, X5, X7).
- **Méthode :** 7 jours sans intervention, 4 ouvertures de 30 s par jour (heures notées), journal
  complet.
- **Critère de réussite :** flacon entre 2 et 8 °C **100 % du temps** ; aucun trou > 15 min dans le
  journal ; énergie moyenne par jour publiée.

| Jour | T_ext moy. | T flacon min / max | Minutes hors plage | Énergie (Wh) | Jauge à 17 h (mm) |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

## E9 : autonomie sans soleil et recharge

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** mesurer l'**autonomie réelle** (X3) et le temps de recharge (X6).
- **Méthode :** après au moins 2 jours de plein soleil (jauge au maximum), **couvrir le panneau ou
  ouvrir le sectionneur** à 16 h. Enregistrer jusqu'à ce que le flacon atteigne 8 °C (arrêter l'essai
  à ce moment ; ne pas laisser monter plus haut). Puis rétablir le panneau et compter les jours jusqu'à
  jauge pleine.
- **Critère de réussite :** ≥ 24 h entre 2 et 8 °C (objectif 48 h) ; recharge en ≤ 3 jours de soleil.

| Début | T_ext moy. | Jauge au début | Flacon > 8 °C | Heures | Ramené à 35 °C | Jours de recharge |
|---|---|---|---|---|---|---|
| | | | | | | |

- **Conclusion :**

## E10 : utilisation (ouvertures et produits chauds)

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier le comportement en usage réel.
- **Méthode :** (a) 10 ouvertures de 30 s espacées de 10 min ; (b) ajout de 1 kg de flacons témoins à
  25 °C.
- **Critère de réussite :** retour du flacon sous 8 °C en ≤ 2 h ; jamais < 2 °C.

- **Conclusion :**

## E11 : saison chaude

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier les exigences dans les conditions les plus dures (X11).
- **Méthode :** répéter E8 et E9 entre mai et septembre, air ambiant ≥ 38 °C ; noter aussi la
  température du boîtier électronique et du compartiment technique.
- **Critère de réussite :** mêmes critères qu'E8 et E9 ; boîtier ≤ 60 °C.

- **Conclusion :**

## E12 : surveillance sur la cellule

- **Statut : À faire** (aucune mesure, aucun résultat).

- **But :** vérifier que l'enregistrement continue la nuit et pendant 3 jours sans soleil (X7).
- **Méthode :** cellule chargée, panneau débranché, 72 h en régime nuit ; mesurer le courant moyen
  (multimètre en série, ou tension de la cellule au début et à la fin).
- **Critère de réussite :** aucun trou > 15 min dans le journal ; cellule > 3,0 V à la fin.

| Durée | Tension début | Tension fin | Courant moyen | Trous dans le journal |
|---|---|---|---|---|
| | | | | |

- **Conclusion :**
