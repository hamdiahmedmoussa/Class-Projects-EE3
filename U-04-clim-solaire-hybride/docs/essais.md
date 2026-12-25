# Fiches d'essais (U-04)

Le protocole est **écrit avant les essais** (demande du dossier de présentation). Remplir une fiche par
essai : date, heure, météo (air extérieur, ciel, poussière), montage, mesures, ce qui a marché, ce qui
n'a pas marché. Ajouter une photo ou une vidéo dans `docs/photos/` et le fichier CSV du journal quand il
existe. **Aucun essai n'a encore été fait** (19/12/2026). Statut de toutes les fiches : **à faire**.

Règles pour tous les essais :

- Un encadrant présent pour toute première mise sous tension de la partie 230 V et pour tout essai de la
  phase 3.
- On compare toujours à des **journées de référence** (E4, R1) en divisant par les **degrés-heures**
  (voir `calculs.md`, section 5).
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation : chercher pourquoi avant de continuer.

---

## E0 : simulation Wokwi

- **Statut :** à faire

- **But :** vérifier la logique avant d'avoir le matériel.
- **Montage :** un ESP32 seul (réel ou Wokwi) avec `firmware/clim_maquette/` et `MODE_SIMULATION true` : maquette
  imaginaire, horloge accélérée (1 h = 1 min), aucune sortie commandée. Touches : `n` nuages, `d` capteur débranché,
  `r` relais collé, `+` vitesse.
- **Méthode :** dérouler une journée : lever du soleil, plein soleil, nuage de 20 min, fin du soleil,
  soirée, glace épuisée (bac > 10 °C), capteur de la pièce débranché, batterie « vide ».
- **Critère de réussite :** chaque transition de la machine à états se produit au bon moment ; jamais
  deux démarrages du compresseur à moins de 5 min (simulées) ; jamais de compresseur en marche avec le
  réseau en charge de glace ; mode DEFAUT si un capteur manque.

| Scénario | Mode attendu | Mode obtenu | OK ? |
|---|---|---|---|
| 8 h, soleil | CHARGE_SOLAIRE | | |
| 12 h-15 h, soleil fort | PRE_REFROIDISSEMENT | | |
| Nuage de 20 min | Reste en charge (temporisation), pas de court-cycle | | |
| 16 h, soleil faible | RESTITUTION | | |
| Pièce > 28 °C et bac > 10 °C | APPOINT_RESEAU | | |
| 21 h | NUIT | | |
| Capteur de la pièce absent | DEFAUT | | |

- **Conclusion :**

## E1 : étalonnage des mesures

- **Statut :** à faire

- **But :** connaître la précision de chaque capteur (exigence X9).
- **Méthode :**
  1. INA226 n°1, 2, 3 : faire passer 0,5 A, 2 A, 5 A, 10 A (charge résistive ou lampes) ; comparer au
     multimètre en série (calibre 10 A) et à la tension mesurée au multimètre.
  2. PZEM-004T : une charge 230 V connue (bouilloire ≈ 2 kW pendant 10 min, ampoule, alimentation à
     vide) branchée à travers une prise wattmètre du commerce ; comparer puissance et kWh.
  3. Températures : toutes les sondes DS18B20 et les SHT31 (dans un sachet étanche) dans un même bain
     d'eau, à 3 températures (eau + glace ≈ 0 °C, eau du robinet, eau tiède ≈ 40 °C), avec un
     thermomètre de référence. Noter le décalage de chaque capteur.
  4. Vérifier la liaison PZEM ↔ ESP32 (côté TTL alimenté en 5 V, TX du PZEM vers l'ESP32 par pont diviseur ou adaptateur de niveau).
- **Critère de réussite :** DC ± 3 % ; réseau ± 2 % ; températures ± 0,3 °C après correction ; écart
  entre DS18B20 ≤ 0,1 °C après correction.

| Capteur | Point 1 | Point 2 | Point 3 | Écart max | Correction retenue |
|---|---|---|---|---|---|
| INA226 n°1 (solaire) | | | | | |
| INA226 n°2 (réseau) | | | | | |
| INA226 n°3 (charges) | | | | | |
| PZEM-004T | | | | | |
| SHT31 pièce | | | | | |
| SHT31 extérieur | | | | | |
| DS18B20 bac / aller / retour / batterie / boîtier | | | | | |

- **Conclusion :**

## E2 : glacière à compresseur seule

- **Statut :** à faire

- **But :** connaître la vraie puissance de la glacière, sa capacité à faire de la glace et vérifier
  qu'elle redémarre seule.
- **Montage :** glacière alimentée par le bus 12 V (ou une alimentation de labo), bac rempli (liquide +
  bouteilles), sonde « bac », INA226 n°3, à l'ombre, air extérieur noté.
- **Méthode :**
  1. Bac à température ambiante, glacière en marche : enregistrer pendant 24 h puissance et température
     du bac.
  2. Noter le temps pour atteindre 0 °C, la durée du palier de fusion (≈ 0 à −2 °C), puis −4 °C.
  3. Couper l'alimentation 10 s puis la rétablir : la glacière repart-elle seule ? Après combien de
     temps ?
  4. Glacière arrêtée, bac à −4 °C : mesurer la vitesse de réchauffement pendant 3 h → UA de la
     glacière (UA = m·c·dT/dt / (T_air − T_bac)).
  5. Tester la protection basse tension (alimentation de labo descendue lentement).
- **Estimation du COP :** froid produit pendant une période (m·c·ΔT du liquide + chaleur latente des
  bouteilles + pertes UA·ΔT·t) divisé par l'énergie électrique de la même période.
- **Critère de réussite :** redémarrage automatique ; bac à −4 °C en moins de 8 h avec les bouteilles
  gelées ; puissance, COP estimé (attendu ≈ 1,2 à 1,5) et UA (attendu ≈ 0,35 W/K) notés.

| Grandeur | Estimation | Mesure |
|---|---|---|
| Puissance compresseur en marche | 40-60 W | |
| Temps ambiante → 0 °C | — | |
| Temps jusqu'à −4 °C (bouteilles gelées) | ≤ 8 h | |
| UA de la glacière | ≈ 0,35 W/K | |
| COP estimé | 1,2-1,5 | |
| Redémarrage seul après coupure | oui | oui / non, délai : |

- **Conclusion :**

## E3 : pièce maquette (UA et constante de temps)

- **Statut :** à faire

- **But :** mesurer le coefficient de déperdition de la pièce maquette.
- **Montage :** pièce maquette fermée, sans boucle d'eau, résistance réglée à une puissance connue
  (par ex. 10 W mesurés), SHT31 intérieur et extérieur.
- **Méthode :**
  1. Chauffer jusqu'au régime établi (température stable à ± 0,2 °C pendant 1 h, plusieurs heures),
     de préférence la nuit ou dans un local à température stable.
  2. UA = P / (T_int − T_ext).
  3. Couper la résistance et enregistrer le refroidissement : la constante de temps τ est le temps pour
     faire 63 % du chemin vers la température extérieure.
- **Critère de réussite :** UA mesuré et noté (attendu ≈ 1,2 W/K ± 30 %) ; τ noté (attendu ≈ 3 h avec
  3 L d'eau). Si UA > 1,6 W/K : chercher les fuites d'air (joints, passages) et les reboucher.

| P (W) | T_int (°C) | T_ext (°C) | UA (W/K) | τ (h) |
|---|---|---|---|---|
| | | | | |

- **Conclusion :**

## E4 : journées de référence (réseau seul)

- **Statut :** à faire

- **But :** savoir ce que consomme une « clim classique » maquette, pour mesurer les économies.
- **Montage :** disjoncteur DC des panneaux **ouvert**, puis coupe-batterie **ouvert** (toutes les
  charges sur l'alimentation réseau par la diode), mode REFERENCE : thermostat 25 °C de 9 h à 21 h, bac
  maintenu vers +5 °C (pas de glace), charge simulée 5 W.
- **Méthode :** au moins 3 journées complètes, enregistrement automatique.
- **Critère de réussite :** 3 journées complètes sans trou dans le journal ; pièce à 25 ± 1 °C de 9 h à
  21 h.

| Date | T_ext max (°C) | Degrés-heures (°C·h) | kWh achetés (PZEM) | kWh/°C·h | Temps hors 24-27 °C |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |

- **Estimation :** ≈ 0,38 kWh achetés par jour.
- **Conclusion :**

## E5 : charge de glace au solaire

- **Statut :** à faire

- **But :** vérifier qu'une journée de soleil fabrique assez de glace (exigence X5) sans le réseau.
- **Montage :** système complet en mode CHARGE_SOLAIRE, **réseau interdit** (relais ouvert), bouteilles
  pesées pleines au départ.
- **Méthode :** de 8 h à 16 h ; à 16 h, sortir rapidement les bouteilles, les ouvrir, vider l'eau non
  gelée, peser l'eau liquide (masse de glace = masse d'eau au départ − eau liquide), remettre aussitôt
  (ou le faire sur une journée dédiée).
- **Critère de réussite :** ≥ 1,5 kg de glace ; énergie du réseau pendant la charge = 0 Wh (INA226 n°2
  et PZEM).

| Date | Énergie solaire (Wh) | Énergie réseau (Wh) | Bac à 16 h (°C) | Glace formée (kg) |
|---|---|---|---|---|
| | | | | |

- **Conclusion :**

## E6 : restitution du soir

- **Statut :** à faire

- **But :** vérifier que la glace tient la pièce au frais le soir (exigence X6).
- **Montage :** après une charge E5, compresseur **interdit** à partir de 18 h, mode RESTITUTION,
  consigne 26 °C, charge simulée 5 W.
- **Méthode :** enregistrer T pièce, T bac, aller/retour, de 18 h jusqu'à ce que la pièce dépasse 27 °C.
- **Critère de réussite :** pièce ≤ 27 °C pendant au moins 3 h (estimation : ≈ 5 h si le compresseur s'est arrêté à 18 h ; ≈ 1,1 fois le besoin seulement s'il s'arrête dès 16 h, voir `calculs.md`).

| Date | T_ext moyenne 18-21 h | Durée pièce ≤ 27 °C | T bac au début / à la fin |
|---|---|---|---|
| | | | |

- **Conclusion :**

## E7 : priorité solaire et bascule vers le réseau

- **Statut :** à faire

- **But :** vérifier que le réseau ne sert qu'en appoint et qu'il prend le relais sans coupure
  (exigences X1, X2).
- **Montage :** chaîne d'énergie complète, d'abord avec une charge résistive (lampe 12 V 21 W), puis
  avec la glacière.
- **Méthode :**
  1. Batterie chargée, soleil : vérifier que le réseau ne fournit rien (INA226 n°2 ≈ 0 A).
  2. Couvrir les panneaux, laisser la batterie se vider sous charge : noter la tension du bus quand le
     réseau prend le relais. L'ESP32 ne doit pas redémarrer (compteur de démarrages en mémoire).
  3. Découvrir les panneaux : le réseau doit cesser de fournir quand la batterie remonte.
  4. Relais « réseau interdit » ouvert + batterie basse : vérifier que le programme arrête d'abord le
     compresseur (délestage) puis autorise le réseau.
  5. ESP32 débranché : vérifier que le réseau reste disponible (relais NF).
- **Critère de réussite :** aucune coupure du bus (tension jamais sous 11,5 V), aucun redémarrage de
  l'ESP32, réseau à 0 W dès que le solaire suffit.

| Mesure | Valeur |
|---|---|
| Tension du bus à la prise de relais par le réseau | |
| Tension minimale vue pendant la bascule | |
| Redémarrage de l'ESP32 | oui / non |
| Réglage final de l'alimentation (V) | |

- **Conclusion :**

## E8 : journée complète automatique

- **Statut :** à faire

- **But :** vérifier toutes les exigences ensemble (X3, X4, X7, X8).
- **Montage :** système complet, mode automatique, charge simulée 5 W, aucune intervention.
- **Méthode :** au moins 3 journées de soleil, comparées aux journées de référence E4 en kWh par
  degré-heure. Vérifier aussi l'état de charge de la batterie au début et à la fin de chaque journée.
- **Critère de réussite :** pièce entre 24 et 27 °C au moins 90 % du temps de 10 h à 21 h ; 23 ± 0,5 °C
  de 12 h à 15 h ; part solaire ≥ 80 % ; kWh achetés réduits d'au moins 70 % par degré-heure.

| Date | DH (°C·h) | E charges (Wh) | E réseau DC (Wh) | Part solaire | kWh achetés | Réduction / E4 | Temps dans 24-27 °C |
|---|---|---|---|---|---|---|---|
| | | | | | | | |
| | | | | | | | |
| | | | | | | | |

- **Estimation :** E charges ≈ 480 Wh ; part solaire ≥ 90 % par beau temps.
- **Conclusion :**

## E9 : endurance (7 jours)

- **Statut :** à faire

- **But :** vérifier que le système tient une semaine sans intervention (exigence X11).
- **Méthode :** 7 jours en automatique ; contrôle visuel chaque jour sans rien toucher (fuites, bruits,
  condensats, poussière sur les panneaux).
- **Critère de réussite :** aucune panne, aucun trou dans le journal, aucune fuite, 7 bilans du jour
  complets.
- **Observations jour par jour :**
- **Conclusion :**

## E10 : chaleur et sécurité

- **Statut :** à faire

- **But :** vérifier que rien ne chauffe trop au soleil de Djibouti (exigence X11).
- **Méthode :** pendant E8 ou E9, relever les températures du boîtier (DS18B20), de la batterie
  (DS18B20), de la diode et de la résistance (thermomètre infrarouge ou sonde), à 13 h-15 h.
- **Critère de réussite :** boîtier ≤ 60 °C ; batterie ≤ 45 °C pendant la charge ; diode ≤ 100 °C ;
  fusible thermique de la résistance jamais déclenché.

| Date / heure | T_ext | Boîtier | Batterie | Diode | Résistance |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

---

# Essais de la pièce réelle (phase 3, avec un partenaire)

Préalable : pièce choisie, accord écrit du partenaire, climatiseur posé par un **frigoriste qualifié**,
installation électrique par un **électricien qualifié**, encadrant présent.

## R1 : référence (7 jours)

- **Statut :** à faire (phase 3)

- **Méthode :** clim sur le réseau seul (inverseur sur « réseau direct »), consigne habituelle de
  l'occupant, PZEM sur la ligne de la clim, SHT31 dans la pièce et dehors.
- **Critère de réussite :** 7 jours complets ; kWh/jour, kWh par degré-heure et températures notés.
  C'est cette mesure qui fixe la valeur visée de part solaire (X13).

| Jour | DH (°C·h) | kWh clim | kWh/°C·h | T pièce moyenne en occupation |
|---|---|---|---|---|
| | | | | |

## R2 : commande infrarouge

- **Statut :** à faire (phase 3)

- **Méthode :** lire les trames de la télécommande avec le récepteur IR ; envoyer 20 consignes
  différentes depuis l'ESP32 (température, mode, ventilation) ; vérifier sur l'écran de la clim.
- **Critère de réussite :** 20 commandes sur 20 reçues ; protocole de la marque identifié dans
  IRremoteESP8266.

## R3 : onduleur hybride, priorité solaire

- **Statut :** à faire (phase 3)

- **Méthode :** 3 jours, PZEM sur la clim et sur l'arrivée réseau de l'onduleur ; noter le mode de
  l'onduleur (priorité solaire), la consommation à vide de l'onduleur (clim arrêtée, la nuit).
- **Critère de réussite :** réseau ≈ 0 W quand le solaire suffit ; aucune coupure de la clim pendant les
  passages nuageux ; consommation à vide mesurée.

## R4 : pré-refroidissement

- **Statut :** à faire (phase 3)

- **Méthode :** consigne 23 °C de 12 h à 15 h quand le solaire suffit, puis consigne habituelle ;
  comparer l'heure de reprise du compresseur et l'énergie du soir à des jours sans pré-refroidissement.
- **Critère de réussite :** énergie du soir (17 h-21 h) réduite, confort respecté (avis de l'occupant
  noté).

## R5 : bilan sur 30 jours

- **Statut :** à faire (phase 3)

- **Méthode :** 30 jours en automatique ; comparaison avec R1 en kWh par degré-heure.
- **Critère de réussite :** part solaire, kWh achetés, économie en FDJ et confort publiés dans le
  rapport (rubrique 16).

| Grandeur | Estimation | Mesure |
|---|---|---|
| kWh clim / jour | ≈ 7 | |
| Part solaire | ≈ 50-70 % | |
| kWh achetés / jour | ≈ 2-3,5 | |
| Économie | ≈ 46 200 FDJ/an | |
| Consommation à vide de l'onduleur | 30-60 W (fiche) | |
