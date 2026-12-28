# Projet E-10 : La batterie de sable

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : le sable peut-il conserver la chaleur du jour pour la restituer la nuit ? Faisabilité
« ambitieuse ». Vigilance : **isolation thermique** et **sécurité liée aux hautes températures**.
Priorité : stocker l'énergie sans dépendre de batteries qui souffrent de la chaleur.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + `docs/`). **Programme écrit le 25/12/2026. Rien de
commandé, rien de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Réservoir** : marmite inox ≈ 20 L (Ø 28 × 30 cm), ≈ 20 kg de sable local lavé et séché (h ≈ 21 cm),
  isolé par 5 cm de couverture **AES** (bio-soluble, jamais de fibre céramique réfractaire) + 5 cm de
  laine de roche, enveloppe d'acier non galvanisé Ø ≈ 50 cm, pieds acier (pas de bois).
- **Chauffage** : fil **Kanthal A1 Ø 1,2 mm** en perles céramique, **2 circuits A et B** (≈ 2,3 m,
  ≈ 2,95 Ω chacun, ≈ 3,1 Ω avec queues froides), 4 couches décalées (A = 1 et 3, B = 2 et 4).
  **Très basse tension continue < 60 V** : alimentation de labo 30 V / 10 A (≈ 295 W) et/ou panneau solaire
  ≈ 330 Wc **sans onduleur ni MPPT**. Pas de 230 V dans le sable.
- **Restitution** : spirale de cuivre recuit Ø 12 mm (≈ 3,6 m dans le sable) + soufflante brushless 12 V
  haute pression (type WS7040) ; pas d'eau ni de vapeur dans le tube ; couvercle jamais étanche (évent).
- **Mesure** : ESP32, 6 thermocouples K gainés à jonction isolée + 6 MAX31855 (T1 à T6), 3 DS18B20, wattmètre
  continu **PZEM-017** + shunt 50 A (RS485), journal CSV sur microSD toutes les 10 s.
- **Sécurité** : double coupure : relais statique (ESP32) **+** contacteur continu commandé par un
  thermostat **REX-C100** indépendant (thermocouple T7, 650 °C à valider) avec auto-maintien ; sectionneur
  continu = arrêt d'urgence ; fusibles gPV 15 A ; terre sur marmite et enveloppe, circuit flottant.
  **Tout essai > 150 °C avec un encadrant.** Jamais de chauffe sans surveillance.
- **Programme** (écrit le 25/12/2026, jamais essayé ; détail : README, rubrique 10) : `firmware/batterie_sable/`, logique pure dans `sable.h`.
  Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrai montage 400 761 octets (30 %), simulation 396 165 octets (30 %) ; tests de la logique réussis. `commanderChauffe()` est la seule fonction qui touche aux relais. **`MODE_SIMULATION true` et `CONSIGNE_MAX 150` doivent rester
  les valeurs publiées** (au-dessus : encadrant). Chauffe réduite dès 560 °C au fil, à zéro à 600 °C (sous les 650 °C du REX-C100). Tests :
  `tests/test_sable.cpp`, exécuté par le compilateur ; **le relancer après toute modification**.

## Chiffres clés (estimations)

`C ≈ 18,35 kJ/K` ; stockage 35 → 300 °C ≈ 1,35 kWh ; `UA ≈ 0,45 W/K` ; `τ ≈ 11,3 h` ; pertes ≈ 120 W à
300 °C ; ≈ 127 °C après 12 h ; charge à 300 °C ≈ 6,3 h (1 circuit, ≈ 1,75 kWh) ; restitution ≈ 220 W au
départ. **Charge solaire** : un seul panneau sur résistance fixe ≈ 1,2-1,3 kWh/jour, donc **≈ 180-200 °C**,
pas 300 °C (deux panneaux nécessaires). Détail : `docs/calculs.md`.

## Budget

≈ 687 USD ≈ 122 000 FDJ (alimentation et panneau prêtés), ≈ 867 USD ≈ 154 000 FDJ (tout acheté), + 15 %
d'imprévus, hors port et douane. Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Budget disponible, matériel du fablab (imprimante PETG, alimentation de labo, panneau, four à 120 °C),
fournisseurs et prix réels à Djibouti, lieu d'essai validé par l'université, présence des encadrants pour les
essais > 150 °C, étiquette du panneau (U_mp, I_mp), dates de présentation.

## Prochaines étapes

1. Commander l'électronique ; essai S0 du programme sur une carte seule ; étalonner (E0).
2. Préparer et caractériser le sable (E1, E2) ; fabriquer le fil (E3) ; petite maquette (E4).
3. Réservoir complet (E5), paliers 150 / 250 / 300 °C (E6, E7), conservation (E8), restitution (E9), solaire (E10).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
