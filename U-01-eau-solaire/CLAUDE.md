# Projet U-01 : L'eau par le soleil, de la mer et de l'air

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Comparer deux procédés solaires : **distillateur multi-étages** pour l'eau de mer (côte) et **dessiccant**
qui capte l'humidité la nuit et la rend au soleil le jour (intérieur). Mesurer litres/jour, kWh/L et
salinité ; filtrer, désinfecter (UV) et reminéraliser. Faisabilité « bonne », quelques litres par jour et
par module. Vigilance : qualité sanitaire, étanchéité.

## Statut (11/12/2026, relu deux fois le 19/12/2026 : calculs refaits et justes, masse du module ≈ 13-15 kg, doublement de p_sat tous les 12-16 °C, lame d'air 4 mm depuis la mèche)

Conception : dossier complet rédigé (README + docs). **Programme écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte.** Tous les chiffres sont des estimations.

## Décisions prises

- **Volet A** : module multi-étages passif à chaleur localisée, **0,25 m²**, 5 tôles **inox 316L 0,5 mm**
  (absorbeur noir + 3 étages intermédiaires + condenseur final), **mèches** sous les plaques 1 à 4, lames
  d'air de **4 mm**, vitre trempée 4 mm, incliné 12-15° au sud. Dernier condenseur refroidi par le réservoir
  d'eau de mer ou un dissipateur à l'ombre. Un **distillateur simple de 0,25 m²** sert de référence.
- Alimentation en eau de mer **par gravité** (flotteur + goutteurs), débit **≥ 2 × production** (sinon sel).
- **Volet B** : caisson vitré de 0,5 m², **2 kg de gel de silice** d'abord, puis composite **CaCl₂ /
  vermiculite** (sous encadrement). Volets manuels d'abord. Condenseur à ailettes à l'ombre.
- **Mesures** : ESP32 ; 3 × SHT31 (2 bus I²C) ; 8 × DS18B20 silicone ; MAX31855 + thermocouple K
  (absorbeur) ; **pesée continue** de l'eau (cellule 5 kg + HX711, × 2) ; TDS analogique pour le distillat,
  réfractomètre pour l'eau de mer ; cellule PV de référence + INA219 pour l'éclairement ; INA219 pour la
  consommation ; DS3231 ; CSV sur microSD.
- **Énergie** : panneau 10 W + régulateur + **LiFePO4 12,8 V 6 Ah** dans un boîtier IP65 à l'ombre ;
  USB secteur pendant les premiers essais.
- **Traitement** : sédiments 5 µm → charbon → calcite → LED **UV-C** à passage. Eau **jamais bue** avant
  analyse de laboratoire conforme (essai T2) **et** accord des encadrants.
- Refusés : PLA, PETG près de l'absorbeur, polystyrène près du chaud, aluminium nu dans l'eau de mer,
  silicone acétique, gel de silice bleu au cobalt, DHT22, débitmètre à turbine, LiPo / Li-ion, plexiglas.

## Chiffres clés (estimations, voir docs/calculs.md)

- Soleil ≈ 6 kWh/m²/jour (à mesurer). Chaleur latente ≈ 2,4 MJ/kg (0,67 kWh/L).
- Simple : ≈ 0,6-0,9 L/jour. Multi-étages : 1,6-3,4 L/jour, probable ≈ 2,2 L/jour (η ≈ 100 %).
  Objectif ≥ 1,5 L/jour, TDS < 50 mg/L.
- Gel de silice : ≈ 0,15-0,20 L/jour ; CaCl₂ : ≈ 0,4-0,6 L/jour. Limite : condenseur chaud (≈ 40 °C).
- Instrumentation ≈ 27 Wh/jour. Budget ≈ 747 USD ≈ 133 000 FDJ (≈ 859 USD avec 15 % d'imprévus).

## Broches ESP32 prévues

I²C 1 : 21/22 (SHT31 0x44 et 0x45, INA219 0x40 et 0x41, DS3231). I²C 2 : 16/17 (SHT31 0x44).
1-Wire : 4 (4,7 kΩ). SPI 18/19/23 ; CS SD = 5, CS MAX31855 = 13. HX711 : 26/27 et 32/33.
TDS : 34. Batterie : 35 (pont 100 k / 27 k). Ventilateur (MOSFET) : 25. Réservé vérin : 14.

## Programme (écrit le 25/12/2026, jamais essayé sur une carte)

`firmware/station_eau/` : logique pure dans `physique.h`, `bilan.h`, `surveillance.h`, `simulation.h` (fonctions `constexpr`) ; matériel
dans `materiel.h`, carte SD dans `enregistrement.h` ; détail et choix : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 437 818 octets (33 %), simulation 384 726 octets (29 %) ; tests de la logique réussis.
Tests : `tests/test_station.cpp`, exécutés par le compilateur (`static_assert`) ; **les relancer après toute modification** de la logique.
Pas de Wi-Fi, donc pas de mot de passe : `config.h` est publié. Journée de mesure : 6 h à 6 h. Mesure absente = `ABSENT` (NaN), jamais 0.

## Prochaines étapes

1. Faire valider le protocole (docs/essais.md) par les encadrants ; obtenir l'autorisation du lieu d'essai.
2. Demander à l'équipe : budget, inventaire du fablab (imprimante 3D, cisaille, pyranomètre), fournisseurs
   et prix réels à Djibouti (verre trempé, inox 316L), laboratoire d'analyse de l'eau, dates.
3. Commander l'instrumentation ; essayer le programme en simulation sur un ESP32 seul (étape 1 du plan).
4. Station réelle + essai M0, puis distillateur simple (A1, A2).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
