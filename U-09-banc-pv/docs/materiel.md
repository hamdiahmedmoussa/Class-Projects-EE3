# Matériel du banc d'essai photovoltaïque (U-09)

Tous les prix sont des **estimations** (ordre de grandeur des boutiques en ligne, hors frais de port et
de douane), en dollars américains, avec 1 USD ≈ 177,7 FDJ. Aucun article n'est encore acheté :
statut **« À commander »** partout. Les prix payés et les fournisseurs (Djibouti ou en ligne) sont
**À compléter** à l'achat (colonne « Prix payé »).

Le matériel existant au fablab ou à l'université (multimètre, fer à souder, imprimante 3D, profilés,
pyranomètre éventuel) est **À compléter** : il peut faire baisser le budget.

## 1. Panneaux étudiés et cellule de référence

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (u.) | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Panneau monocristallin « 12 V » 20 W | 3 | Voc ≤ 22,5 V (**impératif** : l'INA219 supporte 26 V), Vmp ≈ 18 V, Imp ≈ 1,1 A, coef. Pmax ≈ −0,40 %/°C ; **les 3 du même modèle et du même lot** | P1 référence nettoyée, P2 témoin sale, P3 refroidi | ≈ 25 $ | À commander | À compléter |
| Panneau polycristallin « 12 V » 20 W | 1 | Mêmes limites de tension ; autre technologie | P4 : comparaison des technologies | ≈ 25 $ | À commander | À compléter |
| Mini-panneau monocristallin 2 W « 6 V » | 1 | Isc ≈ 0,3 A | Cellule de référence (mesure de l'éclairement par son Isc) | ≈ 6 $ | À commander | À compléter |
| Option : panneau couche mince (CIGS souple ou silicium amorphe) 10 à 20 W | 0 à 1 | Coefficient de température plus faible (≈ −0,2 à −0,3 %/°C) : intéressant pour la chaleur | P5 si trouvé et si le budget le permet | ≈ 30 à 50 $ | Option | À compléter |
| Option : pyranomètre à thermopile, sortie RS485 + module MAX485 | 0 à 1 | Mesure de référence de l'éclairement | Étalonner la cellule de référence | ≈ 80 à 150 $ | Option (demander d'abord à l'université) | À compléter |

## 2. Électronique de mesure

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (u.) | Statut | Prix payé |
|---|---|---|---|---|---|---|
| ESP32 DevKit V1 (ESP32-WROOM-32) | 1 (+1 de rechange conseillé) | Wi-Fi, 2 bus I2C, SPI | Mesure, calcul, enregistrement, page web, commande de la brosse | ≈ 8 $ | À commander | À compléter |
| Module INA219 (shunt 0,1 Ω, adresse réglable par cavaliers A0/A1) | 7 (6 utilisés + 1 rechange) | Bus ≤ 26 V, ≈ 3,2 A avec `setCalibration_32V_2A` | Tension et courant : 4 panneaux, cellule de référence, batterie | ≈ 3 $ | À commander | À compléter |
| Sonde DS18B20 étanche (tube inox, câble 3 m) | 5 (4 + 1 rechange) | ±0,5 °C, bus 1-Wire | Température du dos de chaque panneau | ≈ 2,5 $ | À commander | À compléter |
| Résistance 4,7 kΩ (et 2,2 kΩ si câbles longs) | 2 | 1/4 W | Rappel du bus 1-Wire | ≈ 0,1 $ | À commander | À compléter |
| Module BME280 (**pas BMP280**, qui ne mesure pas l'humidité) | 1 | Température, humidité, pression ; I2C 0x76 | Air ambiant (sous abri ventilé imprimé) | ≈ 5 $ | À commander | À compléter |
| Module horloge DS3231 + pile CR2032 | 1 | Dérive ≈ 2 ppm (≈ 1 min/an) ; I2C 0x68 | Heure juste sans internet | ≈ 3 $ | À commander | À compléter |
| Module lecteur microSD (SPI, 3,3 V) + carte microSD 8 à 16 Go « endurance » | 1 + 1 | Supporte mieux la chaleur | Journal CSV d'une année | ≈ 2 $ + 8 $ | À commander | À compléter |
| MOSFET canal N à commande logique IRLZ44N (ou IRLB8721) + résistances 100 Ω et 100 kΩ | 4 (+2) | Rds(on) faible ; **conduction à 3,3 V à vérifier en essai** | Court-circuit bref pour mesurer Isc (version 2) | ≈ 1 $ | À commander | À compléter |
| Plaque à souder, borniers à vis, connecteurs JST, fils, gaine thermo | 1 lot | — | Montage propre et démontable | ≈ 10 $ | À commander | À compléter |

## 3. Charges et dissipation

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (u.) | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Résistance de puissance à boîtier aluminium 15 Ω 50 W | 4 | 50 W **seulement sur dissipateur** ; perd de la puissance admissible à chaud | Charge de chaque panneau 20 W (R ≈ Vmp ÷ Imp) | ≈ 4 $ | À commander | À compléter |
| Dissipateur à ailettes ≈ 200 × 150 × 40 mm (≈ 0,3 K/W) + pâte thermique | 1 | Ailettes verticales, à l'ombre | Évacue ≈ 80 W à midi (≈ 70 °C estimés) | ≈ 15 $ | À commander | À compléter |
| Grille de protection perforée | 1 | Métal | Empêche de toucher le dissipateur brûlant | ≈ 5 $ | À commander | À compléter |

## 4. Refroidissement du panneau P3

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Plaque aluminium 3 mm à la taille du dos du panneau, ou profilés en U collés | 1 | Surface d'échange maximale, ailettes verticales | Refroidissement passif | ≈ 15 $ | À commander | À compléter |
| Colle silicone thermoconductrice | 1 | Tient à 80 °C | Contact plaque / dos du panneau | ≈ 5 $ | À commander | À compléter |

## 5. Système de nettoyage motorisé

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (u.) | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Profilé aluminium V-slot 2040, longueur 1,8 m | 2 | Rails haut et bas de la rangée | Guidage du chariot | ≈ 12,5 $ | À commander | À compléter |
| Roues à gorge en V (POM, roulement inox si possible) + entretoises | 8 | — | Chariot | ≈ 1,25 $ | À commander | À compléter |
| Motoréducteur 12 V ≈ 150 tr/min (type JGB37-520) | 1 | Couple de plusieurs kg·cm (besoin ≈ 2,5 kg·cm avec marge) | Entraîne le chariot | ≈ 10 $ | À commander | À compléter |
| Courroie GT2 6 mm (≈ 4 m) + poulie motrice 20 dents + poulie de renvoi + tendeur | 1 lot | — | Transmission | ≈ 10 $ | À commander | À compléter |
| Module pilote de moteur DRV8871 | 1 | 6,5 à 45 V, 3,6 A crête, 2 entrées logiques | Marche avant / arrière, freinage | ≈ 5 $ | À commander | À compléter |
| Brosse à poils souples (nylon) ≈ 40 cm, ou bande de microfibre | 1 (+1 rechange) | **Nettoyage à sec** | Retire la poussière sans eau | ≈ 5 $ | À commander | À compléter |
| Micro-rupteur fin de course étanche IP67, avec contact **normalement fermé** (NF) | 2 | — | Butées gauche et droite | ≈ 3 $ | À commander | À compléter |
| Résistances 10 kΩ | 2 | — | Rappel des fins de course (GPIO 34 et 35 n'ont pas de rappel interne) | ≈ 0,1 $ | À commander | À compléter |
| Interrupteur coup-de-poing ou interrupteur à clé | 1 | Coupe le 12 V du moteur | Arrêt d'urgence de la brosse | ≈ 4 $ | À commander | À compléter |

## 6. Alimentation autonome du boîtier

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (u.) | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Panneau 12 V 20 W (distinct des panneaux étudiés) | 1 | — | Recharge la batterie | ≈ 25 $ | À commander | À compléter |
| Régulateur de charge PWM 12 V 10 A **compatible LiFePO4**, à masse négative commune de préférence | 1 | — | Charge la batterie | ≈ 10 $ | À commander | À compléter |
| Batterie LiFePO4 12,8 V 6 Ah (10 Ah si budget) avec BMS intégré | 1 | Supporte mieux la chaleur que le plomb ; ne pas charger au-dessus de ≈ 45 °C | Autonomie ≈ 2,5 jours (calculs § 9) | ≈ 35 $ | À commander | À compléter |
| Convertisseur abaisseur 12 V → 5 V 3 A (MP1584 ou LM2596) | 1 | Rendement ≈ 85 % | Alimente l'ESP32 et les capteurs | ≈ 3 $ | À commander | À compléter |
| Porte-fusibles + fusibles lame (5 A batterie, 2 A moteur, 1 A électronique) | 3 | — | Protection contre les courts-circuits | ≈ 1,7 $ | À commander | À compléter |
| Interrupteur général | 1 | 12 V 10 A | Mise hors tension | ≈ 3 $ | À commander | À compléter |

## 7. Boîtier, câbles, structure

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Boîtier étanche IP65 blanc ≈ 250 × 200 × 100 mm | 1 | Blanc pour moins chauffer ; placé à l'ombre sous les panneaux | Électronique et batterie | ≈ 15 $ | À commander | À compléter |
| Presse-étoupes M16/M20 | 10 | — | Passage étanche des câbles | ≈ 5 $ le lot | À commander | À compléter |
| Membrane respirante (bouchon d'aération IP67) | 1 | — | Évite la condensation et la surpression | ≈ 3 $ | À commander | À compléter |
| Câble 2 × 1,5 mm² résistant aux UV | ≈ 20 m | — | Panneaux → boîtier (les INA219 sont tous dans le boîtier) | ≈ 20 $ | À commander | À compléter |
| Bornes à levier (type Wago) | 1 lot | — | Raccordements | ≈ 8 $ | À commander | À compléter |
| Filament PETG (0,5 kg) | 1 | Tient la chaleur, contrairement au PLA | Abri du BME280, supports, chariot, cache des fins de course | ≈ 15 $ | À commander (ou fablab) | À compléter |
| Cornières aluminium ou acier galvanisé, visserie **inox A4** (air salin) | 1 lot | — | Châssis incliné à 15° | ≈ 50 $ | À commander | À compléter |
| Lest (parpaings) ≈ 100 kg (estimation) ou fixation approuvée | — | Résiste à ≈ 345 N de vent (calculs § 11) | Ancrage sur le toit | À compléter | À compléter | À compléter |

## 8. Budget estimé

| Poste | Estimation |
|---|---|
| Panneaux et cellule de référence (§ 1, sans options) | ≈ 106 $ |
| Électronique de mesure (§ 2, sans l'ESP32 de rechange) | ≈ 76 $ |
| Charges et dissipation (§ 3) | ≈ 36 $ |
| Refroidissement P3 (§ 4) | ≈ 20 $ |
| Nettoyage motorisé (§ 5, sans la brosse de rechange) | ≈ 75 $ |
| Alimentation autonome (§ 6) | ≈ 81 $ |
| Boîtier, câbles, structure (§ 7, sans le lest) | ≈ 116 $ |
| **Total estimé** | **≈ 510 $ ≈ 90 600 FDJ** |
| **Avec 15 % de marge (port, douane, casse)** | **≈ 590 $ ≈ 104 000 FDJ** |
| Options (couche mince, pyranomètre) | + ≈ 110 à 200 $ |
| **Budget réel** | **À compléter** |

## 9. Outillage nécessaire

Multimètre (indispensable pour l'étalonnage des INA219), fer à souder et étain, pince à dénuder,
perceuse et forets métal, clés et tournevis, imprimante 3D (PETG), thermomètre de référence (étalonnage
des DS18B20), ordinateur avec l'Arduino IDE ou arduino-cli. Disponibilité au fablab : **À compléter**.

## 10. Matériel à éviter, et pourquoi

| Matériel | Pourquoi on le refuse |
|---|---|
| Panneau « 24 V » ou de forte puissance (Voc ≈ 40 V) | Dépasse les 26 V de l'INA219 : le module serait détruit. Pour de gros panneaux, il faudrait un INA226 (36 V) ou un diviseur de tension. |
| Panneaux de modèles ou de lots différents pour P1, P2, P3 | Les écarts de fabrication (≈ ±3 %) masqueraient les pertes à mesurer. |
| BMP280 vendu comme BME280 | Ne mesure pas l'humidité ; vérifier l'identifiant de la puce (0x60 pour le BME280). |
| SHT31 sur le même bus que les INA219 | Adresses 0x44/0x45 identiques à celles des INA219. |
| Module L298N pour le moteur | Perd ≈ 2 V et chauffe ; le DRV8871 est plus efficace et plus petit. |
| Batterie au plomb non étanche ou LiPo | Le plomb vieillit très vite à 45 °C et dégage de l'hydrogène ; la LiPo est dangereuse à la chaleur. LiFePO4 retenue. |
| Nettoyage à l'eau | Eau rare et chère à Djibouti ; l'eau calcaire ou salée laisse des traces ; la boue colle au verre. |
| Brosse dure ou métallique | Raye le verre et sa couche antireflet : perte permanente. |
| Pièces imprimées en PLA | Ramollissent vers 55-60 °C ; un toit de Djibouti dépasse ces températures. |
| Visserie acier ordinaire ou zinguée | Rouille vite à l'air salin. |
| Plaque d'aluminium simple comme dissipateur des 4 résistances | Monterait à ≈ 110 °C (calculs § 3). |
| Fils Dupont et plaque d'essai sur le toit | Faux contacts avec la chaleur, la poussière et les vibrations ; bon pour le prototype intérieur seulement. |
