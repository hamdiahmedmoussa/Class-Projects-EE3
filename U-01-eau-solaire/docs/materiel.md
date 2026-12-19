# Matériel du projet U-01 (nomenclature)

- Tous les prix sont des **estimations** (prix en ligne courants, en dollars, convertis à 1 USD ≈ 177,7 FDJ),
  frais de port et de douane **non compris**. Les prix réellement payés et les fournisseurs utilisés à
  Djibouti seront notés dans la colonne « Prix payé » à la réception.
- Statut de chaque ligne : **À commander** tant que l'équipe n'a pas confirmé ce qui existe déjà au fablab
  ou à l'université (**À compléter** : inventaire du fablab, voir la liste en fin de fichier).
- Où acheter : magasins de Djibouti (quincaillerie, vitrerie, matériel de plomberie et de pisciculture,
  pharmacie pour les gants et lunettes) ou commande en ligne pour l'électronique. Aucun fournisseur précis
  n'est encore choisi (**À compléter**).

## 1. Instrumentation (mesures) — ≈ 164 USD ≈ 29 100 FDJ

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32 DevKit V1 (module ESP32-WROOM-32) | 1 | 2 bus I²C, ADC1 sur GPIO 32-39, Wi-Fi | Lit tous les capteurs, enregistre | ≈ 8 USD | À commander | À compléter |
| Capteur température + humidité | Module SHT31 (Sensirion), avec capot filtrant si possible | 3 | ±2 % HR, ±0,3 °C, I²C 0x44 / 0x45 | Air extérieur, intérieur du caisson dessiccant, sortie du condenseur | ≈ 3 × 5 = 15 USD | À commander | À compléter |
| Sonde de température étanche | DS18B20, câble **silicone** (tient > 100 °C) | 8 | −55 à +125 °C, ±0,5 °C, bus 1-Wire | Plaques des étages, réservoirs, condenseur, lit de dessiccant | ≈ 8 × 3 = 24 USD | À commander | À compléter |
| Thermocouple + amplificateur | MAX31855 + thermocouple type K | 1 | Jusqu'à plusieurs centaines de °C | Absorbeur (peut dépasser 125 °C à sec) | ≈ 12 USD | À commander | À compléter |
| Pesée de l'eau produite | Cellule de charge 5 kg + module HX711 | 2 | Résolution ≈ 1 g après étalonnage | Pèse en continu la bouteille de distillat (A) et celle de condensat (B) | ≈ 2 × 6 = 12 USD | À commander | À compléter |
| Capteur de salinité | Capteur TDS analogique (DFRobot Gravity SEN0244 ou équivalent) | 1 | 0-1 000 ppm, sortie 0-2,3 V | Salinité du distillat (pas pour l'eau de mer) | ≈ 12 USD | À commander | À compléter |
| Testeur TDS / conductivité de poche | Stylo TDS/EC avec compensation de température | 1 | 0-9 990 ppm | Vérifier le capteur TDS, contrôles rapides | ≈ 15 USD | À commander | À compléter |
| Réfractomètre de salinité | Réfractomètre 0-100 ‰ (type aquariophilie) | 1 | ±1 ‰ | Salinité de l'eau de mer et de la saumure | ≈ 25 USD | À commander | À compléter |
| Cellule solaire de référence | Mini-panneau 1 W (≈ 6 V) | 1 | Courant de court-circuit ∝ éclairement | Mesure de l'éclairement solaire (à étalonner) | ≈ 5 USD | À commander | À compléter |
| Capteur courant / tension | INA219 (I²C, 0x40 et 0x41 après pontage A0) | 2 | 0-26 V, ±3,2 A avec shunt 0,1 Ω | 1 : courant de la cellule de référence ; 2 : consommation électrique du système | ≈ 2 × 4 = 8 USD | À commander | À compléter |
| Horloge | DS3231 (I²C 0x68) avec pile CR2032 | 1 | ±2 ppm, garde l'heure sans courant | Date et heure de chaque mesure | ≈ 3 USD | À commander | À compléter |
| Enregistrement | Module microSD (SPI) + carte 8-16 Go | 1 | Fichier CSV | Garde toutes les mesures même sans Wi-Fi | ≈ 10 USD | À commander | À compléter |
| Petit matériel | Plaque à souder, borniers à vis, résistances 4,7 kΩ, 100 kΩ, 27 kΩ, câble blindé, presse-étoupes | — | | Montage propre et durable | ≈ 15 USD | À commander | À compléter |

## 2. Alimentation électrique — ≈ 101 USD ≈ 17 900 FDJ

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Panneau solaire 10 W, 12 V | 1 | Vmp ≈ 18 V, Imp ≈ 0,55 A | Recharge la batterie | ≈ 20 USD | À commander (vérifier s'il y en a à l'université) |
| Régulateur de charge PWM 12 V / 10 A **compatible LiFePO4** | 1 | Réglage LiFePO4 (14,2-14,6 V) | Protège la batterie | ≈ 10 USD | À commander |
| Batterie **LiFePO4** 12,8 V / 6 Ah avec BMS intégré | 1 | ≈ 77 Wh, tient mieux la chaleur que le Li-ion | ≈ 2 jours d'autonomie | ≈ 40 USD | À commander |
| Convertisseur abaisseur 12 V → 5 V | 1 | LM2596 ou MP1584, ≥ 2 A | Alimente l'ESP32 (broche 5V/VIN) | ≈ 3 USD | À commander |
| Porte-fusibles + fusibles (5 A batterie, 2 A sortie) | 1 lot | Fusibles de voiture (lame) | Protection contre les courts-circuits | ≈ 5 USD | À commander |
| Ventilateur 12 V 80 mm | 1 | ≈ 0,1 A (1,2 W) | Fait passer l'air dans le lit de dessiccant la nuit (essai B3) | ≈ 5 USD | À commander |
| MOSFET logique IRLZ44N + diode 1N5819 + résistances 220 Ω / 100 kΩ | 1 lot | Commutation par 3,3 V | Commande du ventilateur par l'ESP32 | ≈ 3 USD | À commander |
| Boîtier étanche IP65 (≈ 200 × 150 × 100 mm) | 1 | Presse-étoupes, à l'ombre | Protège l'électronique de la poussière et du sel | ≈ 15 USD | À commander |

Pendant les premiers essais à l'université, une alimentation USB 5 V sur secteur remplace le panneau et la batterie.

## 3. Volet A : distillateurs (mer) — ≈ 281 USD ≈ 49 900 FDJ

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Verre **trempé** 4 mm, ≈ 0,6 × 0,6 m | 1 | Transmission ≈ 90 %, résiste aux chocs thermiques | Couvercle du distillateur simple (référence) | ≈ 15 USD | À commander (vitrerie) |
| Verre trempé 4 mm, ≈ 0,6 × 0,6 m | 1 | Idem | Couvercle du module multi-étages | ≈ 15 USD | À commander (vitrerie) |
| Tôles **inox 316L** 0,5 mm, ≈ 0,55 × 0,55 m | 5 | Résiste à l'eau de mer, bonne conduction à faible épaisseur | Absorbeur + plaques des étages | ≈ 70 USD | À commander (prix très variable : **À compléter**) |
| Bac du distillateur simple (inox ou tôle peinte intérieur noir, 0,5 × 0,5 × 0,05 m) | 1 | Étanche | Distillateur de référence | ≈ 15 USD | À commander |
| Mèches : tissu microfibre ou feutre hydrophile, non teint | ≈ 2 m² | Se mouille vite, sèche sans pourrir | Évaporateurs sous chaque plaque | ≈ 10 USD | À commander |
| Isolant **PIR** (polyuréthane) 40 mm, avec parement aluminium | ≈ 1 m² | Tient ≈ 100-120 °C | Isolation du fond et des côtés | ≈ 20 USD | À commander |
| Cadres : profilés aluminium ou bois traité + vernis | 2 | Supporte ≈ 15 kg (estimation, voir calculs.md § 7), inclinable 12-15° | Structure des deux distillateurs | ≈ 40 USD | À commander (ou fablab) |
| Silicone **neutre**, qualité alimentaire, haute température | 4 tubes | Sans acide acétique | Joints, étanchéité de la vitre | ≈ 4 × 6 = 24 USD | À commander |
| Peinture noire mate haute température (≥ 300 °C) | 1 bombe | Face supérieure de l'absorbeur **uniquement** | Absorbe le soleil | ≈ 10 USD | À commander |
| Réservoirs alimentaires 20 L avec robinet | 2 | Plastique alimentaire (PEHD) | Eau de mer (alimentation) ; saumure | ≈ 2 × 10 = 20 USD | À commander |
| Tuyau silicone alimentaire 6-8 mm, robinet à flotteur, goutteurs réglables (irrigation) | 1 lot | | Alimentation par gravité à débit constant | ≈ 20 USD | À commander |
| Bouteilles de recueil graduées 1-2 L, alimentaires, avec bouchon percé | 4 | | Recueil du distillat (sans évaporation) | ≈ 4 × 3 = 12 USD | À commander |
| Visserie inox (A4 de préférence) | 1 lot | | Assemblage | ≈ 10 USD | À commander |

## 4. Volet B : eau tirée de l'air — ≈ 106 USD ≈ 18 800 FDJ

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Gel de silice **blanc** (type A, sans indicateur) ou à indicateur **orange** (sans cobalt) | 2 kg | ≈ 0,15-0,20 g d'eau par g et par cycle (estimation) | Dessiccant n° 1 (sans danger) | ≈ 2 × 8 = 16 USD | À commander |
| Chlorure de calcium anhydre (CaCl₂) | 1 kg | Absorbe dès ≈ 30 % HR ; corrosif, irritant pour les yeux | Dessiccant n° 2 (composite, essai B4) | ≈ 10 USD | À commander |
| Vermiculite expansée | ≈ 10 L (≈ 1 kg pour 1 kg de CaCl₂ : composite ≈ 50 % de sel) | Support poreux qui retient la solution de CaCl₂ | Matrice du composite | ≈ 5 USD | À commander |
| Caisson isolé (contreplaqué marine ou aluminium, isolant PIR, intérieur noir) avec volets d'aération | 1 | 0,5 m² de surface au soleil | Lit de dessiccant : ouvert la nuit, fermé et chauffé le jour | ≈ 30 USD | À commander (ou fablab) |
| Verre trempé 4 mm, ≈ 0,75 × 0,7 m | 1 | | Couvercle vitré du caisson | ≈ 15 USD | À commander |
| Condenseur : dissipateur ou tôle aluminium à ailettes, à l'ombre | 1 | Grande surface, du côté ombragé | Condense la vapeur libérée le jour | ≈ 20 USD | À commander |
| Grillage **inox** fin (maille ≈ 1 mm) | ≈ 1 m² | | Bacs qui portent le dessiccant en couche mince | ≈ 10 USD | À commander |

## 5. Traitement de l'eau — ≈ 70 USD ≈ 12 400 FDJ

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Cartouches en ligne (format osmoseur, raccord 1/4") : sédiments 5 µm, charbon actif, calcite (reminéralisation) | 3 | | Filtrer, enlever goûts et odeurs, redonner des minéraux | ≈ 25 USD | À commander |
| Raccords rapides 1/4", tuyau alimentaire, petite vanne | 1 lot | | Montage de la chaîne de traitement | ≈ 10 USD | À commander |
| Module LED **UV-C à passage** 12 V (265-280 nm), boîtier fermé | 1 | Débit maximal indiqué par le fabricant pour ≈ 40 mJ/cm² (**à vérifier sur la fiche**) | Désinfection | ≈ 35 USD | À commander (référence **À compléter**) |

## 6. Fabrication

| Pièce | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| Filament **PETG** (ou ASA si l'imprimante est fermée) | 1 kg | Boîtiers de capteurs, supports, gouttières des **étages froids** seulement (< 70 °C) | ≈ 25 USD (≈ 4 400 FDJ) | À commander (imprimante du fablab à confirmer) |

## 7. Budget estimé

| Poste | Estimation (USD) | Estimation (FDJ) |
|---|---|---|
| Instrumentation | ≈ 164 | ≈ 29 100 |
| Alimentation électrique | ≈ 101 | ≈ 17 900 |
| Volet A (distillateurs) | ≈ 281 | ≈ 49 900 |
| Volet B (dessiccant) | ≈ 106 | ≈ 18 800 |
| Traitement de l'eau | ≈ 70 | ≈ 12 400 |
| Fabrication (filament) | ≈ 25 | ≈ 4 400 |
| **Total** | **≈ 747** | **≈ 133 000** |
| **Total + 15 % d'imprévus** (port, casse, pièces de rechange) | **≈ 859** | **≈ 153 000** |

**Budget réel : À compléter** (somme de la colonne « Prix payé »). Budget disponible et qui paie : **À compléter**.

Hors budget : l'**analyse de l'eau en laboratoire** (bactériologie et chimie, essai T2), indispensable
avant toute consommation. Laboratoire et prix : **À compléter**.

## 8. Outillage nécessaire

| Outil | Usage | Disponible ? |
|---|---|---|
| Fer à souder, étain, gaine thermo | Électronique | À compléter (fablab) |
| Multimètre | Tensions, courants, continuité | À compléter |
| Cisaille à tôle, perceuse, forets inox, lime | Plaques inox | À compléter |
| Pistolet à silicone, cutter, règle métallique | Joints, mèches | À compléter |
| Imprimante 3D (PETG : buse 240 °C, plateau 80 °C) | Pièces imprimées | **À confirmer** |
| Balance de cuisine (± 1 g) et masses connues (bouteille d'eau pesée) | Étalonnage des cellules de charge | À compléter |
| Éprouvette graduée 100 mL, chronomètre | Débits | À compléter |
| Thermomètre de référence | Vérifier les sondes | À compléter |
| Pyranomètre de l'université (s'il existe) | Étalonner la cellule de référence | **À compléter** |
| Gants anti-coupure, gants nitrile, lunettes de protection | Sécurité | À compléter |

## 9. Matériel à éviter, et pourquoi

| À éviter | Pourquoi | À la place |
|---|---|---|
| **PLA** | Ramollit vers 55-60 °C : se déforme au soleil de Djibouti | PETG (ou ASA, plus résistant aux UV) |
| PETG **près de l'absorbeur** | Ramollit vers 75-80 °C ; l'absorbeur peut dépasser 100 °C | Inox, aluminium, silicone, PTFE |
| Polystyrène (PSE / XPS) près des parties chaudes | Fond au-delà de ≈ 75-80 °C | PIR, laine de roche protégée de l'eau |
| Aluminium **nu** au contact de l'eau de mer | Corrosion par piqûres rapide | Inox 316L |
| Acier galvanisé, cuivre au contact de l'eau | Le zinc ou le cuivre passent dans l'eau | Inox 316L, plastique alimentaire |
| Silicone **acétique** (odeur de vinaigre) | Attaque les métaux, donne un goût à l'eau | Silicone neutre alimentaire |
| Peinture ordinaire du côté mouillé | Dégage des composés dans l'eau | Peinture haute température sur la face sèche seulement |
| Gel de silice **bleu** (indicateur au chlorure de cobalt) | Le chlorure de cobalt est toxique (classé cancérogène possible) | Gel blanc ou indicateur orange sans cobalt |
| Bidons de récupération (produits chimiques, huile) | Contamination | Récipients neufs de qualité alimentaire |
| Plexiglas (PMMA) ou polycarbonate comme couvercle | Se raye avec le sable, se déforme ou jaunit au soleil | Verre trempé |
| Capteurs DHT11 / DHT22 | DHT11 imprécis ; DHT22 dérive en air très humide et salin | SHT31 avec capot filtrant |
| Débitmètre à turbine (YF-S201 etc.) | Ne mesure qu'au-delà de ≈ 1 L/min : notre débit est de quelques mL par minute | Pesée continue (cellule de charge) |
| Capteur TDS « 0-1 000 ppm » dans l'eau de mer | Hors gamme (≈ 38 000 ppm) | Réfractomètre pour l'eau de mer |
| Batterie Li-ion 18650 ou **LiPo** au soleil | Risque d'emballement thermique au-delà de ≈ 60 °C | LiFePO4 dans un boîtier à l'ombre |
| Lampe UV-C à mercure nue | Fragile (mercure), brûle les yeux et la peau | Module LED UV-C fermé |

## 10. Informations à demander (À compléter)

- Ce que le fablab ou l'université possède déjà : imprimante 3D, cisaille et plieuse à tôle, pyranomètre,
  conductimètre de laboratoire, panneaux solaires, balance de précision.
- Le budget disponible pour U-01 et qui paie.
- Les fournisseurs utilisés à Djibouti et les prix réels (verre trempé et inox surtout).
- Un laboratoire capable d'analyser l'eau (bactériologie, chimie) et son prix.
