# Matériel (nomenclature détaillée)

Tous les prix sont des **estimations** (prix courants en ligne, fin 2026, hors frais de port et de
douane), convertis avec **1 USD ≈ 177,7 FDJ** (le franc de Djibouti est arrimé au dollar).
Aucun achat n'a encore été fait : les prix réels et les fournisseurs utilisés à Djibouti sont
**à compléter** au fur et à mesure (garder les factures).

## 1. Un boîtier (une salle)

| # | Pièce | Référence conseillée | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|---|---|
| 1 | Microcontrôleur | ESP32 DevKit V1 (ESP32-WROOM-32, 38 broches) | 1 | Wi-Fi 2,4 GHz, 3,3 V, ADC, horloge par NTP | Le cerveau : règles, infrarouge, page web | ≈ 6 $ (≈ 1 070 FDJ) | À commander |
| 2 | Radar de présence | **HLK-LD2410C** (Hi-Link), 24 GHz | 1 | 5 V, ≈ 80 mA ; portée ≈ 6 m ; détecte une personne **immobile** (respiration) ; sortie OUT (3,3 V) + UART + Bluetooth | Savoir si la salle est occupée | ≈ 4 $ (≈ 710 FDJ) | À commander |
| 3 | LED infrarouge 940 nm | TSAL6200 (Vishay) ou équivalent 5 mm 940 nm | 2 | 100 mA continu max (voir fiche technique) ; angle ± 17° | Envoyer les ordres au climatiseur (2 LED : une de rechange, ou deux en parallèle sur deux résistances pour une grande salle) | ≈ 0,5 $ les 2 | À commander |
| 4 | Transistor NPN | 2N2222A (ou PN2222A) | 2 | Ic max 600 mA | Un pour la LED, un pour le buzzer : une broche de l'ESP32 ne fournit pas assez de courant | ≈ 0,2 $ | À commander |
| 5 | Résistances | 100 Ω, 1 kΩ, 10 kΩ (¼ W) | 1, 2 et 1 | — | 100 Ω : courant de la LED ; 1 kΩ : base de chaque transistor ; 10 kΩ : rappel du DHT22 | ≈ 0,1 $ | À commander (ou fablab) |
| 6 | Récepteur infrarouge 38 kHz | **VS1838B** ou **TSOP38238** | 1 | 2,7–5,5 V, sortie active à l'état bas | Lire la vraie télécommande (savoir ce que fait la clim, trouver son protocole) | ≈ 0,5–1 $ | À commander |
| 7 | Capteur température / humidité | **DHT22** (AM2302), en module 3 broches | 1 | −40 à 80 °C, ± 0,5 °C ; 1 lecture toutes les 2 s au plus | Température de la salle (mode éco, alerte « la clim ne refroidit plus ») | ≈ 4 $ (≈ 710 FDJ) | À commander |
| 8 | Alimentation | Chargeur USB 5 V / 1 A minimum, **marquage CE**, + câble micro-USB (ou USB-C selon la carte) | 1 | 5 V ; le boîtier consomme ≈ 1 W (voir `calculs.md`) | Alimenter le boîtier depuis une prise murale **sans toucher au 220 V** | ≈ 4 $ (≈ 710 FDJ) | À commander |
| 9 | Plaque à souder (perfboard) 5 × 7 cm + barrettes femelles 2,54 mm | — | 1 | — | Montage définitif (l'ESP32 reste démontable) | ≈ 1 $ | À commander (ou fablab) |
| 10 | Boîtier | Imprimé en **PETG** (voir `fabrication.md`), ou boîtier électrique en plastique du commerce ≈ 100 × 68 × 50 mm | 1 | Fenêtre devant la LED IR et le récepteur ; aérations | Protéger de la poussière et des mains | ≈ 1–2 $ de filament | À fabriquer |
| 11 | Visserie, fils, gaine thermo | — | lot | — | Montage | ≈ 1 $ | Fablab (à confirmer) |
| 12 | *(Étape 8 du plan)* Bouton-poussoir 12 mm + buzzer actif 5 V + LED verte | — | 1 de chaque | — | **Préavis** avant l'arrêt programmé et bouton **« prolonger »** dans la salle | ≈ 1 $ | À commander |

**Coût estimé d'un boîtier : ≈ 22 à 25 $, soit ≈ 3 900 à 4 400 FDJ** (estimation, hors port).

## 2. Pour la phase de mise au point (une seule fois)

| Pièce | Rôle | Prix estimé | Statut |
|---|---|---|---|
| Plaque d'essai (breadboard) 830 points + fils Dupont | Prototypes des étapes 1 à 5 | ≈ 4 $ | À commander (ou fablab) |
| **Compteur d'énergie sur prise** (wattmètre enfichable, 230 V / 16 A) **ou** pince ampèremétrique AC | Mesurer la **vraie puissance** de la clim de la salle d'essai (`PUISSANCE_CLIM_W`) — sans ouvrir aucun câble. Une pince ne peut se refermer que sur **un seul conducteur** : uniquement si un électricien de l'université la pose dans le tableau. | ≈ 10–25 $ | À commander / à emprunter |
| Thermomètre de référence | Vérifier le DHT22 (essai T7) | ≈ 5 $ ou emprunt | À compléter |
| Câble USB de données | Téléverser le programme | — | Fablab (à confirmer) |

Un climatiseur de salle de classe est souvent sur une **prise dédiée** ou **raccordé directement au
tableau** : dans ce cas, le wattmètre enfichable ne peut pas servir et la mesure doit être faite par
le **service technique** de l'université. **À compléter** après visite de la salle d'essai.

## 3. Outillage

Fer à souder et étain, multimètre, pince coupante, tournevis, imprimante 3D (PETG) si disponible,
ordinateur avec Arduino IDE ou arduino-cli, téléphone pour le tableau de bord et l'application
**HLKRadarTool** (réglage du radar par Bluetooth). Disponibilité au fablab : **à compléter**.

## 4. Budget

| Poste | Estimation |
|---|---|
| 1 boîtier prototype + plaque d'essai | ≈ 30 $ (≈ 5 300 FDJ) |
| 2 boîtiers pour les deux salles pilotes | ≈ 50 $ (≈ 8 900 FDJ) |
| Wattmètre / pince | ≈ 10–25 $ |
| **Total estimé du projet** | **≈ 90 à 105 $ (≈ 16 000 à 18 700 FDJ)** |
| Budget réel | **À compléter** (factures) |

Qui paie : **à compléter** (le dossier de présentation indique que la promotion finance ses projets).

## 5. Matériel refusé (et pourquoi)

| Option | Pourquoi on ne la prend pas |
|---|---|
| **Relais ou contacteur sur le 220 V** de la clim | Travail sur le secteur (danger, et interdit sans électricien habilité) ; courant d'appel du compresseur qui use les contacts ; une coupure brutale peut abîmer la clim ; on ne peut plus régler la température. Le dossier promet « **sans intervention sur le circuit 220 V** ». |
| **Détecteur PIR** (HC-SR501) | Ne voit que les **mouvements** : des étudiants assis qui écrivent ou un examen silencieux seraient pris pour une salle vide, et la clim s'éteindrait pendant le cours. |
| Caméra + reconnaissance de personnes | Plus cher, plus lourd à programmer, et surtout **images de personnes** : problème de vie privée et d'autorisation. Le radar ne voit aucun visage. |
| Capteur de CO₂ (seul) pour détecter la présence | Réagit lentement (dizaines de minutes) et dépend de l'aération. Peut être un **ajout** plus tard (qualité de l'air), pas un détecteur de présence. |
| Prise « intelligente » Wi-Fi qui coupe la clim | Même défaut que le relais (coupure brutale du compresseur), et la plupart des clims de salle ne sont pas sur une prise 16 A standard. |
| **DHT11** | Précision ± 2 °C et pas de valeurs au-dessus de 50 °C : trop juste pour Djibouti. |
| Alimentation par **pile ou batterie** | Le radar consomme en permanence (≈ 0,4 W) : une pile serait vide en quelques jours. Le chargeur USB sur prise est plus sûr et sans entretien. |
| PLA pour le boîtier | Ramollit vers 55–60 °C : un boîtier près d'une fenêtre ou dans une salle fermée l'été à Djibouti peut dépasser cette température. **PETG** retenu. |
