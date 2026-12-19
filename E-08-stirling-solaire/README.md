# E-08 · Le moteur Stirling solaire

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** peut-on produire de l'électricité solaire sans aucun panneau photovoltaïque ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** au point focal de la parabole, la température peut dépasser **1 000 °C** (estimation) et
> la lumière concentrée (≈ 220 kW/m², ≈ 270 soleils) brûle la peau en moins d'une seconde ; **un miroir de
> l'antenne éblouit comme le soleil** et peut blesser la rétine sans douleur. **Aucun essai au soleil
> concentré sans la présence d'un encadrant, sans lunettes ou masque de soudage de teinte 10 au minimum
> (la teinte 5 ne suffit pas) et sans zone interdite balisée autour du foyer** (rubrique 13).

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement)
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation)
12. [Essais](#12-essais) (fiches : [`docs/essais.md`](docs/essais.md))
13. [Sécurité](#13-sécurité)
14. [Coût, énergie et impact](#14-coût-énergie-et-impact)
15. [Entretien et durabilité](#15-entretien-et-durabilité)
16. [Résultats et conclusion](#16-résultats-et-conclusion)
17. [Journal d'avancement](#17-journal-davancement)
18. [Références et licences](#18-références-et-licences)

## 1. Fiche d'identité

| | |
|---|---|
| Code | **E-08** |
| Titre | Le moteur Stirling solaire |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Ambitieuse** : le moteur demande un usinage précis du piston et de son étanchéité ; une **première version de démonstration, à faible puissance**, est visée |
| Points de vigilance (dossier) | **Étanchéité du moteur** ; **protection des yeux près du point focal** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 965 USD ≈ 171 500 FDJ ; ≈ 1 110 USD ≈ 197 200 FDJ avec 15 % d'imprévus, **frais de port, de douane et d'usinage extérieur non compris** (rubrique 7) ; ≈ 20 USD de moins si l'antenne est récupérée gratuitement |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Parabole recouverte de miroirs, monture, mesure de la température et de la puissance au foyer | À faire |
| 2 | Fabrication du moteur Stirling en atelier, essais d'étanchéité et de frottement | À faire |
| 3 | Moteur sur banc, chauffé par une flamme : vitesse, diagramme pression-volume, puissance | À faire |
| 4 | Générateur et charge électrique : courbe de puissance | À faire |
| 5 | Moteur au foyer de la parabole : électricité solaire, bilan et rendements | À faire |
| 6 | Suivi automatique du soleil | À faire (bonus) |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Le **cycle de Stirling** (1816) est au programme de thermodynamique : un gaz enfermé, chauffé d'un côté et
refroidi de l'autre, fournit du travail. En théorie, son rendement peut atteindre celui de **Carnot**, le
plus grand possible entre deux températures. En pratique, un petit moteur construit en atelier en est très
loin. Ce projet **mesure cet écart** : il chauffe le moteur avec le soleil concentré par une antenne
parabolique récupérée et mesure, étape par étape, où passe l'énergie (miroirs, tête chaude, cycle,
générateur).

Pour qui : les étudiants (thermodynamique, transferts thermiques, machines électriques, mesures), les
journées portes ouvertes de l'université et les élèves du secondaire.

### Pourquoi à Djibouti

- **Beaucoup de soleil direct.** Djibouti (≈ 11,6° nord) reçoit un rayonnement direct élevé une grande
  partie de l'année ; les cartes du Global Solar Atlas (Banque mondiale, Solargis) donnent un ordre de
  grandeur de l'ordre de **2 000 kWh/m² par an** de rayonnement direct (valeur **à vérifier** sur l'atlas
  pour le lieu exact des essais). Un concentrateur n'utilise **que** le rayonnement direct : la brume et
  la poussière de l'été (vent chaud et poussiéreux, le khamsin) le réduisent nettement.
- **L'électricité est chère** : ≈ 28 cents de dollar le kWh en 2022 (Africa Energy Portal), contre
  ≈ 5 cents en Éthiopie. Le dossier de la promotion fixe comme priorité de produire l'énergie sur place.
- **Des antennes paraboliques sont abandonnées** sur les toits avec le passage à d'autres modes de
  réception : elles sont un concentrateur gratuit (disponibilité réelle à compléter).
- **La chaleur pèse sur la conception** : air ambiant de 35 à 45 °C l'été, donc côté froid du moteur plus
  chaud et rendement plus faible qu'en Europe (rubrique 6) ; pièces imprimées en **PETG** (le PLA
  ramollit vers 55-60 °C), et seulement loin de la tête chaude. Poussière (miroirs à nettoyer, pertes
  mesurées) et air salin (inox, argenture des miroirs à protéger) : rubrique 15.

### Ce qui existe déjà

| Existant | Principe | Ce qu'on en retient |
|---|---|---|
| **Systèmes parabole-Stirling** industriels (Stirling Energy Systems « SunCatcher » 25 kW, essais à Sandia, États-Unis) | Grande parabole à facettes + moteur Stirling à hydrogène sous pression | Record de rendement solaire → électricité d'environ **31 %** (2008). Preuve que le principe est le meilleur en rendement, mais coûteux : l'entreprise a cessé ses activités en 2011, concurrencée par la baisse du prix du photovoltaïque |
| Moteurs Stirling « jouets » vendus en kit (lampe à alcool, petit générateur et LED) | Moteur gamma ou bêta à air, cylindre en verre | Bon moteur de référence pour valider la chaîne de mesure (plan B, rubrique 5) ; puissance de l'ordre de 0,1 W |
| Moteurs à air chaud d'amateurs et ouvrages de J. R. Senft | Moteurs gamma usinés au tour, pistons en graphite ou en fonte rodés | Méthodes d'usinage et d'étanchéité reprises ici |
| Fours et concentrateurs solaires faits d'antennes recouvertes de miroirs | Antenne offset + petits miroirs collés | La concentration marche ; peu de mesures publiées de la puissance au foyer |

**Apport du projet :** une chaîne complète **mesurée** (puissance au foyer par calorimètre, température de
la tête chaude, diagramme pression-volume du cycle, puissance à l'arbre, puissance électrique) avec un
bilan d'énergie chiffré, au lieu d'une simple démonstration « ça tourne ».

## 3. Objectif et cahier des charges

**Objectif :** produire de l'électricité avec un moteur Stirling à air, construit en atelier et chauffé par
une antenne parabolique recouverte de miroirs, puis mesurer la température au point focal, la vitesse du
moteur, la puissance électrique et le rendement réel de chaque étape.

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Température au point focal (cible noire, moteur absent) | ≥ 500 °C mesurés (estimation : 700 à 1 000 °C selon la cible) | E2 |
| X2 | Puissance concentrée au foyer | ≥ 120 W pour ≈ 800 W/m² de rayonnement direct (estimation ≈ 210 W) ; rendement optique ≥ 33 % (120 W / 360 W reçus) | E3 |
| X3 | Tenue de visée | Tache maintenue sur la tête chaude ; intervalle de recalage manuel mesuré (estimation : 2 à 3 min) | E4 |
| X4 | Étanchéité du piston moteur | Cylindre bouché : descente du piston sous son poids ≥ 60 s sur 20 mm (jeu diamétral ≤ ≈ 0,06 mm) ; cylindre ouvert : il glisse librement | E6 |
| X5 | Fonctionnement sur flamme | Démarrage seul (après une impulsion à la main) et rotation ≥ 10 min | E9 |
| X6 | Vitesse de rotation | 300 à 800 tr/min en charge ; alarme au-delà de 1 200 tr/min | E9, E14 |
| X7 | Diagramme pression-volume | Boucle mesurée, travail indiqué calculé en J par cycle (estimation 0,15 à 0,4 J) | E10 |
| X8 | Puissance électrique au soleil | **≥ 0,3 W** (minimum : LED allumée) ; objectif **1 W**. Estimation : 0,15 à 1,3 W, centrale ≈ 0,65 W : le minimum n'est **pas garanti** | E13, E14 |
| X9 | Températures | Tête chaude **≤ 500 °C** en service ; côté froid ≤ 70 °C ; pièces PETG ≤ 60 °C | E9, E14 |
| X10 | Bilan et rendements | Rendements optique, moteur, générateur et global calculés et comparés au rendement de Carnot | E15 |
| X11 | Sécurité | Défocalisation (rotation de la parabole hors du soleil, housse en secours) en < 10 s ; alarme sonore si tête chaude > 500 °C | E14 |
| X12 | Démonstration | ≥ 15 min de fonctionnement continu devant les enseignants | E16 |

**Contraintes :**

- Budget : à compléter (le dossier indique une marge suffisante pour au moins onze projets).
- Taille : antenne offset de ≈ 80 à 90 cm (dimension exacte à compléter) ; tête moteur portée par le bras
  ≤ 3 kg (estimation actuelle ≈ 2,5 kg avec le volant).
- Climat : chaleur (côté froid, PETG), poussière (miroirs), sel (inox, argenture), vent (prise au vent de
  la parabole) : rubriques 6 et 15.
- Sécurité : point focal, incendie, brûlures, pièces tournantes (rubrique 13).
- Délai : à compléter. Le moteur dépend de l'accès à un **tour** (à compléter).

## 4. Principe de fonctionnement

### En une image

```
 Soleil ──► parabole + miroirs ──► tache de lumière ──► tête chaude du moteur (300-500 °C)
                                                           │
                         air poussé du chaud au froid par le déplaceur
                                                           │
             piston moteur ──► vilebrequin + volant ──► courroie ──► générateur ──► LED / charge
                                                           │
                                        côté froid refroidi par l'eau (35-60 °C)
```

### Étape par étape

1. **Concentrer.** La parabole renvoie tous les rayons parallèles du soleil vers un même point, le
   **foyer**. Sur une antenne **offset** (la plus courante), le foyer est à l'endroit où était la tête de
   réception (LNB), au bout du bras, **hors du faisceau** : le moteur ne fait donc pas d'ombre aux miroirs.
   Les petits miroirs plats collés sur l'antenne font chacun une tache de leur taille ; toutes les taches
   se superposent au foyer.
2. **Absorber.** Le fond de la **tête chaude** (un tube inox fermé, peint en noir haute température)
   reçoit la tache et s'échauffe. Une partie de la chaleur repart par rayonnement et par l'air ; le reste
   entre dans le gaz.
3. **Le cycle de Stirling.** Dans le moteur, une quantité d'air fixe est déplacée sans cesse entre la zone
   chaude et la zone froide par le **déplaceur** (un cylindre léger qui ne fait pas de travail). Air
   chaud → pression haute → l'air pousse le **piston moteur** ; air froid → pression basse → le piston
   revient. Le déplaceur est **en avance de 90°** sur le piston moteur : le gaz est chauffé avant de se
   détendre et refroidi avant d'être comprimé.
4. **Tourner.** Les deux bielles attaquent un même vilebrequin ; un **volant** lisse la rotation.
5. **Produire de l'électricité.** Une courroie entraîne un petit **moteur à courant continu** utilisé en
   génératrice ; il alimente une charge réglable (résistances, LED) à travers un capteur de puissance.

Le moteur est de type **gamma** : le déplaceur et le piston moteur sont dans deux cylindres séparés, reliés
par un petit tube. Le piston moteur travaille **du côté froid**, ce qui permet un ajustage serré sans
problème de dilatation.

### Les formules utiles

- **Puissance reçue par la parabole :** `P_sol = DNI × A`, avec DNI le rayonnement direct (W/m²) et A la
  surface d'ouverture (m²).
- **Puissance au foyer :** `P_foyer = P_sol × ρ × τ_couv × γ × s`, avec ρ la réflectivité des miroirs,
  τ_couv la part de l'antenne couverte de miroirs, γ la part de lumière qui tombe sur la cible
  (interception) et s le facteur d'encrassement (poussière).
- **Pertes de la tête chaude :** rayonnement `ε σ A (T⁴ − T_amb⁴)` (σ = 5,67 × 10⁻⁸ W/m²/K⁴), convection
  `h A (T − T_amb)`, conduction dans la paroi `k S ΔT / L`.
- **Rendement de Carnot :** `η_C = 1 − T_f / T_c` (températures en kelvins). Avec un gaz à 350 °C
  (623 K) et un côté froid à 60 °C (333 K) : η_C ≈ 47 %.
- **Travail indiqué d'un cycle** (aire de la boucle pression-volume) : `W = ∮ p dV`, puissance indiquée
  `P_ind = W × f` (f en tours par seconde). Dans un moteur gamma, seul le piston moteur change le volume
  total : `dV = A_piston × dx_piston`.
- **Estimation de la puissance (formule de West) :** `P ≈ F_W × p_moy × f × V_p × (T_c − T_f)/(T_c + T_f)`,
  avec F_W ≈ 0,25 pour un bon moteur (moins pour un moteur d'atelier), p_moy la pression moyenne
  (≈ 101 kPa ici, moteur à air non pressurisé) et V_p le volume balayé par le piston moteur.
- **Puissance à l'arbre** (frein de Prony) : `P_arbre = (F₁ − F₂) × r × ω`.
- **Rendements :** optique `η_opt = P_foyer / P_sol` ; moteur `η_m = P_arbre / Q_entrée` ;
  générateur `η_g = P_élec / P_arbre` ; global `η = P_élec / P_sol`.

### Schéma bloc

```
 ENTRÉES                     TRAITEMENT                                   SORTIES
 Rayonnement direct ─► Parabole + miroirs ─► Tête chaude ─► Cycle Stirling ─► Arbre ─► Génératrice ─► Puissance électrique
 Eau de refroidissement ──────────────────────────────► Côté froid ─► chaleur rejetée (mesurée)
 Visée (à la main, puis automatique en bonus)

 MESURE (ESP32) : températures (foyer, tête chaude, eau entrée/sortie, côté froid, air),
 vitesse, pression + angle du vilebrequin (diagramme p-V), tension et courant produits,
 estimation du rayonnement direct ─► carte microSD (CSV) + écran + liaison USB
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Option retenue | Pourquoi |
|---|---|---|---|---|
| Concentrateur | Antenne offset récupérée ; antenne à foyer central (grande antenne bande C) ; lentille de Fresnel de rétroprojecteur ; miroir cylindro-parabolique | Promis dans le dossier, coût, sécurité, ombre du récepteur | **Antenne offset ≈ 80-90 cm récupérée** | C'est ce que le dossier promet ; gratuite ou presque ; le foyer est hors du faisceau (pas d'ombre) ; le bras de la LNB indique déjà la position du foyer. Une antenne à foyer central plus grande est acceptée si elle est disponible (plus de puissance, mais récepteur dans le faisceau) |
| Surface réfléchissante | Mosaïque de miroirs en verre 20 × 20 mm ; film adhésif miroir ; mylar aluminisé ; tôle d'aluminium poli ; miroir acrylique | Réflectivité, précision, tenue au sable, à la chaleur et au sel | **Mosaïque de miroirs en verre** collée au silicone neutre | Bonne réflectivité durable (≈ 0,85) ; chaque petit miroir plat suit la courbure ; se nettoie sans rayer. Film et mylar : se froissent, rayent et vieillissent au soleil ; acrylique : se déforme à la chaleur |
| Type de moteur | Alpha (2 pistons) ; bêta (piston + déplaceur dans le même cylindre) ; **gamma** ; moteur à faible écart de température ; piston libre ; thermoacoustique | Facilité d'usinage, étanchéité, documentation | **Gamma** | Un seul joint précis (le piston moteur, côté froid) ; le déplaceur n'a pas besoin d'être étanche ; nombreux exemples d'atelier. Alpha : un piston chaud à étancher. Bêta : alignement plus précis. Faible écart : inadapté à 400 °C |
| Étanchéité du piston moteur | Piston en graphite ou en fonte rodé dans un tube acier rodé ; seringue tout verre ; piston aluminium avec joint torique ; membrane | Fuite, frottement, faisabilité | **Piston graphite (ou fonte) rodé dans un tube de vérin rodé Ø 40 mm**, jeu diamétral 0,01 à 0,03 mm, sans joint ni huile | Meilleur compromis fuite / frottement ; c'est le point dur annoncé dans le dossier. Joint torique : trop de frottement pour une puissance de l'ordre du watt. Seringue en verre : trop petite pour Ø 40 mm |
| Tête chaude | Inox 304/316 mince ; acier ordinaire ; aluminium ; cuivre ou laiton | Tenue à 500 °C, pertes par conduction, corrosion | **Tube inox Ø 60 × 1 mm, fond soudé TIG** | Résiste à la chaleur, s'oxyde peu, conduit mal la chaleur (moins de fuite vers le froid). Aluminium : fond à 660 °C alors que la tache dépasse 1 000 °C |
| Refroidissement | Serpentin d'eau + pompe + bidon ; ailettes à l'air libre ; ailettes + ventilateur ; thermosiphon | Écart de température, énergie consommée, mesure de la chaleur rejetée | **Serpentin de cuivre + mini-pompe 12 V + bidon de 10 L à l'ombre** | Côté froid à 40-60 °C même l'été ; permet de **mesurer la chaleur rejetée** (débit × écart de température). La pompe (≈ 3 W) est alimentée à part et comptée dans le bilan net |
| Génératrice | Moteur CC à balais ; moteur pas à pas ; moteur brushless + redresseur | Couple de démarrage, tension utile, simplicité | **Moteur CC à aimants 12-24 V**, entraîné par courroie GT2 (rapport 3) | Sortie continue directe, pas de couple de détente. Moteur pas à pas : son couple de détente peut bloquer un moteur de ≈ 0,03 N·m |
| Source de chaleur des essais sur banc | Brûleur à butane ; lampe à alcool ; décapeur thermique | Puissance, réglage, sécurité | **Brûleur à butane de camping** (lampe à alcool pour le kit de référence) | Assez puissant, réglable, essais possibles sans soleil |
| Visée | Manuelle (vis de réglage) ; automatique (capteurs de lumière + moteurs) | Coût, risque, priorité | **Manuelle d'abord**, automatique en bonus | Le soleil se déplace de 0,25° par minute : recaler toutes les 2-3 min est faisable à la main pendant les essais |
| Mesure de pression | MPX5100AP (15-115 kPa) ; **MPX4250AP** (20-250 kPa) ; capteur I²C de type BMP280 | Plage, vitesse | **MPX4250AP** | Les calculs prévoient ≈ 78 à 133 kPa (modèle idéal) : le MPX5100AP saturerait ; un capteur I²C barométrique est trop lent pour 10 cycles par seconde |
| Plan B | Kit de moteur Stirling du commerce | Démonstration garantie | **Acheté comme moteur de référence** | Valide la chaîne de mesure et la génératrice avant le moteur d'atelier ; démonstration de secours (au foyer seulement avec flux très réduit : cylindre en verre) |

**Écarté (pour ne pas reposer la question) :** panneau photovoltaïque (c'est justement ce que la question
exclut) ; moteur pressurisé à l'hélium ou à l'hydrogène (danger et étanchéité hors de portée) ;
ventilateur de refroidissement (consommerait plus que la production) ; fluide de travail autre que l'air ;
pièces en PLA ; huile dans le cylindre (vapeurs, risque d'inflammation, collage du piston).

## 6. Dimensionnement et calculs

Détail des hypothèses et des formules : [`docs/calculs.md`](docs/calculs.md). Résumé (**estimations**) :

### Concentrateur (DNI = 800 W/m², antenne offset ≈ 80 cm)

| Grandeur | Valeur estimée |
|---|---|
| Surface d'ouverture utile | ≈ 0,45 m² (à mesurer) |
| Puissance solaire reçue | ≈ 360 W |
| Rendement optique (couverture 0,85 × réflectivité 0,85 × propreté 0,95 × interception 0,85) | ≈ 0,58 |
| Puissance au foyer | **≈ 210 W** (≈ 160 W si DNI = 600 W/m²) |
| Taille de la tache | ≈ 30 à 40 mm (miroirs de 20 mm + image du soleil + défauts de collage) |
| Concentration moyenne | ≈ 200 à 300 fois |
| Température d'équilibre d'une cible noire isolée | jusqu'à ≈ 1 000 °C ou plus : **danger** |
| Dérive de la tache | ≈ 2,6 mm par minute (focale ≈ 0,6 m) → recalage toutes les 2-3 min |

### Tête chaude (fond peint en noir à 450 °C)

| Poste | Puissance estimée |
|---|---|
| Absorbé (absorptivité 0,92) | ≈ 193 W |
| Perdu par rayonnement du fond (Ø 58 mm) | ≈ − 35 W |
| Perdu par l'air (convection, vent faible à moyen) | ≈ − 11 à − 22 W |
| Perdu par conduction dans la paroi inox vers le froid (paroi 1 mm, 50 mm de zone isolante) | ≈ − 23 W |
| Perdu par les flancs isolés (laine céramique) | ≈ − 10 W |
| **Chaleur entrant dans le gaz** | **≈ 100 à 110 W** (valeur de calcul prudente : 100 W) |

### Moteur (air à pression ambiante)

| Grandeur | Valeur |
|---|---|
| Piston moteur | Ø 40 mm, course 30 mm, volume balayé ≈ 37,7 cm³ |
| Déplaceur | Ø 55 mm dans un cylindre de Ø 58 mm intérieur, course 30 mm, volume balayé ≈ 71,3 cm³, longueur 90 mm |
| Volumes morts (jeu annulaire de 1,5 mm, fonds, tube de liaison, tête du piston) | ≈ 40 cm³ |
| Taux de compression du volume total | ≈ 1,3 |
| Pression (modèle isotherme de Schmidt, gaz à 350-400 °C) | ≈ 78 à 131 kPa absolus |
| Travail idéal (Schmidt) | ≈ 0,94 à 1,05 J par cycle → ≈ 7,6 à 8,4 W à 480 tr/min (limite haute, jamais atteinte) |
| Puissance à l'arbre estimée (Beale corrigé ≈ 0,3-0,5 W, West 0,9-2,3 W) | **≈ 0,3 à 2,3 W**, valeur de calcul ≈ 1,2 W à 480 tr/min (plus probable : 0,3 à 1,2 W) |
| Rendement moteur estimé | ≈ 1 à 2 % de la chaleur entrante, soit ≈ 2,5 % de Carnot (≈ 47 %) : le gaz est réchauffé à chaque cycle presque sans régénérateur (`docs/calculs.md` § 4.4) |
| Volant | Acier Ø 150 × 10 mm, ≈ 1,4 kg, variation de vitesse ≈ ± 5 % par tour |

### Électricité et bilan

| Grandeur | Valeur estimée |
|---|---|
| Génératrice (rapport de courroie 3, ≈ 1 440 tr/min) | Tension à vide ≈ 7 à 12 V selon le moteur choisi |
| Rendement courroie + génératrice à faible charge | ≈ 50 à 60 % |
| **Puissance électrique** | **≈ 0,15 à 1,3 W**, valeur de calcul ≈ 0,65 W (si l'arbre ne donne que 0,5 W : ≈ 0,27 W, sous X8) |
| Rendement global soleil → électricité | ≈ 0,2 % (panneau photovoltaïque du commerce : ≈ 20 %) |
| Chaleur rejetée dans l'eau | ≈ 100 W → ≈ + 3 °C entre entrée et sortie à 0,5 L/min ; bidon de 10 L : ≈ + 9 °C par heure |
| Prise au vent de la parabole | ≈ 40 N à 10 m/s, ≈ 90 N à 15 m/s → essais seulement par vent faible, monture lestée |

Ce rendement global très faible est **attendu** : le projet ne cherche pas à battre le photovoltaïque mais
à **mesurer** où se perd l'énergie dans un petit cycle de Stirling réel (question scientifique du dossier).

## 7. Matériel (nomenclature)

Détail complet (caractéristiques, rôle, prix, statut, matériel refusé) : [`docs/materiel.md`](docs/materiel.md).
**Tout est « À commander »** (19/12/2026) ; fournisseurs à Djibouti : à compléter.

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Concentrateur et monture | Antenne offset (récupérée ou d'occasion), ≈ 7 feuilles de miroirs mosaïque 20 × 20 mm, silicone neutre, monture altazimutale en tube acier, plateau tournant, paliers, vis de réglage | ≈ 201 USD |
| Moteur Stirling (matières) | Tube inox Ø 60 × 1, tube de vérin rodé Ø 40, barre graphite, aluminium, acier argent, roulements, volant, laine céramique, peinture haute température, serpentin cuivre, pompe, bidon | ≈ 299 USD |
| Génération électrique | Moteur CC 12-24 V (×2), poulies et courroie GT2, diode Schottky, fusible, résistances de puissance, rhéostat, LED | ≈ 53 USD |
| Mesure | ESP32, 3 × MAX31855 + thermocouples K, 5 × DS18B20, 2 × INA219, MPX4250AP, AS5600, capteurs à effet Hall, microSD, écran OLED, mini-cellule PV, bloc calorimètre, pesons, thermomètre infrarouge, batteries | ≈ 242 USD |
| Référence et essais sur banc | Kit moteur Stirling du commerce, brûleur à butane + cartouches | ≈ 65 USD |
| Sécurité | Lunettes ou masques de soudage teinte 10, masques FFP3, gants anti-chaleur, couverture anti-feu, housse de parabole, trousse brûlures, carter du volant | ≈ 105 USD |
| **Total** | | **≈ 965 USD ≈ 171 500 FDJ** (≈ 1 110 USD ≈ 197 200 FDJ avec 15 % d'imprévus) |

Hors port, douane et éventuel usinage extérieur. Budget réel : **à compléter**.

**Outillage nécessaire :** **tour** (indispensable pour le piston, le cylindre et le déplaceur ; accès à
compléter), perceuse à colonne, **poste de soudage TIG** pour le fond de la tête chaude (atelier ou soudeur
extérieur, à compléter), pied à coulisse, **micromètre 25-50 mm** et alésomètre (ajustage du piston),
tarauds M3 à M6, scie à métaux, limes, fer à souder, multimètre, imprimante 3D (PETG), pistolet à silicone.

**Matériel refusé (résumé) :** miroirs acryliques et mylar, silicone acétique (attaque l'argenture),
aluminium ou soudure à l'étain près de la tête chaude, PLA, moteur pas à pas comme génératrice, MPX5100AP,
thermocouples gainés de fibre de verre au foyer, ventilateur de refroidissement, lunettes de soleil
ordinaires. Raisons : `docs/materiel.md`.

## 8. Alimentation et câblage

### Sources d'énergie

| Circuit | Source | Tension | Courant estimé |
|---|---|---|---|
| Puissance produite | Génératrice du moteur Stirling | 0 à ≈ 12 V continu | ≤ 0,3 A |
| Mesure (ESP32 et capteurs) | Batterie USB 10 000 mAh ou PC portable | 5 V (3,3 V régulés par la carte) | ≈ 0,15 A |
| Pompe de refroidissement | Batterie 12 V 7 Ah (plomb) ou alimentation du fablab | 12 V | ≈ 0,25 A |

Les circuits auxiliaires (mesure, pompe) ne sont **jamais** alimentés par la génératrice : on mesure la
puissance produite **brute**, puis on en déduit la puissance **nette** en retranchant la pompe (rubrique 14).

### Chaîne de puissance produite (dans l'ordre)

```
 Génératrice (+) ─► fusible 1 A ─► diode Schottky 1N5819 ─► INA219 n°1 (VIN+ → VIN−) ─► charge réglable ─► (−)
                                                                                  (rhéostat 100 Ω / résistances / LED)
```

- La diode empêche la charge (ou un condensateur) de faire tourner la génératrice en moteur et protège
  contre une rotation à l'envers (moteur gamma qui démarre dans l'autre sens).
- Chute de la diode ≈ 0,3-0,4 V : la tension est mesurée **après** la diode (puissance réellement
  utilisable) ; noter aussi la tension à vide avant la diode avec le multimètre.

### Protections

- Fusible 1 A sur la sortie de la génératrice ; fusible 1 A sur la pompe.
- Interrupteur sur l'alimentation de la pompe et sur la mesure.
- **Masse commune** : le (−) de la génératrice, le GND des INA219 et le GND de l'ESP32 sont reliés.
- Câbles et boîtier de mesure **hors de portée de la tache** (jamais sur le bras du foyer ni devant la
  parabole) ; câbles des thermocouples chauds en gaine fibre de verre ou silicone, fixés à distance.
- Diviseur de tension sur la sortie du capteur de pression (5 V → ≤ 3,1 V) : l'ADC de l'ESP32 accepte au
  maximum 3,3 V.

### Tableau des broches de l'ESP32 (prévu, à valider en E0)

| Fonction | Composant | Broche ESP32 | Remarque |
|---|---|---|---|
| Horloge SPI | 3 × MAX31855 + microSD | GPIO 18 (SCK) | Bus SPI partagé |
| Données SPI entrée | 3 × MAX31855 + microSD | GPIO 19 (MISO) | |
| Données SPI sortie | microSD | GPIO 23 (MOSI) | Les MAX31855 n'en ont pas besoin |
| Sélection thermocouple n°1 | Tête chaude | GPIO 5 | |
| Sélection thermocouple n°2 | Cible au foyer / calorimètre | GPIO 16 | |
| Sélection thermocouple n°3 | Paroi côté froid (zone isolante) | GPIO 17 | |
| Sélection microSD | Module microSD | GPIO 13 | |
| Bus 1-Wire | 5 × DS18B20 (eau entrée, eau sortie, culasse froide, air ambiant, bidon) | GPIO 4 | Résistance de tirage 4,7 kΩ vers 3,3 V |
| I²C SDA | INA219 n°1 (0x40), INA219 n°2 (0x41), écran OLED (0x3C) | GPIO 21 | |
| I²C SCL | idem | GPIO 22 | |
| Pression | MPX4250AP (sortie 0,2-4,8 V) → diviseur 10 kΩ / 18 kΩ | GPIO 34 (ADC1) | ≈ 0,13 à 3,1 V à l'entrée |
| Angle du vilebrequin | AS5600 (sortie analogique, alimenté en 3,3 V) | GPIO 35 (ADC1) | Aimant diamétral au bout du vilebrequin |
| Index point mort haut | Capteur à effet Hall + aimant sur le volant | GPIO 27 (interruption) | Tirage 10 kΩ vers 3,3 V (sortie à collecteur ouvert) |
| Rayonnement direct (estimation) | Mini-cellule PV en court-circuit sur shunt, lue par l'INA219 n°2 | I²C | Cellule au fond d'un tube noir pointé vers le soleil |
| Alarme | Buzzer actif (via transistor) | GPIO 25 | |
| Repère d'événement | Bouton poussoir | GPIO 26 | Tirage interne ; marque une ligne du journal |

Remarque : certains modules microSD bon marché ne libèrent pas la ligne MISO quand ils ne sont pas
sélectionnés et perturbent la lecture des thermocouples ; si les températures sont fausses quand la carte
est insérée (à vérifier en E0), mettre la microSD sur un second bus SPI.

Toutes les entrées analogiques sont sur l'**ADC1** (GPIO 32 à 39) : l'ADC2 ne fonctionne pas quand le
Wi-Fi est actif (même règle que dans E-02). Schéma électrique complet : à dessiner dans `plans/`
(à compléter).

## 9. Fabrication et mécanique

Étapes détaillées et réglages : [`docs/fabrication.md`](docs/fabrication.md). Résumé de l'ordre de montage :

1. **Antenne** : nettoyer, retirer la LNB, mesurer (dimensions, profondeur, position du foyer), repérer
   une grille au crayon.
2. **Miroirs** : coller la mosaïque de miroirs 20 × 20 mm au silicone neutre, par bandes, du centre vers
   le bord ; séchage 24 h ; joints des bords étanchés (air salin).
3. **Monture altazimutale** en tube acier 30 × 30 mm : plateau tournant pour l'azimut, axe d'élévation sur
   paliers passant près du centre de gravité, contrepoids, vis de réglage fin, **poignée de défocalisation côté arrière** (rubrique 13) ; bras porte-moteur en tube
   20 × 20 avec glissière de mise au point (± 30 mm) ; peinture antirouille ; lest.
4. **Tête chaude** : tube inox Ø 60 × 1 mm, fond inox 1,5 mm soudé TIG ; essai d'étanchéité à l'eau
   savonneuse ; fond peint en noir haute température et cuit progressivement.
5. **Déplaceur** : tube inox mince Ø 55 mm, fonds fermés, petit trou d'équilibrage Ø 0,5 mm côté froid ;
   masse visée ≤ 60 g ; tige en acier argent Ø 4 mm guidée par une bague bronze ou graphite.
6. **Cylindre moteur** : tube de vérin rodé Ø 40 mm intérieur ; **piston en graphite (ou fonte) tourné puis
   rodé** à la pâte fine jusqu'au jeu de 0,01 à 0,03 mm ; essai de chute (E6).
7. **Carter et vilebrequin** : plaques d'aluminium, 2 roulements 608ZZ, manetons à 15 mm (courses de
   30 mm) calés à **90°**, bielles en aluminium sur roulements 624ZZ, volant acier Ø 150 × 10 mm équilibré.
8. **Refroidissement** : serpentin de cuivre Ø 6 mm (≈ 6 spires) serré sur la zone froide avec pâte
   thermique ; tuyaux silicone vers la pompe et le bidon.
9. **Isolation et bouclier** : laine céramique autour des flancs de la zone chaude ; bouclier inox
   anti-débordement percé au diamètre de la tête chaude, qui protège le reste du moteur et le bras.
10. **Génératrice** : poulies GT2 60 dents (vilebrequin) et 20 dents (génératrice), support en aluminium ou
    en PETG (seulement loin de la chaleur), tension de courroie réglable.
11. **Capteurs** : thermocouple K serré sous un collier inox contre la tête chaude, prise de pression M5 dans
    le volume froid (tube court), aimant de l'AS5600 en bout de vilebrequin, aimant d'index sur le volant.

Impression 3D (PETG, 240 °C buse / 80 °C plateau, 4 périmètres, 40 % de remplissage) **uniquement** pour le
boîtier de mesure, les supports de capteurs et de câbles, le support du tube collimateur : jamais à moins de
15 cm de la tête chaude ni dans la zone de débordement de la tache. Plans et fichiers 3D : `plans/`
(à compléter). Photos de chaque étape : `docs/photos/`.

## 10. Programme

**Aucun programme de la carte ESP32 n'est encore écrit** (19/12/2026) : rien n'a été compilé, ni simulé sur
Wokwi, ni essayé. Le seul code du dossier est `logiciel/calculs_e08.py`, un script Python écrit le
19/12/2026 pour refaire les calculs de `docs/calculs.md` ; aucun code n'est repris d'un autre dépôt (le dépôt
`hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, n'a pas été consulté pour ce
projet). Vérification faite le 19/12/2026 : `python3 -I logiciel/calculs_e08.py` s'exécute sans erreur et ses
contrôles internes (`assert`) passent ; il n'existe pas de tests unitaires (`unittest`) pour ce script. Le
programme de la carte ne commande **aucun actionneur** dans la version de base (la visée est manuelle) : c'est un **enregistreur de mesures** avec alarmes. Architecture
prévue :

### Un programme (puis un second en bonus)

| Dossier prévu | Carte | Rôle |
|---|---|---|
| `firmware/stirling_mesures/` | ESP32 | Lit tous les capteurs, calcule vitesse, travail indiqué et puissance, écrit le journal CSV, affiche, déclenche les alarmes |
| `firmware/suivi_soleil/` (bonus, phase 6) | ESP32 (le même ou un 2ᵉ) | Suivi automatique du soleil par 4 photorésistances et 2 moteurs ; à concevoir après E4 |
| `logiciel/` (prévu) | PC | Script Python : trace du diagramme p-V, courbes vitesse / température / puissance à partir des CSV |

### Organisation du temps (sans `delay()`, comme dans E-02)

- **Interruption** du capteur à effet Hall : horodate chaque passage au point mort haut → vitesse et début
  de cycle.
- **Minuterie à 5 kHz** (≈ 600 points par tour à 500 tr/min) : lit la pression et l'angle et les range
  dans un tampon circulaire ; pendant 1 cycle sur 10 seulement, pour laisser du temps au reste.
- **Tâche lente à 1 Hz** (`millis()`) : thermocouples, DS18B20 (conversion lancée en avance, non
  bloquante), INA219, cellule PV, sécurité, écran, une ligne CSV.

### Fonctions à écrire

| Fonction | Rôle |
|---|---|
| `initialiserCapteurs()` | Démarre SPI, I²C, 1-Wire ; vérifie la présence de chaque capteur et l'affiche (absent = message clair, pas de blocage) |
| `lireThermocouples()` | Lit les 3 MAX31855 ; détecte « thermocouple ouvert » ou court-circuit (bits de défaut) |
| `lireDS18B20()` | Lit les 5 sondes (adresses enregistrées en E0) sans bloquer |
| `isrIndex()` | Interruption : mémorise l'instant du point mort haut |
| `calculerVitesse()` | tr/min à partir des intervalles entre index, moyenne glissante sur 5 tours |
| `echantillonnerCycle()` | Appelée par la minuterie : range (pression, angle) dans le tampon |
| `angleVersVolume(θ)` | Volume du piston moteur par la cinématique bielle-manivelle (manivelle 15 mm, bielle à mesurer) |
| `calculerTravailIndique()` | `W = ∮ p dV` par la méthode des trapèzes sur un cycle complet ; P_ind = W × f |
| `lirePuissanceElec()` | Tension, courant, puissance de la génératrice (INA219 n°1) |
| `estimerDNI()` | Courant de court-circuit de la mini-cellule (INA219 n°2) × coefficient d'étalonnage |
| `calculerChaleurRejetee()` | `Q = débit × 4 186 × (T_sortie − T_entrée)` ; débit saisi au clavier après mesure au seau |
| `verifierSecurite()` | Tête chaude > 500 °C, vitesse > 1 200 tr/min, eau de sortie > 70 °C, capteur en défaut → `alarme()` |
| `alarme(raison)` | Buzzer + message à l'écran (« DÉFOCALISER ») + ligne dans le journal |
| `ecrireCSV()` | Une ligne par seconde sur la microSD (horodatage, toutes les mesures, marqueur du bouton) ; fichier de cycle p-V séparé à la demande |
| `afficherEcran()` | Écran OLED : T tête chaude, tr/min, W électriques, alarme |
| `traiterCommandes()` | Liaison série : `d` démarrer / arrêter le journal, `p` enregistrer un cycle p-V, `q` saisir le débit d'eau, `z` zéro de l'angle au point mort haut, `i` état des capteurs |

### Bibliothèques prévues (versions à noter au moment de l'écriture)

- Cartes **ESP32 d'Espressif** pour l'IDE Arduino (version à noter ; E-02 utilise la 4.0.0).
- **Adafruit MAX31855** ; **OneWire** + **DallasTemperature** ; **Adafruit INA219** ;
  **Adafruit SSD1306** + **Adafruit GFX** ; bibliothèque **SD** fournie avec la carte.
- Aucun mot de passe : pas de Wi-Fi dans la version de base. Si une liaison Wi-Fi est ajoutée plus tard,
  les identifiants iront dans un `config.h` **non publié**.

### Compiler, téléverser, simuler

IDE Arduino 2.x, carte « ESP32 Dev Module ». **Simulation Wokwi d'abord (S0)** : ESP32 + DS18B20 (présents
dans Wokwi) ; les thermocouples, la pression et l'angle sont remplacés par des potentiomètres, l'index par
un bouton. Le fichier `diagram.json` sera rangé avec le programme.

## 11. Plan de réalisation

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Achat et étalonnage des capteurs ; programme d'enregistrement écrit et simulé | **E0**, **S0** | 2 semaines | ESP32, capteurs |
| 1 | Récupération de l'antenne, mesures géométriques, position du foyer | **E1** | 1 semaine | Antenne disponible (à compléter) |
| 2 | Miroirs collés ; température au point focal sur une cible acier | **E2** | 2 semaines | E1, miroirs, silicone neutre, lunettes teinte 10 |
| 3 | Puissance au foyer par calorimètre ; rendement optique | **E3** | 1 semaine | E2, bloc aluminium, cellule PV |
| 4 | Monture et visée manuelle : dérive de la tache, intervalle de recalage | **E4** | 2 semaines | E2 |
| 5 | Kit moteur de référence : validation de la mesure de vitesse et de la génératrice | **E5** | 1 semaine | Kit, E0 |
| 6 | Fabrication du moteur ; étanchéité du piston et de la tête chaude | **E6**, **E7** | 4 à 6 semaines | Accès au tour et au poste TIG (à compléter) |
| 7 | Moteur assemblé, rotation à la main à froid, réglage du calage à 90° | **E8** | 1 semaine | E6, E7 |
| 8 | Moteur sur flamme : premier fonctionnement, vitesse selon la température | **E9** | 2 semaines | E8, brûleur |
| 9 | Diagramme pression-volume et puissance à l'arbre | **E10**, **E11** | 2 semaines | E9, MPX4250AP, AS5600, pesons |
| 10 | Génératrice caractérisée, puis courbe de puissance électrique sur flamme | **E12**, **E13** | 2 semaines | E9 |
| 11 | **Moteur au foyer solaire** : électricité solaire | **E14** | 2 semaines | E4, E13 |
| 12 | Bilan complet et rendements ; endurance ; démonstration | **E15**, **E16** | 2 semaines | E14 |
| 13 | Suivi automatique du soleil (bonus) | Essai à définir | 3 semaines | E14 |

Total estimé ≈ 24 à 28 semaines hors bonus. Les étapes 1 à 4 (concentrateur) et 6 à 8 (moteur) peuvent
avancer **en parallèle** si l'équipe se répartit le travail.

Jalons proposés : fin de l'étape 3 = **premier résultat mesuré** (puissance au foyer) ; fin de l'étape 8 =
**le moteur tourne** ; fin de l'étape 11 = **première électricité solaire sans panneau**. Dates : à compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi du programme | Capteurs remplacés par des potentiomètres et un bouton | Journal correct, alarmes déclenchées aux bons seuils | À faire |
| E0 | Étalonnage des capteurs | Thermocouples dans la glace fondante et l'eau bouillante ; DS18B20 appairées dans le même bain ; INA219 contre multimètre ; pression contre la pression atmosphérique | Thermocouples ± 2 °C, DS18B20 appairées ± 0,1 °C, INA219 ± 2 %, pression ± 1,5 kPa ; écarts notés, corrections dans le programme | À faire |
| E1 | Géométrie et foyer de l'antenne | Dimensions, profondeur, position de la LNB | Focale connue à ± 1 cm | À faire |
| E2 | Température au point focal | Cible acier peinte en noir + thermocouple Inconel ; découverte progressive des miroirs ; lunettes ou masque teinte 10 ; arrêt à 900 °C | ≥ 500 °C ; tache ≤ 40 mm | À faire |
| E3 | Puissance au foyer | Calorimètre : bloc d'aluminium noirci, pente de température | ≥ 120 W à ≈ 800 W/m² ; rendement optique ≥ 33 % | À faire |
| E4 | Tenue de visée | Mesure de la dérive de la tache sur une cible graduée | Intervalle de recalage mesuré (≈ 2-3 min attendu) | À faire |
| E5 | Kit moteur de référence | Lampe à alcool ; vitesse par effet Hall contre tachymètre laser ; puissance sur résistance | Vitesse ± 2 % ; puissance mesurée | À faire |
| E6 | Étanchéité et frottement du piston | Essai de chute, cylindre bouché puis ouvert | ≥ 60 s sur 20 mm bouché ; glisse librement ouvert | À faire |
| E7 | Étanchéité de la tête chaude et du moteur assemblé | Eau savonneuse sous ≈ 0,3 bar ; moteur : volant tourné à la main, « rebond » de compression | Aucune bulle ; rebond net | À faire |
| E8 | Rotation à froid | Couple de frottement au peson, calage à 90° vérifié | Couple ≤ 0,01 N·m (à affiner) | À faire |
| E9 | Premier fonctionnement sur flamme | Tête chaude à 250-450 °C ; vitesse, températures | Rotation seule ≥ 10 min ; courbe vitesse / température | À faire |
| E10 | Diagramme pression-volume | MPX4250AP + AS5600, 1 cycle enregistré à chaque palier | Boucle fermée, W = 0,15 à 0,4 J par cycle | À faire |
| E11 | Puissance à l'arbre | Frein de Prony (ficelle + 2 pesons) | Courbe puissance / vitesse ; puissance maximale ≈ 0,3 à 2,3 W (estimation) | À faire |
| E12 | Génératrice seule | Entraînée par une perceuse : constante de tension, résistance interne, frottement | C_f ramené au vilebrequin ≤ 30 % du couple moteur mesuré en E11 | À faire |
| E13 | Puissance électrique sur flamme | Balayage de la charge (rhéostat) | Courbe P_élec(R) avec un maximum ; charge optimale notée ; P_élec max ≥ 0,3 W | À faire |
| E14 | Moteur au foyer solaire | Démarrage, températures, vitesse, puissance ; défocalisation chronométrée | ≥ 0,3 W électriques ; défocalisation < 10 s | À faire |
| E15 | Bilan et rendements | Une demi-journée : DNI, foyer, chaleur rejetée, arbre, électricité | Tous les rendements calculés, comparés à Carnot | À faire |
| E16 | Endurance et démonstration | 30 à 60 min en continu | ≥ 15 min sans arrêt | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait** (19/12/2026).

## 13. Sécurité

Ce projet est **à risque** : hautes températures (point focal > 1 000 °C), lumière concentrée (yeux et
peau), incendie, brûlures, pièces tournantes, travail en plein soleil. Les chiffres (flux, distances,
transmission des filtres) sont dans [`docs/calculs.md`](docs/calculs.md) § 12 ; ce sont des **estimations**.

### Ce qu'il faut retenir (les trois dangers de la lumière concentrée)

1. **Brûlure de la peau et incendie.** Dans la tache, le flux vaut ≈ 220 kW/m² (≈ 270 soleils) : la peau brûle
   gravement en **moins d'une seconde**, papier, bois, tissu et plastique s'enflamment en 1 à 2 s, une cible
   noire monte vers **1 000 °C**. La zone de brûlure est petite (≈ 0,5 m autour du foyer) mais la tache
   **se déplace** quand la parabole bouge ou quand le soleil tourne (≈ 2,6 mm/min).
2. **Lésion de l'œil.** Un miroir de l'antenne renvoie le soleil à ≈ 85 % de sa brillance : le regarder
   revient à fixer le soleil. La rétine peut être brûlée en quelques secondes, **sans douleur**, de façon
   permanente. Près du foyer, l'œil reçoit en plus la lumière de toute la parabole.
3. **Éblouissement.** Dans le cône de lumière (avant et après le foyer, côté soleil), l'éclairement reste
   plus fort que le plein soleil jusqu'à ≈ 0,4 m du foyer, éblouissant jusqu'à plusieurs mètres (≈ 43 W/m²
   à 2 m, ≈ 7 W/m² à 5 m, ≈ 1,7 W/m² à 10 m). Un flash laisse une tache aveugle de plusieurs secondes,
   juste quand on a les mains près d'une pièce chaude.

### Encadrement

- **Tout essai avec la parabole au soleil (E2, E3, E4, E14, E15, E16) se fait en présence d'un encadrant**
  (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh, ou une personne qu'ils désignent), comme le dossier
  le demande pour la protection des yeux. **Au moins deux personnes** sont présentes en plus de
  l'encadrant : un opérateur et un surveillant qui ne fait que regarder la zone et peut défocaliser.
- Les essais sur flamme (E5, E9 à E13) se font à l'atelier, avec un extincteur à portée de main et
  l'accord de l'encadrant.
- Lieu des essais au soleil à faire valider par l'université (à compléter) : toit ou cour **sans
  végétation sèche, sans passage**, sol minéral, **sans étage ou terrasse plus haut que la parabole** dans
  la direction du soleil (cône de lumière).

### Protection des yeux

- **Lunettes ou masque de soudage de teinte 10 au minimum** (norme EN 169, transmission ≈ 0,014 %) pour
  toute personne présente **dès que la parabole est découverte**, même si elle ne regarde pas la tache. La
  **teinte 5** (transmission ≈ 1,9 %, brasage au gaz) **ne protège pas** : elle n'est pas retenue.
- On ne regarde **jamais** l'antenne, les miroirs ni le soleil, même avec des lunettes. Pointage : ombre du
  pointeur solaire. Pour regarder le soleil lui-même (déconseillé) : teinte 12 au minimum, 14 recommandée,
  ou lunettes d'éclipse certifiées ISO 12312-2.
- La tache se regarde de préférence **sur un écran** : webcam ou téléphone **derrière un filtre teinte 10**
  (sans filtre, le capteur de l'appareil peut être détruit), ou à travers un filtre teinte 10.
- Lunettes de soleil ordinaires, verres fumés, CD, négatifs photo : **interdits** comme protection.
- Malaise visuel, tache sombre ou vision floue après un essai : **consulter un ophtalmologue le jour même**,
  ne pas attendre que cela passe.

### Risques et protections

| Risque | Conséquence possible | Protection prévue |
|---|---|---|
| **Lumière concentrée dans l'œil** | Lésion de la rétine, cécité (instantané, indolore) | Voir « Protection des yeux » ci-dessus ; miroirs couverts tant que la monture n'est pas en place ; opérateur du recalage placé **à l'arrière** de l'antenne |
| **Éblouissement** | Tache aveugle, perte de repères, geste malheureux près d'une pièce chaude | Lunettes teinte 10 dès que la parabole est découverte ; aucune manipulation de pièce chaude parabole découverte ; personne dans le cône ni à moins de ≈ 3 m du foyer |
| **Tache sur la peau** | Brûlure grave en moins d'1 s | Personne entre la parabole et le foyer ; **zone interdite balisée** (rayon ≥ 3 m autour du foyer, plus le cône côté soleil jusqu'à ≈ 10 m) ; gants anti-chaleur EN 407 ; jamais de main, de bijou ni d'outil métallique dans la tache |
| **Incendie** (tache qui « se promène » quand la parabole bouge) | Feu de câbles, de bois, de plastique, de végétation | **Défocaliser d'abord** (voir ci-dessous) dès qu'on ne mesure pas ; bouclier inox anti-débordement ; câbles et PETG hors de la zone de débordement ; aucun carton ni bois comme cible ; extincteur et couverture anti-feu sur place |
| **Surchauffe de la tête chaude** | Peinture dégradée au-dessus de ≈ 600 °C, inox qui s'oxyde et s'affaiblit (paroi de 1 mm), déformation, fuite | Limite de service **500 °C** ; alarme logicielle ; défocaliser si la vitesse chute (moteur bloqué = plus de chaleur évacuée) ; arrêt de E2 à **900 °C** (limite du thermocouple Inconel ≈ 1 100 °C) |
| **Brûlures par contact** | Tête chaude (450 °C), bouclier, bras, cible, calorimètre, eau du serpentin | Gants ; **refroidissement ≥ 30 min, parabole défocalisée, avant de toucher** (estimation : ≈ 10 min pour une tête nue de ≈ 0,3 kg, plus avec l'isolant) ; vérifier ≤ 50 °C au thermomètre infrarouge (surface peinte en noir) ; étiquette « CHAUD » |
| **Eau qui entre dans le moteur chaud** | Vapeur, surpression brutale | Serpentin **à l'extérieur** du cylindre (aucun passage d'eau à l'intérieur) ; contrôle des raccords avant chaque essai |
| **Pièces tournantes** (volant ≈ 1,4 kg, courroie) | Doigts pincés, cheveux, vêtements | Carter grillagé sur le volant et la courroie ; cheveux attachés ; démarrage à la main par le côté, jamais avec un gant ample |
| **Vent** | Parabole renversée (≈ 90 N à 15 m/s), tache qui balaie la zone | Monture lestée (≥ 45 kg) et sanglée ; pas d'essai par vent > 8 m/s ; parabole mise à plat et couverte après l'essai |
| **Peinture haute température, laine céramique, poussière de graphite, soudure inox** | Fumées, fibres irritantes, poussière | Première chauffe de peinture dehors, à distance ; laine céramique : gants, manches longues, masque FFP3, humidifier avant de couper ; graphite : aspiration et masque ; soudure TIG de l'inox par un soudeur équipé (fumées de chrome) |
| **Chaleur sur les personnes** | Coup de chaleur (Djibouti, plein soleil) | Essais le matin (≈ 8 h-11 h, soleil déjà haut et air moins chaud), eau, abri à l'ombre, rotation des opérateurs |
| **Électricité** | Très faible (< 24 V) | Fusibles ; batterie 12 V protégée par fusible et à l'ombre |
| **Brûleur à butane** | Brûlure, fuite de gaz | Brûleur stable, cartouche loin de la flamme, essai à l'air libre ou ventilé |

### Défocaliser : la règle numéro un

- **Méthode principale : tourner la parabole hors du soleil** (azimut ou élévation) avec une poignée ou
  une manivelle actionnée **depuis l'arrière**, hors du cône : un seul geste, en moins de 10 s. À prévoir
  sur la monture (rubrique 9) et à chronométrer en E14.
- **Méthode de secours : la housse** (claire, opaque, difficile à enflammer, pas de plastique fin qui
  fond), posée **sur la parabole** par deux personnes depuis les côtés, jamais au foyer.
- **Quand défocaliser tout de suite :** alarme > 500 °C, moteur bloqué, vent qui se lève, quelqu'un entre
  dans la zone, début de fumée, un doute de l'un des participants (**chacun peut arrêter l'essai**).

### En cas d'accident

- **Brûlure de la peau :** refroidir à l'eau courante fraîche (pas glacée) **au moins 10 à 20 minutes**,
  retirer bagues et montres avant que cela gonfle, ne rien mettre dessus (ni glace, ni crème, ni dentifrice),
  couvrir avec un linge propre ; brûlure plus grande que la paume, sur le visage, les mains ou profonde :
  **aller aux urgences**.
- **Œil :** ne pas frotter ; fermer l'œil, le couvrir sans appuyer, **consulter un ophtalmologue en
  urgence** même sans douleur.
- **Feu :** défocaliser, couper la source, extincteur ou couverture ; ne jamais arroser d'eau un départ de
  feu sur un câble sous tension ni sur de l'huile.
- **Numéro d'urgence et hôpital le plus proche :** À compléter par l'équipe (affiché sur le lieu d'essai).

### Liste de contrôle avant chaque essai au soleil

1. Encadrant présent ; au moins deux personnes en plus ; lunettes teinte 10 distribuées et **essayées** ;
   zone interdite balisée ; numéro d'urgence affiché.
2. Vent ≤ 8 m/s ; monture lestée ; extincteur et couverture anti-feu à portée ; aucun étage plus haut dans
   la direction du soleil.
3. Housse **sur** la parabole pendant l'installation et le réglage ; poignée de défocalisation essayée.
4. Câbles, boîtier de mesure et pièces PETG hors de la zone de débordement ; aucun objet combustible près
   du foyer.
5. Pompe en marche et eau qui circule **avant** de découvrir la parabole (si le moteur est monté).
6. Enregistrement lancé ; alarme testée (bouton de test ou seuil abaissé).
7. Découvrir la parabole **progressivement** (bande de miroirs par bande pour E2) ; une personne désignée
   surveille la zone et la température et peut défocaliser.
8. Après l'essai : défocaliser, couvrir, attendre le refroidissement avant de toucher.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 965 USD ≈ 171 500 FDJ (≈ 1 110 USD avec imprévus), hors port, douane et usinage extérieur : rubrique 7.
Une grande partie (mesure ≈ 242 USD, sécurité ≈ 105 USD, kit de référence) sert à **mesurer** et à
**protéger** ; le prototype seul (antenne, miroirs, moteur, génératrice) coûte ≈ 553 USD (estimation).

### Coût d'utilisation (estimation)

- Énergie : le soleil est gratuit. Auxiliaires : pompe ≈ 3 W et mesure ≈ 0,75 W, pendant les essais
  seulement. Sur 50 h d'essais : ≈ 0,19 kWh, soit ≈ 0,05 USD ≈ 9 FDJ au tarif de ≈ 0,28 USD/kWh
  (≈ 50 FDJ/kWh).
- Production : ≈ 0,65 W pendant ≈ 5 h de bon soleil par jour, 300 jours par an ≈ **1 kWh par an**, soit
  ≈ 0,27 USD ≈ 48 FDJ par an. **Puissance nette négative** si l'on compte la pompe (≈ 3 W) : la version de
  démonstration ne produit pas d'énergie utile ; un refroidissement passif (bidon en thermosiphon, grandes
  ailettes) serait nécessaire pour une version autonome (rubrique 16).

### Service rendu et impact

- **Pédagogique** (catégorie II) : un bilan d'énergie complet et mesuré d'un cycle réel, du rayonnement à
  l'électricité, utilisable en thermodynamique, en transferts thermiques et en machines électriques.
- **Compétences utiles au pays** : solaire à concentration (chauffe-eau, cuiseurs, dessalement solaire
  comme U-01), usinage de précision, mesure de température élevée, sécurité optique.
- **À grande échelle** : les systèmes parabole-Stirling industriels ont le meilleur rendement solaire →
  électricité mesuré (≈ 31 %) mais coûtent plus cher que le photovoltaïque et demandent un entretien
  mécanique ; à Djibouti, le solaire à concentration serait surtout intéressant pour la **chaleur**
  (eau chaude, dessalement, cuisson) ou couplé à un stockage de chaleur. Ce projet donne les ordres de
  grandeur pour en discuter avec des chiffres mesurés localement (poussière, chaleur ambiante).

## 15. Entretien et durabilité

| Contrainte | Effet attendu | Mesure prévue |
|---|---|---|
| **Poussière** | Miroirs ternis : perte de réflectivité de quelques % par semaine (à mesurer) | Nettoyage à l'eau douce + chiffon doux avant chaque essai ; mesure de la puissance au foyer avant et après nettoyage (E3) ; parabole sous housse entre les essais |
| **Air salin et humidité** | Argenture des miroirs qui noircit par les bords ; rouille de la monture | Silicone **neutre** ; bords des miroirs étanchés ; monture peinte antirouille ; visserie inox ; rinçage à l'eau douce |
| **Chaleur ambiante (35-45 °C)** | Côté froid plus chaud : rendement de Carnot plus faible ; PETG proche de sa limite | Refroidissement par eau ; bidon à l'ombre ; PETG seulement loin de la chaleur |
| **Cycles thermiques de la tête chaude** | Oxydation, fatigue de la soudure, peinture qui s'écaille | Limite 500 °C ; inspection visuelle après chaque essai ; repeindre si besoin |
| **Piston graphite** | Usure lente, poussière qui raye | Aucun lubrifiant liquide ; filtre (feutre) sur le reniflard du carter ; essai de chute E6 répété tous les 10 h de fonctionnement |
| **Roulements** | Sable, chaleur | Roulements à flasques (ZZ) ; une goutte d'huile légère sur les roulements seulement |
| **Courroie** | Vieillissement au soleil et à la chaleur | Courroie de rechange ; contrôle de la tension |
| **Vent** | Contraintes sur la monture | Monture lestée, parabole rangée à plat |

Pièces d'usure : courroie GT2, piston graphite, peinture noire, joints toriques, silicone des miroirs (à
surveiller). Stockage : à l'abri, sous housse, miroirs vers le bas.

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Ce qui marche, ce qui ne marche pas.
- Tableau des écarts entre les estimations (rubrique 6) et les mesures : puissance au foyer, température
  de la tête chaude, vitesse, travail indiqué, puissance à l'arbre, puissance électrique, rendements.
- Où se perd l'énergie (diagramme du bilan, du soleil à l'électricité).

Améliorations déjà identifiées : suivi automatique du soleil ; régénérateur (laine d'acier inox dans le
passage annulaire) pour réduire la chaleur gaspillée à chaque cycle ; refroidissement passif pour une
puissance nette positive ; antenne plus grande (bande C) ; légère pressurisation (≤ 1 bar relatif) **après**
avis des encadrants ; génératrice à faible frottement (moteur sans fer).

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « ambitieuse ») |
| 19/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, calculs, nomenclature, plan, sécurité, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : calculs refaits (script `logiciel/calculs_e08.py`). Corrigés : somme du moteur 294 → 299 USD (total ≈ 940 → ≈ 965 USD avec les masques FFP3 et les lunettes teinte 10) ; convection de la tête chaude (11-22 W, pas 15-30) et chaleur dans le gaz ≈ 100-110 W ; tableau de Schmidt recalculé (≈ 0,94 à 1,05 J, 78-133 kPa) ; texte de Beale faux (B baisse quand la tête est plus froide : ≈ 0,3-0,5 W) donc puissance à l'arbre 0,3-2,3 W et électricité 0,15-1,3 W, avec avertissement que X8 (≥ 0,3 W) n'est pas garanti ; rendement optique minimal 35 → 33 % (120 W / 360 W) ; rendement ≈ 2,5 % de Carnot expliqué (pas de régénérateur). **Erreur technique de sécurité corrigée** : lunettes de soudage teinte 5 (transmission ≈ 1,9 %) remplacées par teinte 10 minimum, car un miroir renvoie le soleil à ≈ 85 % de sa brillance ; rubrique 13 détaillée (brûlures, éblouissement, cône de lumière, zone interdite, défocalisation en tournant la parabole, premiers secours). Fiches d'essais : statut « à faire » ajouté |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- G. Walker, *Stirling Engines*, Oxford University Press (1980) : théorie et technologie des moteurs Stirling.
- I. Urieli, D. M. Berchowitz, *Stirling Cycle Engine Analysis*, Adam Hilger (1984) ; cours en ligne
  d'I. Urieli (Ohio University) sur l'analyse de Schmidt et l'analyse adiabatique.
- G. Schmidt (1871) : analyse isotherme du cycle de Stirling utilisée dans `docs/calculs.md`.
- C. D. West, *Principles and Applications of Stirling Engines*, Van Nostrand Reinhold (1986) : formule de West.
- W. Beale : « nombre de Beale » pour l'estimation rapide de la puissance des moteurs Stirling.
- J. R. Senft, *An Introduction to Stirling Engines* et *Ringbom Stirling Engines* : moteurs d'amateurs.
- Sandia National Laboratories, communiqué de 2008 sur le record de rendement du système SunCatcher
  (Stirling Energy Systems).
- Global Solar Atlas (Banque mondiale, Solargis) : rayonnement direct à Djibouti (à consulter pour le lieu exact).
- Fiches techniques : Espressif **ESP32** ; Analog Devices (Maxim) **MAX31855** et **DS18B20** ; Texas
  Instruments **INA219** ; NXP **MPX4250A** ; ams OSRAM **AS5600** ; Allegro **A3144** (ou équivalent) ;
  Solomon Systech **SSD1306**.
- Norme EN 169 (filtres de soudage) et EN 407 (gants contre la chaleur).
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022). Taux : 1 USD ≈ 177,7 FDJ (franc
  arrimé au dollar).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-08.
- Licences : ce dossier ne réutilise aucun code ni aucun plan extérieur. Les bibliothèques Arduino prévues
  sont sous licences libres (MIT, BSD ou LGPL selon la bibliothèque) : à noter au moment de les installer.
  Licence du dépôt : à compléter par le coordinateur.
