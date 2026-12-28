# Projet U-04 : Le climatiseur solaire et hybride

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Climatiseur **inverter** alimenté **en priorité par des panneaux solaires**, réseau en appoint ;
**pré-refroidissement** de la pièce à midi ; **stockage de froid sous forme de glace** restitué le soir ;
mesure de l'énergie et des économies. Composants : clim inverter + panneaux, onduleur hybride
solaire/réseau, réservoir de stockage de froid, capteurs de température et de puissance, ESP32. Mesures :
**part de la clim couverte par le solaire, kWh achetés au réseau, température de la pièce**. Faisabilité
« bonne » : d'abord en maquette, puis pièce réelle avec un partenaire. Vigilance : **fluide frigorigène
confié à un frigoriste qualifié**.

## Statut (19/12/2026)

Conception : dossier complet rédigé (README + docs). **Programme de la maquette écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte.** Tous les chiffres sont des estimations.

## Décisions prises

- **Deux étapes** : maquette 12 V (phases 1-2), puis pièce réelle avec un partenaire (phase 3). Glace à
  l'échelle de la pièce = phase 4 optionnelle (≈ 65 kg de glace, groupe froid ≈ 1,4 kW : décidée
  seulement après les mesures).
- **« Clim » de la maquette** : **glacière à compresseur 12 V 30-40 L** du commerce (compresseur type
  Secop BD35F, circuit fermé en usine). Jamais percée ni ouverte. Doit **redémarrer seule après coupure**
  (vérifié en E2).
- **Stockage de froid** : glace encapsulée = 4 bouteilles PET 0,5 L remplies à 75 % (≈ 1,5 kg) dans un
  bac de ≈ 5 kg d'eau + ≈ 25 % de **monopropylène glycol alimentaire** (pas d'éthylène glycol). Bac
  régulé entre −4 et −2 °C pendant la charge.
- **Pièce maquette** : XPS 50 mm, intérieur 60 × 40 × 40 cm, UA ≈ 1,2 W/K, 3 L d'eau comme masse
  thermique (τ ≈ 3 h), charge simulée 5 W (résistance 10 Ω 50 W en MLI, alimentation séparée, fusible
  thermique 72 °C). Boucle d'eau → radiateur **cuivre** 120 mm + ventilateur.
- **Énergie maquette** : 2 × 100 W en parallèle → MPPT 100/20 → LiFePO4 12,8 V 20 Ah (tampon) = bus
  12 V. Réseau : Mean Well LRS-150-12 réglée à **≈ 13,3 V** (corrigé le 19/12 : 12,4 V = LiFePO4 presque vide) → **diode Schottky** → bus : le réseau ne
  fournit que si la batterie descend vers ≈ 12,85 V (≈ 10 %, à régler en E7). **Relais NF** sur l'entrée 230 V : l'ESP32
  l'ouvre pour **interdire** le réseau ; sans ESP32, réseau autorisé.
- **Règle clé** : la glace n'est **jamais** fabriquée avec le réseau. Anti-court-cycle compresseur 5 min
  marche / 5 min arrêt.
- **Mesures** : 3 × INA226 + shunts 20 A/75 mV (0x40 solaire, 0x41 réseau, 0x42 charges ; shunt R100 du
  module retiré), PZEM-004T v3 (kWh achetés, côté 230 V), SHT31 pièce (0x44) et extérieur (0x45),
  5 × DS18B20 (bac, aller, retour, batterie, boîtier), DS3231, OLED.
- **Indicateurs** : part solaire = 1 − E_réseau,DC / E_charges ; kWh achetés (PZEM) ; comparaison aux
  **journées de référence** (E4, réseau seul) en kWh par **degré-heure** (base 25 °C).
- **Bilan honnête** : la glace augmente la consommation totale (≈ 480 Wh/j contre ≈ 330 Wh/j en
  référence, + 45 %) mais l'énergie en plus est solaire ; kWh achetés visés − 70 % au moins. Limite :
  le compresseur tourne presque en continu le jour (COP ≈ 1,2-1,5 à mesurer).
- **Pièce réelle** : split inverter 9 000 BTU/h (étage intermédiaire) ou 12 000 BTU/h (dernier étage),
  ≈ 7 kWh/j estimés ; 4 × 450 W (1,8 kWc) ; onduleur hybride 3 kW priorité solaire + entrée réseau (pas
  d'injection) ; petite LiFePO4 24 V ou aucune si l'onduleur le permet ; **consommation à vide de
  l'onduleur** à surveiller (30-60 W). Pilotage **uniquement par infrarouge** (IRremoteESP8266), jamais
  de relais sur la clim. Pose clim = **frigoriste**, électricité = **électricien**. Inverseur manuel
  réseau/onduleur.
- PETG pour les pièces imprimées, ASA pour l'abri du capteur extérieur.

## Broches prévues (ESP32 DevKit V1, maquette)

I²C 21/22 ; 1-Wire 4 ; PZEM RX2 16 / TX2 17 ; glacière 25 ; relais réseau (NF) 26 ; pompe 27 ;
ventilateur 14 ; résistance 33 ; débitmètre (option) 34 ; bouton 32 ; buzzer 23 ; LED IR 13.

## Programme (maquette écrite le 25/12/2026, jamais essayée sur une carte)

`firmware/clim_maquette/` : logique pure dans `froid.h` (machine à états et seuils), `energie.h`, `indicateurs.h`, `simulation.h`
(fonctions `constexpr`) ; matériel dans `materiel.h` ; détail, règles et limites : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 210 508 octets (92 %), simulation 1 145 512 octets (87 %) ; tests de la logique réussis.
Tests : `tests/test_clim.cpp`, exécutés par le compilateur (`static_assert`, ≈ 2 min) ; **les relancer après toute modification** de la logique.
Ajouts au dossier : journée sans soleil → RESTITUTION à 10 h ; retour du soleil → CHARGE_SOLAIRE ; détection du relais réseau collé.
Le programme ne peut pas couper la charge solaire (alerte seulement). `firmware/clim_piece/` (phase 3, infrarouge) : pas écrit, attend la
marque du climatiseur. `config.h` n'est pas publié ; `MODE_SIMULATION` ne commande aucune sortie.

## Budget

Maquette ≈ 1 065 USD ≈ 189 300 FDJ (≈ 1 225 USD avec 15 % d'imprévus). Pièce réelle ≈ 1 940 USD hors
clim et pose. 1 USD ≈ 177,7 FDJ ; kWh ≈ 0,28 USD ≈ 49,8 FDJ.

## À compléter (informations de l'équipe)

Budget réel et qui paie ; matériel déjà au fablab (panneaux ? imprimante 3D ?) ; fournisseurs et prix à
Djibouti ; dates ; partenaire et pièce pour la phase 3 ; frigoriste et électricien ; source sur la part de
la clim dans la consommation des ménages ; normales climatiques ; essais faits.

## Prochaines étapes

1. Faire relire le dossier par les encadrants.
2. Choisir la glacière (redémarrage automatique, compresseur, prix) et commander le matériel de mesure.
3. Essai E0 (simulation sur un ESP32 seul) pendant l'attente du matériel, puis E1, E7, E2, E3 dans cet ordre.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
