# Fiches d'essais (U-01)

Ces fiches forment le **protocole de mesure écrit avant les essais**, comme le demande le dossier de
présentation. Remplir une fiche par essai : date, conditions météo, montage, mesures, photo dans
`docs/photos/`, conclusion. Ne rien inventer : un essai non fait reste vide.

Règles pour tous les essais :

- Taper `n` suivi du numéro de l'essai (ex. `n A4`) avant de commencer.
- Fichier CSV de la station de mesure gardé pour chaque journée (nom : `AAAA-MM-JJ_essai.csv`), copié
  dans `docs/` ou joint au rapport.
- Une journée de mesure va du lever au lever du soleil suivant (le distillateur produit encore un peu le soir).
- Toujours noter : nébulosité (ciel clair / voilé / nuageux), vent, poussière, heure de nettoyage de la vitre.
- **Aucune eau produite n'est bue** avant l'essai T2 réussi et l'accord écrit d'un encadrant.

## Tableau de suivi

| N° | Essai | Critère de réussite | Statut |
|---|---|---|---|
| M0 | Étalonnage des capteurs et mesure du site | Écarts dans les tolérances ci-dessous | À faire |
| E1 | Consommation et autonomie électrique | ≤ 30 Wh/jour, 48 h sans soleil | À faire |
| A1 | Étanchéité (distillateur simple puis multi-étages) | 0 mL dans la bouteille de distillat (essai de nuit), TDS < 50 mg/L | À faire |
| A2 | Distillateur simple de référence | Production mesurée 3 jours clairs (estimation 0,6-0,9 L/jour), TDS < 50 mg/L | À faire |
| A3 | Un seul étage + réglage de l'alimentation | Production ≥ distillateur simple, pas de sel sur la mèche | À faire |
| A4 | Module 4 étages | ≥ 1,5 L/jour pour 0,25 m², TDS < 50 mg/L | À faire |
| A5 | Endurance 7 jours | Production du 7ᵉ jour ≥ 80 % du 1ᵉʳ (à soleil égal) | À faire |
| B1 | Absorption nocturne du dessiccant (pesée) | Capacité mesurée, comparée à `calculs.md` | À faire |
| B2 | Cycle complet gel de silice (nuit + jour) | Eau recueillie mesurable, ≥ 0,1 L/jour | À faire |
| B3 | Effet du ventilateur | Gain d'eau mesuré (ou absence de gain) comparé à l'énergie du ventilateur | À faire |
| B4 | Composite CaCl₂ / vermiculite | Production comparée au gel ; condensat TDS < 50 mg/L (pas de chlorure entraîné) | À faire |
| T1 | Chaîne de traitement | TDS 30-100 mg/L après calcite, débit ≤ débit max UV | À faire |
| T2 | Analyse de l'eau en laboratoire | Conforme aux valeurs guides de l'OMS | À faire |
| S1 | Campagne saisonnière et comparaison A / B | ≥ 1 semaine de mesures par saison, L/jour et kWh/L des deux volets calculés | À faire |

---

## M0 : étalonnage des capteurs et mesure du site

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** savoir quelle confiance accorder à chaque mesure.
- **Montage :** station de mesure seule, à l'ombre sauf la cellule de référence.
- **Méthode :**
  1. Cellules de charge : tare à vide, puis 3 masses connues (bouteilles pesées sur une balance de cuisine).
  2. DS18B20 et thermocouple : toutes les sondes dans un même bain d'eau, à 2 températures (eau à
     température ambiante et eau chaude), comparées au thermomètre de référence.
  3. SHT31 : les 3 capteurs côte à côte 1 h ; comparer entre eux.
  4. Capteur TDS : eau du robinet et eau minérale, comparées au testeur de poche.
  5. Eau de mer : salinité au réfractomètre (3 prélèvements).
  6. Cellule de référence : comparer à un pyranomètre si l'université en a un (**À compléter**), sinon à
     l'éclairement par ciel clair attendu à midi (≈ 900-1 000 W/m²), en notant l'incertitude.
     Commandes d'étalonnage de la station : README, rubrique 10.
  7. Laisser la station mesurer **3 jours** : température, humidité, éclairement.
- **Critères :** balance ± 2 g ; sondes ± 0,5 °C après correction ; SHT31 ± 3 % HR entre eux ; TDS ± 10 %.

| Mesure | Valeur lue | Valeur de référence | Écart | Correction retenue |
|---|---|---|---|---|
| Cellule A, masse 1 / 2 / 3 | | | | |
| Cellule B, masse 1 / 2 / 3 | | | | |
| DS18B20 n° 1 à 8 (bain froid / chaud) | | | | |
| Thermocouple (bain chaud) | | | | |
| SHT31 n° 1 / 2 / 3 | | | | |
| TDS (robinet / minérale) | | | | |
| Salinité eau de mer (g/L) | | | | |
| Éclairement à midi (W/m²) | | | | |

- **Site (moyennes des 3 jours) :** irradiation ___ kWh/m²/jour ; T max ___ °C ; T min ___ °C ;
  HR nuit ___ % ; humidité absolue nuit ___ g/m³.
- **Conclusion :**

## E1 : consommation et autonomie électrique

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** vérifier le bilan de `calculs.md` § 5 (≈ 27 Wh/jour).
- **Méthode :** INA219 n° 2 sur la sortie du régulateur pendant 48 h ; puis panneau débranché, noter
  combien de temps le système tourne (arrêt à la coupure du BMS ou du régulateur).
- **Mesures :** puissance moyenne ___ W ; énergie par jour ___ Wh ; autonomie sans soleil ___ h ;
  température maximale dans le boîtier ___ °C.
- **Critère :** ≤ 30 Wh/jour, ≥ 48 h d'autonomie, boîtier < 50 °C.
- **Conclusion :**

## A1 : étanchéité

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** prouver qu'aucune eau de mer ne passe dans le distillat **sans évaporation**.
- **Méthode :** de nuit (pas d'évaporation), alimenter le distillateur en eau de mer comme en marche normale
  pendant 2 h ; vitre couverte. Toute eau qui arrive dans la bouteille de distillat est une fuite. Puis mesurer
  le TDS de quelques gouttes passées sur la gouttière (contact avec la saumure ?).
- **Mesures :** volume dans la bouteille de distillat ___ mL ; TDS ___ mg/L ; endroits de fuite repérés : ___
- **Critère :** 0 mL dans la bouteille de distillat.
- **Conclusion :**

## A2 : distillateur simple de référence

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** avoir une **référence mesurée** à laquelle comparer le multi-étages.
- **Méthode :** 3 jours clairs ; production pesée en continu ; TDS du distillat chaque soir.

| Jour | Irradiation (kWh/m²) | Production (L) | L/m²/jour | η (%) | TDS (mg/L) | Remarques |
|---|---|---|---|---|---|---|
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |

- **Estimation (calculs.md) :** 0,6 à 0,9 L/jour (η ≈ 30-40 %).
- **Critère :** production mesurée sur 3 jours, TDS < 50 mg/L.
- **Conclusion :**

## A3 : un seul étage et réglage de l'alimentation

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** valider la mèche, le contact thermique et le débit d'eau de mer avant d'empiler.
- **Méthode :** absorbeur + plaque 2 seulement ; tester 3 débits d'alimentation (≈ 1,5, 2 et 3 fois la
  production) ; observer la mèche le soir (traces de sel ?).

| Débit d'alimentation (L/h) | Production (L/jour) | Saumure (L/jour) | Salinité saumure (g/L) | Sel visible sur la mèche ? |
|---|---|---|---|---|
| | | | | |
| | | | | |
| | | | | |

- **Critère :** production ≥ distillateur simple à soleil égal ; pas de croûte de sel ; débit retenu noté.
- **Conclusion :**

## A4 : module 4 étages

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** mesurer le gain du multi-étages.
- **Méthode :** 3 jours clairs, distillateur simple à côté (même jour, même soleil). Si possible, une
  bouteille par étage. Températures de toutes les plaques toutes les minutes.

| Jour | Irradiation (kWh/m²) | Production totale (L) | η total (%) | GOR (η / η simple du même jour) | T absorbeur max (°C) | T condenseur final max (°C) | TDS (mg/L) |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |
| 2 | | | | | | | |
| 3 | | | | | | | |

- **Estimation (calculs.md) :** 1,6 à 3,4 L/jour, probable ≈ 2,2 L/jour (η ≈ 100 %).
- **Variantes à essayer ensuite :** 3 et 5 étages ; lame d'air 3 et 5 mm ; dernier étage sur le réservoir
  d'eau de mer ou sur un dissipateur.
- **Critère :** ≥ 1,5 L/jour pour 0,25 m² par jour clair ; TDS < 50 mg/L.
- **Conclusion :**

## A5 : endurance 7 jours

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** voir si le sel, la poussière ou les joints font baisser la production.
- **Méthode :** 7 jours de suite, entretien normal (rinçage des mèches le soir, vitre le matin).
- **Mesures :** production chaque jour ___ ; production / irradiation chaque jour ___ ; état des mèches
  et des joints (photos) ___
- **Critère :** rapport production / irradiation du 7ᵉ jour ≥ 80 % de celui du 1ᵉʳ jour.
- **Conclusion :**

## B1 : absorption nocturne du dessiccant

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** mesurer combien d'eau le matériau prend vraiment la nuit, à Djibouti.
- **Méthode :** 200 g de dessiccant séché (étuve ou soleil, pesé sec) étalé dans un bac grillagé posé sur
  la cellule de charge, à l'abri de la pluie et de la rosée directe, de 19 h à 7 h. Noter la masse toutes
  les 10 min et l'humidité de l'air.

| Nuit | Matériau | T moyenne (°C) | HR moyenne (%) | Eau prise (g) | g d'eau / g de dessiccant | Estimation |
|---|---|---|---|---|---|---|
| 1 | Gel de silice | | | | | 0,25-0,30 g/g |
| 2 | Gel de silice | | | | | |
| 3 | CaCl₂ / vermiculite (essai B4) | | | | | ≈ 1 g/g |

- **Critère :** capacité mesurée et comparée aux estimations.
- **Conclusion :**

## B2 : cycle complet avec le gel de silice

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** mesurer l'eau réellement recueillie par jour.
- **Méthode :** 2 kg de gel ; volets ouverts de 19 h à 7 h, fermés de 7 h à 17 h ; pesée du condensat ;
  températures du lit et du condenseur ; HR dans le caisson.
- **Mesures :** eau absorbée la nuit (pesée du lit si possible) ___ g ; eau recueillie ___ mL ;
  T lit max ___ °C ; T condenseur ___ °C ; rapport recueilli / absorbé ___ %.
- **Estimation :** 0,15 à 0,20 L/jour.
- **Critère :** ≥ 0,1 L/jour mesurable sur 3 cycles.
- **Conclusion :**

## B3 : effet du ventilateur

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **Méthode :** alterner une nuit avec ventilateur (≈ 1,2 W), une nuit sans, 3 fois (commande `v 2` : automatique).
- **Mesures :** eau absorbée avec ___ / sans ___ ; énergie du ventilateur ___ Wh.
- **Critère :** gain d'eau mesuré (ou absence de gain) comparé à l'énergie dépensée ; aucun seuil fixé d'avance.
- **Conclusion :** le gain d'eau vaut-il l'énergie dépensée ?

## B4 : composite CaCl₂ / vermiculite (sous encadrement)

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **Méthode :** comme B2 avec 2 kg de composite, bac de rétention dessous.
- **Mesures :** eau recueillie ___ mL/jour ; fuite de saumure ___ mL ; **TDS et chlorures du condensat**
  ___ mg/L (une gouttelette de CaCl₂ entraînée suffit à rendre l'eau salée).
- **Critère :** production comparée au gel de silice ; condensat TDS < 50 mg/L.
- **Conclusion :**

## T1 : chaîne de traitement

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **Méthode :** faire passer 2 L de distillat ; mesurer TDS avant / après chaque cartouche ; mesurer le
  débit à la sortie du module UV-C (éprouvette, chronomètre).
- **Mesures :** TDS entrée ___ ; après charbon ___ ; après calcite ___ mg/L ; débit ___ mL/min ;
  débit maximal du module UV-C (fiche) ___ mL/min.
- **Critère :** TDS final 30-100 mg/L ; débit ≤ débit maximal du module UV-C.
- **Conclusion :**

## T2 : analyse de l'eau en laboratoire

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** seule preuve que l'eau est potable. Laboratoire : **À compléter**.
- **Échantillons :** distillat du volet A après traitement ; condensat du volet B après traitement ;
  flacons stériles fournis par le laboratoire, prélevés selon ses consignes.
- **Paramètres :** bactériologie (E. coli, coliformes), TDS / conductivité, chlorures, sodium, pH, métaux
  (fer, nickel, chrome pour l'inox ; aluminium ; cuivre), turbidité.
- **Critère :** conforme aux valeurs guides de l'OMS pour l'eau de boisson. Même si c'est conforme, la
  consommation reste soumise à l'accord des encadrants.
- **Résultats :** (copie du bulletin sans données personnelles)
- **Conclusion :**

## S1 : campagne saisonnière et comparaison

- **Statut : à faire** (aucun essai réalisé, aucune mesure).
- **But :** répondre à la question du projet : quelle méthode est la plus efficace dans le climat de
  Djibouti, et à quelle saison ?
- **Méthode :** au moins une semaine de mesures en saison fraîche (novembre à mars) et une en saison chaude
  (juin à septembre), les deux volets en même temps.
- **Critère :** ≥ 1 semaine de mesures valides par saison ; L/jour, L/m²/jour et kWh_solaire/L des deux volets calculés et comparés aux estimations.

| Période | Irradiation moyenne | HR nuit | Volet A (L/jour) | Volet A (kWh_sol/L) | Volet B (L/jour) | Volet B (kWh_sol/L) | kWh_élec/L |
|---|---|---|---|---|---|---|---|
| Saison fraîche | | | | | | | |
| Saison chaude | | | | | | | |

- **Conclusion :**
