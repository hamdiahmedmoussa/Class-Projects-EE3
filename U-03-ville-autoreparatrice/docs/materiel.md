# Matériel de la ville qui se répare seule (U-03)

- **Tous les prix sont des estimations** (prix courants de vente en ligne, fin 2026), en dollars US ;
  1 USD ≈ 177,7 FDJ (franc arrimé au dollar). Frais de port et de douane non comptés.
- Les fournisseurs à Djibouti et les prix réellement payés sont **à compléter** à la commande et à la
  réception (colonne « Prix payé »).
- Statut de chaque ligne : **À commander** tant que l'équipe n'a pas confirmé ce qui existe déjà au fablab
  ou à l'université (liste du matériel disponible : à compléter).

## 1. Électronique de commande

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Prix payé | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32 DevKit V1 (module ESP32-WROOM-32) | 3 + 1 de rechange | Wi-Fi, 2 cœurs 240 MHz, I²C, GPIO 3,3 V, −40 à 85 °C | Automates A, B, C (et laboratoire `labo-ot`) | ≈ 6-8 pièce, ≈ 24-32 | à compléter | À commander |
| Capteur courant / tension | Module INA219 (shunt R100 = 0,1 Ω) | 6 + 1 | ± 3,2 A, 0,1 mA de résolution, bus 0-26 V, I²C (adresses 0x40-0x4F par A0/A1) | Mesure à chaque organe K1-K5 ; K3 en a un de chaque côté (6 en tout) ; 1 de rechange | ≈ 2-3 pièce, ≈ 14-21 | à compléter | À commander |
| Module relais | 1 canal, 5 V, relais SRD-05VDC-SL-C, **avec optocoupleur** | 6 + 1 | Contact 10 A / 30 V continu, fermeture ≤ 10 ms, ouverture ≤ 5 ms | Organes K1 à K5 (+1 pour essais) | ≈ 1,5-2 pièce, ≈ 9-14 | à compléter | À commander |
| Analyseur logique | Clone USB « 24 MHz 8 voies » (compatible PulseView / sigrok) | 1 | 8 voies, 24 Méch/s | Mesure **indépendante** des temps de coupure et de rétablissement | ≈ 8-12 | à compléter | À commander |
| Résistances 10 kΩ et 3,3 kΩ | 1/4 W | 6 + 6 | Ponts diviseurs 12 V → ≈ 3 V | Entrées de l'analyseur logique | ≈ 1 | à compléter | À commander |
| LED 5 mm + résistances 220 Ω | — | 3 + 3 | — | Automate du laboratoire (étape 1) | ≈ 1 | à compléter | Kit ESP32 ou fablab : à confirmer |
| Plaque à trous, connecteurs Dupont, barrettes | — | — | — | Montage des cartes | ≈ 5 | à compléter | À commander |

## 2. Puissance et protection

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Prix payé | Statut |
|---|---|---|---|---|---|---|---|
| Alimentation 12 V | Bloc fermé 12 V / 5 A (60 W), certifié CE, protection contre les courts-circuits | 1 | Entrée 230 V, sortie 12 V régulée | Postes sources A et B | ≈ 10-15 | à compléter | À commander |
| Convertisseur 12 V → 5 V | Module LM2596 (ou MP1584) réglable, 3 A | 1 + 1 | Rendement ≈ 85 % | Bobines des relais + ESP32 | ≈ 2-4 | à compléter | À commander |
| Porte-fusibles 5 × 20 mm | Pour châssis ou pour fil | 3 | — | F1 (poste A), F2 (poste B), F3 (5 V) | ≈ 2-3 | à compléter | À commander |
| Fusibles temporisés | 1,25 A T et 2 A T, 5 × 20 mm | 10 + 5 | — | Protection de secours | ≈ 2-3 | à compléter | À commander |
| Bouton d'arrêt d'urgence | Coup de poing, contact NF, ≥ 5 A | 1 | Rouge sur fond jaune | Coupe le + 12 V | ≈ 3-5 | à compléter | À commander |
| Résistance de puissance | 4,7 Ω, 25 W (ou 50 W), boîtier aluminium à visser | 2 | 12 V → ≈ 2,2 à 2,4 A, ≈ 23 à 26 W (estimation) ; **50 W recommandée** pour la marge | Défaut simulé (1 + 1 de rechange) | ≈ 3-6 | à compléter | À commander |
| Interrupteurs à levier (ou à clé) | ≥ 5 A, 12 V continu | 4 | — | Un défaut possible par quartier, **physique uniquement** | ≈ 3-5 | à compléter | À commander |
| Diodes | 1N5819 (Schottky 1 A) | 5 | — | Protection contre l'inversion sur l'entrée 5 V des cartes | ≈ 1 | à compléter | À commander |

## 3. Réseau informatique

| Pièce | Référence courante | Qté | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|
| Point d'accès / petit routeur Wi-Fi | Routeur de voyage (ex. TP-Link ou GL.iNet d'entrée de gamme) | 1 | Réseau **isolé** du laboratoire, sans internet | ≈ 20-30 | À commander (ou routeur récupéré : à confirmer) |
| Option : Raspberry Pi 4 (2 Go) + carte microSD + adaptateur USB-Ethernet + alimentation | — | 1 | Pare-feu à deux interfaces (automates d'un côté, supervision de l'autre) | ≈ 50-70 | Option |
| Option : cartes ESP32 Ethernet WT32-ETH01 + petit commutateur 5 ports + câbles | — | 3 + 1 | Automates reliés par câble (plus réaliste, pas de Wi-Fi) | ≈ 40-55 | Option |

## 4. Maquette (mécanique et câblage)

| Pièce | Qté | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|
| Planche contreplaqué ou MDF 60 × 40 cm, 10 mm | 1 | Plateau de la ville | ≈ 5-10 | Fablab : à confirmer |
| Fil souple 0,75 mm² rouge et noir | 2 × 5 m | Lignes 12 V | ≈ 4-6 | À commander |
| Borniers à vis (ou connecteurs à levier type Wago 221) | ≈ 20 | Nœuds de la ville, raccordements démontables | ≈ 5-8 | À commander |
| Bande LED 12 V blanc chaud (2835, 60 LED/m) | 1-2 m | Éclairage des 4 quartiers (≈ 2,4 W chacun) | ≈ 4-8 | À commander |
| Filament **PETG** | ≈ 0,5 kg | Maisons, hôpital, port, boîtiers des postes, supports | ≈ 10-15 | À commander (imprimante du fablab à confirmer) |
| Boîtier pour le coffret électrique (ventilé) | 1 | Alimentation, fusibles, arrêt d'urgence, ESP32 | ≈ 8-12 (ou imprimé en PETG) | À commander |
| Gaine thermorétractable, colliers, étiquettes, vis | — | Finitions | ≈ 5 | À commander |

## 5. Budget estimé

| Ensemble | Prix estimé (USD) |
|---|---|
| Électronique de commande | ≈ 62-88 |
| Puissance et protection | ≈ 26-42 |
| Point d'accès Wi-Fi | ≈ 20-30 |
| Maquette | ≈ 41-64 |
| **Version de base** | **≈ 150-225** (≈ 26 700 à 40 000 FDJ) |
| Options (Raspberry Pi, Ethernet) | ≈ 50-125 |
| **Avec les deux options** | **≈ 200-350** (≈ 35 500 à 62 200 FDJ) |

Budget disponible et qui paie : **à compléter** (le dossier indique que le financement de la promotion
est suffisant). Budget réel : **à compléter** avec les factures.

## 6. Outillage

| Outil | Usage | Disponibilité |
|---|---|---|
| Fer à souder + étain | Barrettes des INA219, plaque à trous | À confirmer (fablab) |
| Multimètre | Vérifier les tensions, comparer les courants (T3) | À confirmer |
| Pince à dénuder, tournevis, perceuse | Câblage, fixation sur le plateau | À confirmer (fablab) |
| Imprimante 3D (PETG) | Bâtiments et boîtiers | À confirmer (fablab) |
| Ordinateur avec Python ≥ 3.10, IDE Arduino ou arduino-cli, PulseView | Programmes, mesures | Disponible (PC de l'équipe) |
| Oscilloscope | Utile pour voir le rebond des relais ; non indispensable | À confirmer |
| Extincteur CO₂ ou poudre | Sécurité de la salle | À confirmer |

## 7. Matériel refusé (et pourquoi)

| Matériel | Pourquoi on le refuse |
|---|---|
| Capteur de courant ACS712 (5 A) | Effet Hall : ≈ 185 mV/A et bruit de plusieurs dizaines de mA, trop imprécis pour des quartiers à 0,2 A ; sortie analogique 5 V à adapter pour l'ESP32 (3,3 V) |
| Relais « nus » (sans transistor ni optocoupleur) commandés directement par une broche de l'ESP32 | La bobine prend ≈ 70 mA, la broche donne au plus ≈ 20-40 mA ; pas de diode de roue libre : l'ESP32 serait abîmé |
| Bobines de relais alimentées par la broche 5 V / VIN de l'ESP32 | Le régulateur et la prise USB ne fournissent pas 6 × 70 mA en plus des pointes du Wi-Fi : redémarrages |
| Travail en 230 V (vrais disjoncteurs, lampes secteur) | Dangereux, exige une habilitation ; inutile pour démontrer le principe |
| Court-circuit franc pour simuler le défaut | ≈ 20 A ou plus : dépasse le calibre des INA219 (3,2 A) et de l'alimentation, fils qui chauffent |
| Batterie LiPo ou batterie de voiture comme source | Courant de court-circuit énorme (des centaines d'ampères), risque d'incendie ; une alimentation limitée est plus sûre |
| Deux alimentations 12 V différentes pour les postes A et B | Si la boucle est fermée par erreur, deux sources en parallèle se renvoient du courant ; une seule alimentation évite le problème |
| Filament PLA | Ramollit vers 55-60 °C : les pièces se déforment dans une salle chaude ou près de la résistance de défaut |
| Wi-Fi de l'université ou de la maison pour les automates | Un automate volontairement vulnérable ne doit jamais être joignable depuis un autre réseau |
| Automates industriels du commerce (Siemens, Schneider) | Plusieurs centaines de dollars chacun ; le dossier prévoit « automates ou ESP32 » : l'ESP32 suffit pour la maquette |
