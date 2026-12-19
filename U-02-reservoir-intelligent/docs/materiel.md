# Matériel du projet U-02 (nomenclature)

- Tous les prix sont des **estimations** (prix en ligne courants, en dollars, convertis à 1 USD ≈ 177,7 FDJ),
  frais de port et de douane **non compris**. Les prix réellement payés et les fournisseurs utilisés à
  Djibouti seront notés dans la colonne « Prix payé » à la réception.
- Statut de chaque ligne : **À commander** tant que l'équipe n'a pas confirmé ce qui existe déjà au fablab
  ou à l'université (**À compléter** : inventaire du fablab).
- Où acheter : quincailleries et magasins de plomberie de Djibouti pour les réservoirs, tuyaux et
  raccords (lourds et encombrants : à acheter sur place) ; commande en ligne pour l'électronique. Aucun
  fournisseur précis n'est encore choisi (**À compléter**).
- Avant de commander la pompe et le panneau : relire leurs fiches techniques avec les critères de
  `calculs.md` (paragraphes 2 et 4).

## 1. Énergie — ≈ 115 USD ≈ 20 400 FDJ

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| Panneau solaire de la pompe | Monocristallin « 12 V » 100 W | 1 | Vmp ≈ 18 V, Imp ≈ 5,5 A, Voc ≈ 22 V, Isc ≈ 5,9 A ; cadre alu, boîte de jonction IP67 | Alimente la pompe en direct | ≈ 55 USD | À commander | À compléter |
| Panneau de l'électronique | Monocristallin 20 W | 1 | Vmp ≈ 18 V | Recharge la petite batterie | ≈ 15 USD | À commander | À compléter |
| Régulateur de charge | PWM 10 A avec réglage **LiFePO4** (ou profil « utilisateur ») | 1 | Sortie « charge » avec coupure basse tension | Charge et protège la batterie | ≈ 10 USD | À commander | À compléter |
| Batterie de l'électronique | LiFePO4 12,8 V 6 Ah avec BMS intégré | 1 | 77 Wh ; BMS avec coupure en température si possible | Électronique la nuit (≈ 3,5 jours) | ≈ 35 USD | À commander | À compléter |

## 2. Pompe et hydraulique — ≈ 330 USD ≈ 58 600 FDJ

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| Pompe solaire | Pompe DC **sans balais** immergée « solaire » 12-24 V | 1 | ≈ 50-80 W ; ≥ 15 L/min à 5 m (courbe du fabricant) ; hauteur max ≥ 10 m ; **tension max ≥ 30 V** ; sortie ½" ou ¾" | Monte l'eau | ≈ 60 USD | À commander | À compléter |
| Réservoir haut | Citerne PEHD **opaque** 200 L, avec couvercle vissé | 1 | Qualité alimentaire si possible ; noter le diamètre et la hauteur réels | Stocke l'eau en hauteur | ≈ 80 USD | À commander | À compléter |
| Cuve basse | Fût ou citerne 200 L | 1 | Opaque, avec couvercle | Réserve d'aspiration, retour de la boucle fermée | ≈ 40 USD | À commander | À compléter |
| Support du réservoir | Support de citerne du commerce ou structure en cornières acier galvanisé, 3 m | 1 | Charge admissible ≥ 430 kg (coefficient 2) + vent ; **validé par un encadrant** | Met le réservoir en hauteur | ≈ 100 USD (très incertain) | À compléter (emplacement existant possible) | À compléter |
| Plomberie | Tuyau PE 25 mm PN10 (≈ 15 m), raccords à compression, 2 vannes ¼ de tour, clapet anti-retour, crépine, traversées de cuve (passe-parois) × 3, ruban PTFE | — | Diamètre intérieur ≥ 20 mm (pertes de charge) | Circuit d'eau, trop-plein, distribution | ≈ 40 USD | À commander | À compléter |
| Bidons du banc | Bidons ou jerricans de 30 L | 2 | Opaques | Banc de table (étape 4) | ≈ 10 USD | À commander (peut-être disponibles) | À compléter |

## 3. Électronique — ≈ 61 USD ≈ 10 800 FDJ

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32 DevKit V1 (ESP32-WROOM-32) | 1 | Wi-Fi, I²C, ADC1 sur GPIO 32-39, interruptions | Mesure, décide, page web | ≈ 8 USD | À commander | À compléter |
| Capteur de niveau | **JSN-SR04T** (ou AJ-SR04M), sonde étanche sur câble | 1 | 25-450 cm, zone morte ≈ 20-25 cm, 5 V, mode TRIG/ECHO | Niveau du réservoir | ≈ 8 USD | À commander | À compléter |
| Débitmètres | **YF-S201** (½") | 2 | ≈ 1-30 L/min, ≈ 450 imp/L (à étalonner), 5 V | n°1 : eau pompée ; n°2 : eau distribuée | ≈ 2 × 5 = 10 USD | À commander | À compléter |
| Flotteurs | Interrupteur à flotteur à contact sec (réversible NO/NF), câble 1-2 m | 2 | Contact ≈ 0,5 A (à vérifier) | Haut : réservoir plein ; bas : cuve basse vide (sécurité câblée) | ≈ 2 × 3 = 6 USD | À commander | À compléter |
| Mesure électrique | Module **INA226** + shunt externe **10 A / 75 mV** | 1 | Bus 0-36 V, I²C 0x40, 16 bits | Tension, courant, puissance de la pompe ; tension à vide du panneau | ≈ 5 + 6 = 11 USD | À commander | À compléter |
| Relais | Module relais 1 canal **30 A**, bobine 5 V, optocoupleur, déclenchement **niveau haut** | 1 | Contact 30 A / 30 V DC (vérifier la tenue en continu) | Marche / arrêt de la pompe | ≈ 5 USD | À commander | À compléter |
| Horloge | DS3231 + pile CR2032 | 1 | I²C 0x68, ± 2 ppm | Heure des bilans et des fenêtres de nuit | ≈ 3 USD | À commander | À compléter |
| Température | DS18B20 étanche (câble 1 m) | 1 | −55 à +125 °C, ± 0,5 °C | Correction de la vitesse du son | ≈ 3 USD | À commander | À compléter |
| Écran | OLED SSD1306 0,96" I²C | 1 | 0x3C | Affichage sur le boîtier | ≈ 4 USD | À commander | À compléter |
| Convertisseur 5 V | Abaisseur (buck) 12 V → 5 V, 2-3 A (type MP1584 ou LM2596) | 1 | Entrée jusqu'à ≈ 28-40 V | Alimente l'ESP32, les capteurs, le relais | ≈ 3 USD | À commander | À compléter |

## 4. Protections, câbles, boîtier — ≈ 85 USD ≈ 15 100 FDJ

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| Protections | Sectionneur DC (≥ 16 A, ≥ 50 V DC) ; 2 porte-fusibles + fusibles 15 A et 3 A ; diode TVS **5KP24A** ; buzzer + LED | — | Coupure manuelle, surintensité, surtension | Sécurité du circuit | ≈ 25 USD | À commander | À compléter |
| Câblage solaire | Câble solaire 4 mm² rouge + noir (≈ 2 × 10 m) + 2 paires de connecteurs **MC4** | — | Résistant aux UV, détrompé | Panneau → boîtier → pompe | ≈ 25 USD | À commander | À compléter |
| Boîtier | Boîtier **IP65** ≈ 250 × 200 × 100 mm, presse-étoupes M16/M20, membrane respirante (aérateur IP65) | 1 | Plastique ABS/PC blanc ou gris clair | Protège l'électronique | ≈ 20 USD | À commander | À compléter |
| Petit matériel | Plaque à souder, borniers à vis, résistances (10 k, 20 k, 4,7 k, 100 k, 22 k), câble 4 conducteurs pour les capteurs, gaine thermorétractable, vernis de protection des cartes, graisse diélectrique, visserie **inox** | — | | Montage propre et durable | ≈ 15 USD | À commander | À compléter |

## 5. Impression 3D — ≈ 12 USD ≈ 2 100 FDJ

| Pièce | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| Filament **PETG** 1,75 mm, blanc (moins chaud au soleil) | ≈ 0,5 kg | Bride du capteur ultrasons, supports des flotteurs et des débitmètres, pare-soleil du boîtier | ≈ 12 USD | À commander (imprimante du fablab : **À compléter**) |

## Budget

| Groupe | USD | FDJ |
|---|---|---|
| 1. Énergie | 115 | ≈ 20 400 |
| 2. Pompe et hydraulique | 330 | ≈ 58 600 |
| 3. Électronique | 61 | ≈ 10 800 |
| 4. Protections, câbles, boîtier | 85 | ≈ 15 100 |
| 5. Impression 3D | 12 | ≈ 2 100 |
| **Total estimé** | **≈ 603** | **≈ 107 200** |
| **Avec 15 % d'imprévus** | **≈ 693** | **≈ 123 200** |
| Total réel (factures) | À compléter | À compléter |

## Outillage nécessaire

| Outil | Usage | Disponible ? |
|---|---|---|
| Multimètre avec calibre 10 A DC | Tensions, courants, polarités | À compléter |
| Pince ampèremétrique DC (si possible) | Courant de la pompe sans couper le circuit | À compléter |
| Fer à souder, étain, pompe à dessouder | Électronique | À compléter |
| Pince à sertir MC4 (et clés de démontage) | Connecteurs solaires | À compléter |
| Perceuse, scies cloches (25-32 mm) | Passe-parois dans les cuves | À compléter |
| Imprimante 3D compatible PETG (plateau chauffant ≥ 80 °C) | Pièces imprimées | À compléter |
| Seau gradué 10 L, éprouvette 1 L, chronomètre, balance | Étalonnages, fuites | À compléter |
| Échelle stable | Montage du réservoir (toujours à deux) | À compléter |

## Matériel à éviter

| Pièce | Pourquoi |
|---|---|
| Pompe 12 V « simple » (tension max 13-14 V) branchée directement sur le panneau | La tension à vide du panneau (≈ 22 V) la détruirait |
| Pompe à membrane à balais (type pompe de camping-car) | Balais qui s'usent, bruit ; tolère la marche à sec mais vieillit vite en usage quotidien |
| Onduleur + pompe 220 V | Le projet est « sans onduleur » ; pertes, coût, pannes au chaud |
| Batterie au plomb pour l'électronique ou pour la pompe | Durée de vie fortement réduite par la chaleur ; lourde |
| Batterie Li-ion 18650 « nue » (sans BMS) | Risque d'incendie en cas de surcharge ou de court-circuit, surtout au chaud |
| HC-SR04 (non étanche) dans le réservoir | Détruit par l'humidité ; seulement pour la simulation Wokwi |
| Capteur de niveau à électrodes nues ou bande résistive | Corrosion, dépôts, pollution de l'eau |
| INA219 pour la pompe | 26 V max (trop juste face à Voc ≈ 22 V + pointes) et 3,2 A avec son shunt |
| Module relais 10 A « bleu » (SRD-05VDC) | Contact limité à ≈ 10 A / 30 V DC : marge trop faible pour un moteur en continu |
| Module relais à déclenchement niveau bas commandé en 3,3 V | Peut rester collé (le 3,3 V ne suffit pas à éteindre l'optocoupleur alimenté en 5 V) |
| Relais statique DC « SSR-25DD » à bas prix | Nombreuses contrefaçons ; chute de tension et échauffement |
| Réservoir translucide | La lumière fait pousser les algues |
| Pièces en PLA | Ramollit vers 55-60 °C : déformé au soleil de Djibouti |
| Tuyau souple d'arrosage fin (13 mm) | Pertes de charge trop fortes (calculs, paragraphe 1) |
