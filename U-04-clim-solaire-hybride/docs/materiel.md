# Matériel du climatiseur solaire et hybride (U-04)

Prix : **estimations** d'après des prix en ligne courants, convertis à 1 USD ≈ 177,7 FDJ, **port et
douane non compris**. Fournisseurs à Djibouti et prix payés : **À compléter** à l'achat (colonne
« Prix payé »). Statut de toutes les lignes : **À commander**, sauf indication contraire. Le matériel déjà
disponible au fablab (panneaux, outillage, imprimante 3D) est **À compléter** : il fera baisser le budget.

## 1. Maquette : énergie

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Panneau solaire monocristallin 100 W « 12 V » | 2 | Vmp ≈ 18 V, Voc ≈ 22 V, Isc ≈ 6 A, cadre alu, câbles MC4 | Production solaire | ≈ 2 × 60 = 120 USD | À commander (ou fablab ?) | À compléter |
| Régulateur MPPT 100/20 (ex. : Victron SmartSolar 100/20 ou équivalent sérieux) | 1 | Entrée PV ≤ 100 V, 20 A de charge, profil LiFePO4 réglable | Charge la batterie au meilleur point des panneaux | ≈ 120 USD | À commander | À compléter |
| Batterie LiFePO4 12,8 V 20 Ah avec BMS | 1 | 256 Wh, BMS ≥ 20 A, charge 0-45 °C (fiche à vérifier) | Tampon : nuages, démarrage du compresseur, électronique la nuit | ≈ 90 USD | À commander | À compléter |
| Alimentation Mean Well LRS-150-12 | 1 | 230 V → 12 V 12,5 A, sortie réglable ≈ 10,2-13,8 V (fiche à vérifier ; réglage prévu ≈ 13,3 V) | « Réseau » en appoint | ≈ 25 USD | À commander | À compléter |
| Diode Schottky double 30 A 45 V (ex. : MBR3045PT) + dissipateur | 1 | V_F ≈ 0,45 V à 5 A | « OU » réseau / batterie, empêche le réseau de charger la batterie | ≈ 6 USD | À commander | À compléter |
| Convertisseur abaisseur 12 V → 5 V 3 A | 1 | Entrée jusqu'à 24 V | Alimente l'ESP32 et les capteurs | ≈ 5 USD | À commander | À compléter |
| **Sous-total** | | | | **≈ 366 USD ≈ 65 000 FDJ** | | |

## 2. Maquette : production et stockage du froid

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Glacière à compresseur 12/24 V, 30 à 40 L | 1 | Descend à −18 °C, compresseur à vitesse variable type Secop BD35F (ou équivalent), **redémarrage automatique après coupure** (à vérifier avant achat), protection basse tension réglable | Groupe froid + réservoir de froid | ≈ 280 USD (200 à 450 selon la marque) | À commander | À compléter |
| Bac étanche 8-10 L (polypropylène alimentaire) | 1 | Entre dans la glacière, couvercle percé pour les tuyaux | Contient le liquide et les bouteilles | ≈ 8 USD | À commander | À compléter |
| Bouteilles PET 0,5 L | 4 | Remplies à 75 % d'eau | Glace encapsulée (≈ 1,5 kg) | 0 (récupération) | À récupérer | — |
| Monopropylène glycol (MPG) alimentaire, avec inhibiteur de corrosion | 2 L | ≈ 25 % dans l'eau → gel vers −10 °C | Liquide caloporteur qui ne gèle pas | ≈ 15 USD | À commander | À compléter |
| Pompe 12 V DC sans balais | 1 | 4-6 W, ≈ 240 L/h, hauteur ≈ 2-3 m, corps compatible glycol, accepte la MLI ou la variation de tension | Fait circuler le froid | ≈ 15 USD | À commander | À compléter |
| Radiateur **cuivre/laiton** 120 mm + ventilateur 120 mm 12 V | 1 + 1 | Raccords G1/4 ; ventilateur ≈ 2 W | « Ventilo-convecteur » de la pièce maquette | ≈ 35 USD | À commander | À compléter |
| Tuyau souple 10 mm + isolant mousse (type manchon de climatisation) 3 m, colliers, raccords | 1 lot | Isolant ≥ 9 mm | Boucle d'eau | ≈ 20 USD | À commander | À compléter |
| Petit bac de condensats | 1 | Sous le radiateur | Récupère l'eau de condensation | ≈ 3 USD | À commander | À compléter |
| **Sous-total** | | | | **≈ 376 USD ≈ 66 800 FDJ** | | |

## 3. Maquette : pièce maquette et charge simulée

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Panneaux de polystyrène extrudé (XPS) 50 mm, ≈ 1,2 × 0,6 m | 2 | λ ≈ 0,034 W/(m·K) | Parois de la pièce maquette | ≈ 25 USD | À commander (fournisseur local : À compléter) | À compléter |
| Colle sans solvant (mastic MS polymère ou colle PU pour polystyrène), ruban aluminium, joint mousse | 1 lot | **Sans solvant** (les solvants dissolvent le XPS) | Assemblage, étanchéité à l'air | ≈ 12 USD | À commander | À compléter |
| Résistance de puissance 10 Ω 50 W en boîtier alu + petit dissipateur | 1 | 14,4 W au maximum sous 12 V | Charge thermique simulée | ≈ 6 USD | À commander | À compléter |
| Fusible thermique 72 °C | 2 | Contre le dissipateur | Coupe la résistance si elle surchauffe | ≈ 2 USD | À commander | À compléter |
| Alimentation 12 V 3 A (séparée) | 1 | | Alimente la résistance, hors bilan de la clim | ≈ 10 USD | À commander | À compléter |
| Bouteilles d'eau (3 L au total) | — | | « Masse des murs » de la pièce | 0 | À récupérer | — |
| **Sous-total** | | | | **≈ 55 USD ≈ 9 800 FDJ** | | |

## 4. Maquette : électronique et mesure

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| ESP32 DevKit V1 | 2 | 1 maquette + 1 de rechange (ou phase 3) | Cerveau | ≈ 16 USD | À commander | À compléter |
| Module INA226 | 3 | 36 V max, 16 bits, I²C (adresses 0x40, 0x41, 0x42) | Mesure solaire, réseau, charges | ≈ 15 USD | À commander | À compléter |
| Shunt 20 A / 75 mV | 3 | ≈ 3,75 mΩ, ± 0,5 % | Avec les INA226 (on retire ou on ignore la résistance de 0,1 Ω du module : voir fabrication) | ≈ 12 USD | À commander | À compléter |
| PZEM-004T v3.0 + tore 100 A | 1 | Tension, courant, puissance, kWh, UART | kWh achetés au réseau | ≈ 15 USD | À commander | À compléter |
| SHT31 (module) | 2 | ± 0,3 °C, I²C 0x44 / 0x45 | Air de la pièce, air extérieur | ≈ 12 USD | À commander | À compléter |
| DS18B20 étanche (sonde inox, câble 1 m) | 5 | 1-Wire | Bac, aller, retour, batterie, boîtier | ≈ 10 USD | À commander | À compléter |
| DS3231 | 1 | Horloge précise avec pile | Heure des modes (midi, soir) et des bilans | ≈ 4 USD | À commander | À compléter |
| Écran OLED SSD1306 0,96" | 1 | I²C 0x3C | Affichage sur place | ≈ 5 USD | À commander | À compléter |
| Module MOSFET « 15 A » à commande 3,3 V | 4 | MOSFET logique (bas R_DS(on) à 3,3 V, à vérifier) | Glacière, pompe, ventilateur, résistance | ≈ 12 USD | À commander | À compléter |
| Module relais 1 voie 5 V, 10 A / 250 V, optocouplé, contact NF accessible | 1 | | Interdire le réseau (relais au repos = réseau autorisé) | ≈ 4 USD | À commander | À compléter |
| Débitmètre YF-S401 (option) | 1 | 0,3-6 L/min | Mesure de la puissance froide (option) | ≈ 5 USD | Option | À compléter |
| LED infrarouge 940 nm + récepteur TSOP38238 | 1 + 1 | | Phase 3 : lire et envoyer les codes de la télécommande | ≈ 3 USD | À commander | À compléter |
| Buzzer, bouton, résistances, borniers, plaque à pastilles | 1 lot | | Câblage | ≈ 8 USD | À commander (fablab ?) | À compléter |
| **Sous-total** | | | | **≈ 121 USD ≈ 21 500 FDJ** | | |

## 5. Maquette : protections, câbles, boîtier

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Fusibles + porte-fusibles (30 A batterie ; 10, 3, 2, 2 A sorties ; 2 A entrée 230 V) | 1 lot | Fusibles auto (lame) ou MIDI pour la batterie | Protection des câbles | ≈ 20 USD | À commander | À compléter |
| Coupe-batterie | 1 | ≥ 50 A | Isoler la batterie | ≈ 10 USD | À commander | À compléter |
| Disjoncteur DC 2 pôles 16 A | 1 | Prévu pour le courant continu | Sectionneur des panneaux | ≈ 12 USD | À commander | À compléter |
| Câbles 6 mm² (batterie), câble solaire 4 mm² + MC4, 2,5 et 1,5 mm², cosses | 1 lot | | Câblage | ≈ 30 USD | À commander | À compléter |
| Prise ou bloc multiprise protégé par **différentiel 30 mA** | 1 | | Arrivée 230 V | ≈ 15 USD | À commander (ou prise du labo déjà protégée : À vérifier) | À compléter |
| Boîtier IP65 ≈ 30 × 20 × 15 cm + presse-étoupes | 1 | Compartiment 230 V séparé | Électronique | ≈ 25 USD | À commander | À compléter |
| Vernis de tropicalisation | 1 | | Protège les cartes de l'air salin | ≈ 10 USD | À commander | À compléter |
| **Sous-total** | | | | **≈ 122 USD ≈ 21 700 FDJ** | | |

## 6. Impression 3D

| Pièce | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| Filament PETG | ≈ 1 kg | Supports (radiateur, ventilateur, capteurs, bouteilles), passe-câbles | ≈ 25 USD ≈ 4 400 FDJ | À commander (imprimante du fablab : À compléter) |
| Filament ASA blanc (option) | ≈ 0,3 kg | Abri ventilé du capteur extérieur (UV) | Inclus dans les imprévus | Option |

## 7. Budget de la maquette

| Groupe | Prix estimé |
|---|---|
| Énergie | ≈ 366 USD |
| Froid | ≈ 376 USD |
| Pièce maquette | ≈ 55 USD |
| Électronique et mesure | ≈ 121 USD |
| Protections, câbles, boîtier | ≈ 122 USD |
| Impression 3D | ≈ 25 USD |
| **Total estimé** | **≈ 1 065 USD ≈ 189 300 FDJ** |
| **Avec 15 % d'imprévus** | **≈ 1 225 USD ≈ 217 700 FDJ** |
| Budget réel (factures) | **À compléter** |

## 8. Pièce réelle (phase 3) : estimation, hors climatiseur et hors pose

| Pièce | Qté | Caractéristiques utiles | Prix estimé | Statut |
|---|---|---|---|---|
| Panneaux ≈ 450 W | 4 | ≈ 1,8 kWc ; Voc ≈ 49 V chacun (fiche à lire) | ≈ 440 USD | À décider avec le partenaire |
| Onduleur hybride 3 kW (MPPT intégré, priorité solaire, entrée réseau) | 1 | Tension PV max compatible avec les chaînes ; consommation à vide ; fonctionnement **sans batterie** possible ou non (fiche à lire) | ≈ 400 USD | À décider |
| Batterie LiFePO4 25,6 V 100 Ah avec BMS | 1 | ≈ 2,5 kWh ; facultative si l'onduleur le permet | ≈ 750 USD | À décider |
| Structure inox/alu, câbles, sectionneur et parafoudre DC, fusibles, disjoncteurs, différentiel, inverseur réseau/onduleur | 1 lot | | ≈ 300 USD | À décider |
| Mesure : ESP32, 2 × PZEM-004T + tores, SHT31 ×2, LED IR, boîtier | 1 lot | | ≈ 50 USD | À commander en phase 3 |
| **Total** | | | **≈ 1 940 USD ≈ 344 700 FDJ** | |
| Climatiseur split inverter 9 000-12 000 BTU/h | 1 | Marque dont le protocole infrarouge est pris en charge par IRremoteESP8266 | Fourni par le partenaire, sinon ≈ 350-600 USD : **À compléter** | — |
| Pose du climatiseur (frigoriste) et de l'installation électrique (électricien) | — | | **À compléter** | — |

## 9. Outillage

Multimètre (calibre 10 A DC), pince ampèremétrique DC si possible, prise wattmètre du commerce
(référence pour le PZEM), thermomètre de référence, balance de cuisine (1 g), fer à souder, pince à
sertir MC4 et cosses, cutter à lame longue + règle métallique (XPS), perceuse, imprimante 3D (PETG).
Disponibilité au fablab : **À compléter**.

## 10. Matériel refusé (et pourquoi)

| Matériel | Pourquoi |
|---|---|
| Module Peltier (« frigo USB », plaque thermoélectrique) | COP ≈ 0,3-0,6 : bien moins bon qu'un compresseur, donnerait une image fausse d'une clim solaire |
| Compresseur nu (Secop, etc.) à monter soi-même | Brasage, tirage au vide et charge de fluide frigorigène : **réservé à un frigoriste qualifié** |
| Glacière « thermoélectrique » ou « à absorption » | Ne fait pas de glace en plein été (Peltier) ou fonctionne mal sur 12 V (absorption) |
| Climatiseur mobile 230 V pour la maquette | Trop puissant (≈ 1 kW) pour une maquette, rejette l'air chaud par une gaine, aucun stockage de froid possible |
| Éthylène glycol (antigel auto) | **Toxique** ; le monopropylène glycol alimentaire fait le même travail |
| Radiateur aluminium avec raccords laiton/cuivre | Corrosion galvanique (mélange de métaux dans le liquide) |
| INA219 | 26 V max et 3,2 A avec son shunt : trop juste pour la glacière |
| ACS712 | Capteur à effet Hall bruité et sensible à la température : moins précis que l'INA226 pour un bilan d'énergie |
| DHT11 / DHT22 pour la pièce | Moins précis et moins stables que le SHT31 (le DHT22 sert seulement dans la simulation Wokwi) |
| Régulateur PWM au lieu du MPPT | Perd une partie de la puissance des panneaux (tension forcée à celle de la batterie), surtout au chaud |
| Batterie au plomb | Vieillit très vite au chaud et supporte mal les décharges profondes |
| Relais à contact travail (NO) pour le réseau | En cas de panne de l'ESP32, le réseau resterait coupé : la batterie se viderait et tout s'arrêterait |
| Relais sur l'alimentation d'un vrai climatiseur (phase 3) | Couper un compresseur en marche l'abîme et contourne ses protections : on passe par l'infrarouge |
| Onduleur « réseau » (injection) pour la phase 3 | Injection sur le réseau de l'EDD à faire autoriser (**À vérifier**) ; s'arrête quand le réseau est coupé |
| PLA pour les pièces imprimées | Ramollit vers 55-60 °C : on utilise du PETG (ASA au soleil) |
