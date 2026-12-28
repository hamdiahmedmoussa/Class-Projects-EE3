# Projet U-06 : L'éolienne de toit

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Éolienne **à axe vertical** sur le toit, vent de toutes les directions ; **multiplicateur** + générateur
**à aimants permanents** ; **régulateur de charge hybride** qui répartit l'énergie entre batterie et
**usages prioritaires** ; **anémomètre et ESP32** ; rotor à pales imprimées en 3D ou en aluminium.
Fonctions : produire jour et nuit, **se freiner seule par vent violent**, compléter une installation
solaire. Mesures : **vent sur le toit, puissance selon le vent, énergie produite après le coucher du
soleil**. Faisabilité « bonne » (FabLab). Vigilance : **fixation sur le toit, sécurité par vent fort,
campagne de mesure du vent préalable**.

## Statut (19/12/2026)

Conception : dossier complet rédigé (README + docs). **Programme écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte.** Tous les chiffres sont des estimations.

## Décisions prises

- **Ordre** : d'abord la **station de vent** sur le toit (≥ 3 mois, idéal 12) ; décision « on continue /
  on change de toit » si vent moyen < 3,5 m/s. Maquette, banc générateur, électronique et rotor en
  parallèle ; toit **seulement** après essai au sol + accord des services techniques + contrôle des
  ancrages par une personne qualifiée.
- **Rotor** : **Savonius 2 étages** décalés de 90°, D = 1,0 m, H = 1,0 m (A = 1 m²), godets alu 5754
  1 mm (d = 540 mm, recouvrement e = 0,15 d = 81 mm, à confirmer par la maquette E3), 3 flasques alu
  1,5 mm Ø 1,1 m. Cp ≈ 0,15, λ ≈ 0,8 → ≈ 15 tr/min par m/s. Darrieus écarté (vitesse, danger des pales).
  Les « pales imprimées en 3D » = **maquette PETG 1/5** (D = 200 mm) devant un ventilateur + frein de
  Prony.
- **Mécanique** : arbre plein Ø 40 mm (C45 galvanisé) en **porte-à-faux** sur 2 paliers **UCF208**
  espacés de 300 mm ; courroie **HTD 5M 90/15 dents (1:6, provisoire)**, 680-5M-15 ; frein à disque de
  vélo + goupille de blocage pour l'entretien ; mât **88,9 × 4** galvanisé, **basculant**, **3 haubans**
  inox Ø 5 mm fixés à 1,2 m, ancrés à 1,5 m ; bas du rotor à 1,2 m du toit. Cas de survie 40 m/s rotor
  freiné : F ≈ 1 440 N, M ≈ 2 600 N·m.
- **Électrique** : générateur à aimants 12 V 200 W **basse vitesse** (charge dès ≈ 300 tr/min) →
  pont triphasé 35 A → **frein MOSFET IRFB4110 serré par défaut** (grille tirée à 12 V, l'ESP32 desserre
  via PC817 + arrêt d'urgence NF en série) → **INA228** (85 V) → Schottky anti-retour → **régulateur
  hybride** éolien/solaire 12 V (délestage) ← panneau 100 W (INA226) ; batterie **LiFePO4 12,8 V 50 Ah**
  (INA226, fusible 40 A). Jamais de fusible ni d'interrupteur entre générateur et régulateur.
- **À vérifier sur le régulateur** : accepte du continu sur l'entrée éolienne ? tension maxi d'entrée
  (générateur à vide jusqu'à ≈ 73 V) ? profil LiFePO4 ?
- **Seuils du frein** : vent moyen 10 min > 15 m/s, rafale 3 s > 20 m/s, rotor > 250 tr/min (ou λ > 1,5),
  bus > 40 V, batterie > 14,6 V ou > 50 °C. Retour : < 12 m/s pendant 10 min sans rafale > 17 m/s.
  3 survitesses par jour → `DEFAUT` (réarmement manuel).
- **Charges** : prioritaire (LED) coupée à 15 % de SoC (retour 20 %), secondaire (ventilateur) coupée à
  50 % (retour 55 %). SoC par comptage des Ah, recalé à batterie pleine.
- **Nuit** = entre coucher et lever calculés (NOAA simplifié, latitude ≈ 11,6° N) **et** courant du
  panneau < 50 mA ; deux compteurs Wh éolien (jour / nuit).
- **Estimations clés** : P ≈ 0,049 · v³ W (≈ 50 W à 10 m/s, ≈ 85 W à 12 m/s, plafond 85 W) ; énergie
  par an 50 / 98 / 154 kWh pour un vent moyen de 4 / 5 / 6 m/s (Rayleigh) ; consommation propre
  ≈ 0,5 W. **Ne se rembourse pas** (≈ 27 USD/an à 5 m/s) : la valeur du projet = mesures du vent des
  toits et de l'énergie de nuit, comparaison honnête avec le solaire.
- **Relecture 19/12/2026** : calculs refaits en Python, confirmés (Betz : Cp 0,15 ≈ 25 % de 0,593 ; scénario
  défavorable 3 m/s ≈ 19 kWh/an ; > 10 m/s seulement ≈ 0,7 à 11 % du temps selon le site). **Point ouvert** :
  hauteurs du mât (tube 1,8 m, haubans à 1,2 m, bas du rotor à 1,2 m) à coter sur un plan avant de commander
  (`docs/calculs.md`, section 6).
- PETG minimum, **ASA** au soleil ; visserie inox A4, rivets alu ; boîtiers IP65 à l'ombre, vernis.

## Broches prévues (ESP32 DevKit V1)

I²C 21/22 (INA228 0x40 éolien, INA226 0x41 solaire, INA226 0x44 batterie, DS3231 0x68, OLED 0x3C) ;
anémomètre 27 ; girouette 35 ; Hall rotor 34 ; 1-Wire 4 ; frein 25 (HIGH = desserré) ; charge
prioritaire 26 ; secondaire 33 ; bouton 32 ; microSD 18/19/23/5 ; LED 2.

## Programme (écrit le 25/12/2026, jamais essayé sur une carte)

`firmware/eolienne_toit/` : un seul programme, `STATION_SEULE true` pour la campagne de vent (E1-E2). Logique pure dans `vent.h`, `frein.h`
(seuils), `energie.h`, `simulation.h` (fonctions `constexpr`) ; détail et limites : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : éolienne 462 390 octets (35 %), station de vent 459 482 octets (35 %), simulation 409 794 octets (31 %) ; tests de la logique réussis.
Tests : `tests/test_eolienne.cpp`, exécutés par le compilateur (`static_assert`) ; **les relancer après toute modification** de la logique.
Analyse : `logiciel/analyse_vent.py` (Python sans bibliothèque), tests dans `tests/test_analyse_vent.py`.
Pas de Wi-Fi, donc pas de mot de passe : `config.h` est publié. Schéma corrigé : charges branchées **côté régulateur** du shunt batterie.

## Budget

≈ 1 590 USD ≈ 282 400 FDJ (≈ 1 830 USD avec 15 % d'imprévus) ; − 310 USD si batterie et panneau
existent. 1 USD ≈ 177,7 FDJ ; kWh ≈ 0,28 USD ≈ 50 FDJ.

## À compléter (informations de l'équipe)

Toit choisi et accord des services techniques ; état de la dalle et type d'ancrages ; budget réel et qui
paie ; matériel déjà disponible (FabLab : imprimante 3D, poste à souder, perceuse à colonne, tour ;
panneau, batterie) ; fournisseurs et prix à Djibouti ; soudeur qualifié et électricien ; dates ; vent
moyen du Global Wind Atlas au site ; rafales records (Météo Djibouti) ; modèle de régulateur et de
générateur (fiches) ; essais faits.

## Prochaines étapes

1. Faire relire le dossier par les encadrants ; choisir le toit et obtenir l'accord.
2. Commander la station de vent, téléverser avec `STATION_SEULE true`, faire E1 puis lancer E2 au plus tôt.
3. Pendant la campagne : maquette (E3), choix du générateur et du régulateur (lire les fiches), banc E4,
   frein E5, chaîne E7.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
