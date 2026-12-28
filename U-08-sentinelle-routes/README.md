# U-08 · La sentinelle des routes isolées

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u08`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti), projet U-08 du dossier de présentation.

> **La question posée :** qui donne l'alerte lorsqu'un accident survient là où le téléphone ne passe pas ?

Un **boîtier fixé dans le véhicule** détecte un choc violent, le distingue d'un nid-de-poule, puis
envoie la **position GPS** du véhicule par **radio longue portée LoRa**. Le message saute **de borne en
borne** le long de la route (bornes relais **autonomes grâce à un petit panneau solaire**) jusqu'à une
**passerelle** placée dans une zone où le réseau téléphonique passe. La passerelle envoie alors un **SMS**
aux secours (pendant les essais : uniquement à des numéros de test de l'équipe).

Le programme est écrit depuis le 25/12/2026 et testé en simulation ([rubrique 10](#10-programme)) ; il n'a jamais tourné
sur une vraie carte. Tous les chiffres de ce rapport sont des **estimations**
tant qu'un essai ne les a pas confirmés.

## Par où commencer ?

| Vous êtes… | Lisez |
|---|---|
| Nouveau dans le projet, ou membre du jury | [Présentation en clair](docs/presentation.md) (5 minutes) |
| Curieux de savoir comment ça marche | [Fonctionnement détaillé](docs/fonctionnement.md) |
| Prêt à construire | [Matériel](docs/materiel.md), [fabrication](docs/fabrication.md), [planning et temps](docs/planning.md) |
| Chargé des mesures | [Essais](docs/essais.md) et [calculs](docs/calculs.md) |

Le rapport complet suit.

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement) (détail : [`docs/fonctionnement.md`](docs/fonctionnement.md))
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation) (temps détaillés : [`docs/planning.md`](docs/planning.md))
12. [Essais](#12-essais) (fiches : [`docs/essais.md`](docs/essais.md))
13. [Sécurité](#13-sécurité)
14. [Coût, énergie et impact](#14-coût-énergie-et-impact)
15. [Entretien et durabilité](#15-entretien-et-durabilité)
16. [Résultats et conclusion](#16-résultats-et-conclusion)
17. [Journal d'avancement](#17-journal-davancement)
18. [Références et licences](#18-références-et-licences)

---

## 1. Fiche d'identité

| | |
|---|---|
| Code et titre | **U-08 · La sentinelle des routes isolées** |
| Catégorie | I, projets utiles pour Djibouti (proposition venue d'un membre de la promotion) |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : les modules LoRa sont donnés pour plusieurs kilomètres en terrain dégagé ; un essai entre deux bornes sur une route de la région validera la portée réelle |
| Points de vigilance annoncés | Fiabilité de la détection (fausses alertes) et portée réelle des relais sur le terrain |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 450 à 520 $ (≈ 80 000 à 92 000 FDJ) pour 1 boîtier véhicule, 2 bornes relais et 1 passerelle (estimation, voir rubrique 7) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Dossier, calculs, choix du matériel, demandes d'autorisation (fréquence radio, essais sur route) | **En cours** : dossier rédigé le 19/12/2026 ; autorisations à demander |
| 1 | Liaison LoRa entre deux cartes, puis **portée réelle sur une route** (point de vigilance n° 2) | À faire (matériel à commander) |
| 2 | Boîtier véhicule : GPS, accéléromètres, algorithme de détection (point de vigilance n° 1) | À faire |
| 3 | Relais de borne en borne + passerelle SMS | À faire |
| 4 | Bornes solaires autonomes, démonstration complète sur le terrain | À faire |

## 2. Problème et contexte

### Le problème

Sur une route isolée, sans couverture téléphonique, un accident peut rester **sans alerte** pendant
longtemps : les occupants blessés ne peuvent pas appeler, et l'alerte dépend du passage d'un autre
véhicule qui devra rouler jusqu'à une zone couverte. Pour un blessé grave, chaque minute compte.

### Pourquoi à Djibouti

- Le **corridor Djibouti–Éthiopie** (route nationale 1 vers Galafi, et route vers Guelilé) porte
  l'essentiel du trafic de camions entre le port de Djibouti et l'Éthiopie ; il traverse des zones
  désertiques peu habitées. Longueur, trafic et statistiques d'accidents : **à compléter** (sources à
  demander : police de la route, ministère de l'Équipement et des Transports, rapports de la Banque
  mondiale sur le corridor).
- Les **zones sans réseau** le long des routes ne sont pas cartographiées dans ce dossier : **à
  compléter** par un relevé fait par l'équipe (téléphone en mode « relevé de signal » le long d'un
  trajet, voir essai T2).
- Le climat est dur pour l'électronique posée au bord de la route : **chaleur** (plus de 40 °C à
  l'ombre en été, bien plus dans un boîtier au soleil), **poussière**, **air salin** près de la côte.
  Les bornes doivent tenir seules, sans entretien fréquent.
- L'électricité du réseau est chère (≈ 28 cents de dollar le kWh en 2022, source Africa Energy
  Portal) et absente au bord des routes isolées : les bornes sont donc **solaires**.

### Ce qui existe déjà

| Solution | Principe | Limite pour notre cas |
|---|---|---|
| **eCall** (obligatoire sur les voitures neuves en Europe depuis 2018) | Appel automatique au 112 après un choc, avec la position | Passe par le **réseau mobile** : inutile là où il ne passe pas ; absent des véhicules anciens et des camions circulant à Djibouti |
| Détection d'accident des smartphones et montres récents | Accéléromètre + appel automatique | Même limite (réseau) ; l'appel d'urgence par **satellite** n'existe que dans certains pays et sur certains téléphones, **pas garanti à Djibouti** |
| Balises satellite personnelles (type messager satellite) | Message par satellite | Appareil et abonnement coûteux, déclenchement manuel le plus souvent |
| Réseaux maillés LoRa open source (Meshtastic, licence GPL-3.0) | Messages texte relayés de nœud en nœud | Pas de détection de choc ; protocole généraliste. **Utile pour un premier essai de portée** |
| Systèmes de gestion de flotte (traceurs GPS/GSM) | Position du camion envoyée au transporteur | Réseau mobile nécessaire ; pas d'alerte aux secours |

**Ce que le projet apporte :** une chaîne complète **sans réseau mobile sur la route** : détection
automatique (avec rejet des nids-de-poule et des dos d'âne), relais solaires à bas coût, et passerelle
vers le SMS. Le tout avec des composants courants, réparables à Djibouti.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** dans une zone sans réseau mobile, faire arriver automatiquement la position
d'un véhicule accidenté sur le téléphone d'un secouriste en moins d'une minute, par une chaîne de bornes
LoRa solaires.

Toutes les valeurs visées sont des **objectifs** à confirmer par les essais.

| # | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Détecter un choc violent | 100 % des chocs du chariot d'essai au-dessus du seuil (ΔV ≥ 2,5 m/s) ; ≥ 95 % des enregistrements de crash-tests publics rejoués | T7, T0 |
| X2 | Ne pas confondre avec un nid-de-poule, un dos d'âne, un freinage | **0 fausse alerte confirmée** sur ≥ 300 km de roulage réel (avec ≥ 50 dos d'âne et pistes) ; taux rapporté pour 1 000 km. Attention : 0 événement sur 300 km prouve seulement un taux < 1 par 100 km à 95 % (règle de trois : 3 / 300) ; plus de kilomètres = preuve plus solide | T8, T9 |
| X3 | Transmettre la position GPS | Écart ≤ 10 m avec un point connu (95 % des mesures) ; position valide en ≤ 60 s après la mise sous tension | T5 |
| X4 | Portée entre deux bornes (antennes à 3 m) | Distance où ≥ 95 % des messages passent : **objectif ≥ 5 km** sur route dégagée | T3 |
| X5 | Portée véhicule → borne | ≥ 2,5 km (la moitié de l'espacement des bornes) | T4 |
| X6 | Relais sans réseau téléphonique | 100 messages sur 100 arrivent **une seule fois** à la passerelle à travers 2 relais, sans boucle | T10 |
| X7 | Délai choc → réception du SMS | ≤ 60 s dans 90 % des essais, compte à rebours d'annulation de 15 s compris (2 relais) | T11 |
| X8 | Annulation par l'occupant | Bouton « annuler » pendant 15 s ; message « annulé » si l'alerte est déjà partie | T16 |
| X9 | Coupure de l'alimentation du véhicule pendant le choc | Le boîtier continue ≥ 150 s et envoie l'alerte au moins 3 fois (à 0, 60 et 120 s) | T14 |
| X10 | Autonomie solaire des bornes | Consommation ≤ 2 Wh/jour ; ≥ 5 jours sans soleil ; batterie jamais sous 50 % sur 7 jours d'essai réel | T12 |
| X11 | Climat | Batterie ≤ 45 °C pendant la charge (boîtier blanc + pare-soleil) ; boîtiers IP65 ; 1 mois dehors sans panne | T13, T15 |
| X12 | Messages authentiques | Un message forgé (mauvaise signature) est rejeté par les relais et la passerelle | T17 |

**Contraintes :**
- **Budget :** ≈ 450 à 520 $ pour le prototype (estimation) ; budget réel **à compléter**.
- **Radio :** respecter la réglementation de Djibouti sur les bandes libres (fréquence, puissance,
  temps d'émission). Hypothèse de conception : bande 863-870 MHz, 25 mW ERP, 1 % du temps
  d'émission. **À confirmer auprès de l'autorité de régulation des télécommunications** avant tout
  essai sur le terrain.
- **Véhicule :** alimentation 12 V (voitures) **et 24 V (camions)** ; le boîtier ne doit gêner ni la
  conduite ni les airbags, et ne doit pas devenir un projectile.
- **Climat :** chaleur, poussière, sel (voir rubrique 15).
- **Sécurité et légalité :** essais au bord de la route **autorisés** et encadrés ; **jamais d'alerte
  envoyée aux vrais secours** sans accord préalable (rubrique 13).
- **Vie privée :** le boîtier n'envoie la position **qu'en cas d'alerte** (pas de suivi des
  véhicules) ; aucune position liée à un véhicule identifiable n'est publiée dans ce dépôt.

## 4. Principe de fonctionnement

### Schéma d'ensemble

```
 VÉHICULE                        BORD DE LA ROUTE (sans réseau)              ZONE COUVERTE
 ┌──────────────────┐   LoRa    ┌──────────┐  LoRa   ┌──────────┐  LoRa   ┌──────────────────┐   SMS
 │ accéléromètres   │ ───────►  │ borne 1  │ ──────► │ borne 2  │ ──────► │ passerelle       │ ─────► téléphone
 │ GPS, ESP32, LoRa │  ≤ 2,5 km │ solaire  │ ≈ 5 km  │ solaire  │ ≈ 5 km  │ ESP32+LoRa+4G    │       des secours
 │ bouton, buzzer   │           └──────────┘         └──────────┘         └──────────────────┘   (essais : numéros
 └──────────────────┘                                                                              de test)
```

### 1) Détecter le choc et le distinguer d'un nid-de-poule

L'accéléromètre mesure l'accélération du véhicule sur trois axes, 1 000 fois par seconde. La loi utile
est simple : la **variation de vitesse** pendant le choc est l'aire sous la courbe d'accélération :

```
ΔV = ∫ a(t) dt        (en pratique : ΔV ≈ Σ aᵢ × Δt, avec Δt = 1 ms)
```

Trois idées permettent de séparer un vrai choc d'un nid-de-poule :

1. **La direction.** Un nid-de-poule ou un dos d'âne secoue surtout **verticalement**. Un accident
   arrête ou pousse le véhicule **horizontalement** (choc avant, arrière, latéral). On ne compte donc
   que l'accélération **horizontale** (après avoir repéré où est la verticale grâce à la gravité, quand
   le véhicule est à l'arrêt).
2. **La force.** Un véhicule ne peut pas freiner à plus d'environ **1 g** (adhérence des pneus). Une
   accélération horizontale de **plus de 4 g** signifie que le véhicule a heurté quelque chose.
3. **La durée.** Un choc de nid-de-poule est un pic de quelques millisecondes : sa ΔV horizontale reste
   faible (≈ 0,5 m/s). Un accident à 30 km/h fait perdre ≈ 8 m/s en ≈ 0,1 s.

Règle de départ (seuils à régler par les essais, voir `docs/calculs.md`) :

| Condition | Seuil initial |
|---|---|
| Pré-déclenchement | accélération horizontale > 3 g **ou** accélération totale > 6 g |
| Choc confirmé | sur une fenêtre de 150 ms : **ΔV horizontale ≥ 2,5 m/s (9 km/h)** **et** pic horizontal ≥ 4 g |
| Contexte | vitesse GPS ≥ 20 km/h dans les 10 s avant le choc **ou** ΔV ≥ 4 m/s (rejette le boîtier qu'on fait tomber à l'arrêt) |
| Retournement | angle avec la verticale > 60° pendant plus de 3 s |
| Après le choc | compte à rebours de **15 s** (buzzer + LED) : l'occupant peut **annuler** ; à la fin, alerte si le véhicule est arrêté (< 5 km/h), retourné, ou si ΔV ≥ 6 m/s |

### 2) Connaître la position

Le module GPS reste allumé tant que le véhicule roule et garde la dernière position valide. Une petite
pile de sauvegarde sur le module permet un démarrage rapide (« démarrage à chaud », ≈ 1 s selon la fiche
technique, tant que les données des satellites ont moins de ≈ 4 h) au lieu d'environ 30 s à froid.

### 3) Transmettre sans réseau : LoRa et le relais de borne en borne

**LoRa** est une modulation radio qui étale chaque symbole dans le temps (« facteur d'étalement » SF) :
plus le SF est grand, plus le message est lent mais plus il est reçu de loin (sensibilité ≈ −132 dBm à
SF10). La portée réelle dépend surtout de la **hauteur des antennes** : près du sol, l'onde réfléchie
par la route affaiblit le signal (voir `docs/calculs.md`, modèle à deux rayons et zone de Fresnel).

**Le relais (protocole maison, simple) :**
- chaque message porte un **identifiant** (n° du boîtier + n° du message) et un **compteur de sauts** ;
- chaque borne connaît son **rang** (nombre de sauts jusqu'à la passerelle) ; elle ne relaie un message
  que s'il vient d'un rang plus élevé (le message avance toujours vers la passerelle, pas d'écho) ;
- chaque borne garde la liste des derniers messages vus et **ne relaie jamais deux fois** le même ;
- avant de relayer, elle attend un **délai aléatoire** (0 à 1 s) pour éviter que deux bornes parlent en
  même temps ;
- **accusé de réception implicite** : quand la borne suivante relaie, la précédente l'entend et arrête
  de répéter ; sinon elle répète jusqu'à 3 fois ;
- la passerelle renvoie un **accusé final** qui redescend la chaîne jusqu'au véhicule (LED verte sur le
  boîtier : « alerte reçue »).

### 4) La passerelle

Placée dans la première zone couverte, elle reçoit l'alerte LoRa et envoie un **SMS** (module 4G) aux
numéros enregistrés dans un fichier de configuration non publié. Exemple de SMS :
`ACCIDENT probable - boitier 0007 - 11.58901,43.14502 - choc 6.3 m/s - 14:02:31 UTC - lien carte`.

### 5) L'énergie

- **Boîtier véhicule :** alimenté par le véhicule (12 V ou 24 V) ; un **supercondensateur** prend le
  relais si le câble est arraché pendant l'accident (≈ 3,7 min d'autonomie, estimation).
- **Bornes :** panneau solaire 3 W + batterie **LiFePO4** 6 Ah ; la radio écoute en permanence
  (≈ 11 mA), le microcontrôleur dort entre deux messages.

## 5. Choix de conception

| Question | Options étudiées | Critères | Retenu | Pourquoi |
|---|---|---|---|---|
| Moyen de transmission | GSM/4G seul ; satellite ; radio VHF ; **LoRa** | Fonctionne sans réseau, coût, portée, autorisation | **LoRa** (+ 4G à la passerelle seulement) | Sans abonnement, faible consommation, plusieurs km ; le GSM ne marche pas là où on en a besoin ; le satellite coûte cher |
| Protocole LoRa | LoRaWAN ; Meshtastic ; **LoRa brut + protocole maison** | Relais en chaîne, simplicité, contrôle du délai | **LoRa brut** (bibliothèque RadioLib) | LoRaWAN ne relaie pas (étoile autour d'une passerelle) ; Meshtastic est utile pour un **premier essai de portée** mais n'a ni détection de choc ni contrôle fin du relais |
| Bande de fréquence | 433 MHz ; **868 MHz** | Réglementation, taille d'antenne, modules disponibles | **863-870 MHz** (hypothèse) | Bande la plus courante dans la région ; antennes courtes. **À confirmer** auprès du régulateur ; 433 MHz garde une portée un peu meilleure si autorisée |
| Module radio | **SX1276 (RFM95W)** ; SX1262 | Disponibilité, documentation, consommation | **RFM95W (SX1276)** partout | Très documenté, le même module sur tous les appareils. Le SX1262 consomme moins en réception (≈ 5 mA) : amélioration possible plus tard |
| Microcontrôleur | Arduino Nano ; **ESP32** ; STM32 | Mémoire, vitesse (1 000 mesures/s + radio + GPS), coût, habitude de la promotion | **ESP32** | Assez rapide et de mémoire, sommeil léger, déjà utilisé dans les autres projets. Le Nano manque de RAM |
| Accéléromètre de choc | MPU-6050 seul (± 16 g) ; **ADXL375 (± 200 g)** ; H3LIS331DL (± 400 g) | Ne pas saturer pendant un choc, mémoire tampon | **ADXL375** + MPU-6050 | Un crash dépasse souvent 16 g : le MPU-6050 saturerait et fausserait ΔV. L'ADXL375 a une FIFO de 32 mesures (aucune perdue) ; le MPU-6050 (gyroscope + basse accélération) sert à l'orientation et au retournement |
| GPS | **NEO-6M** ; NEO-M8N | Prix, précision | **NEO-6M** (M8N si disponible) | Suffisant (≈ 2,5 m) ; le M8N capte plus de constellations |
| Secours d'énergie du véhicule | Batterie Li-ion 18650 ; **supercondensateur** | Tenue à la chaleur d'un habitacle (> 70 °C sur un tableau de bord au soleil) | **Supercondensateur 5,5 V ≈ 10 F** | Une Li-ion chargée à 70 °C est dangereuse ; le supercondensateur tient la chaleur et suffit pour quelques minutes |
| Batterie des bornes | Plomb ; Li-ion ; LiPo ; **LiFePO4** | Chaleur, sécurité, durée de vie | **LiFePO4 3,2 V 6 Ah** | Chimie la plus stable à la chaleur, pas d'emballement thermique comme une LiPo ; plus légère que le plomb |
| Boîtier des bornes | PLA ; PETG imprimé ; **boîtier ABS/ASA IP65 du commerce, blanc** | UV, étanchéité, chaleur | **Boîtier IP65 du commerce** (supports intérieurs en PETG) | Le PLA ramollit vers 55-60 °C ; le PETG imprimé est moins étanche et vieillit aux UV ; un boîtier IP65 avec joint est fiable |
| Boîtier du véhicule | **PETG imprimé** ; boîtier du commerce | Fixation rigide, forme adaptée | **PETG** (dans l'habitacle, à l'abri des UV directs) | Forme sur mesure, fixation rigide au châssis |

**Écarté (pour ne pas reposer la question) :**
- **LoRaWAN / The Things Network** : pas de relais multi-sauts, passerelles coûteuses, dépend
  d'internet à chaque passerelle.
- **Wi-Fi ou Bluetooth** entre bornes : portée de quelques centaines de mètres seulement.
- **Batteries LiPo** dans les bornes ou dans le véhicule : risque d'incendie à la chaleur.
- **Détection par simple seuil sur la norme de l'accélération** : déclencherait sur les dos d'âne.
- **SIM800L (2G)** pour la passerelle : la 2G risque d'être arrêtée ; préférer un module 4G (SIM7600 ou
  A7670). Disponibilité de la 2G à Djibouti : à vérifier.

## 6. Dimensionnement et calculs

Résumé (détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md)). **Toutes ces valeurs
sont des estimations.**

| Grandeur | Formule / hypothèse | Valeur estimée |
|---|---|---|
| ΔV d'un choc à 30 km/h contre un obstacle | 30 km/h = 8,3 m/s perdus en ≈ 0,1 s | ΔV ≈ 8 m/s ; accélération moyenne ≈ 8,5 g (pics 20-30 g) |
| ΔV horizontale d'un nid-de-poule | ≈ 2 g horizontal pendant ≈ 20 ms | ≈ 0,4 m/s (seuil choisi : 2,5 m/s, soit ×6) |
| Freinage d'urgence | a ≤ μ·g ≈ 1 g, 150 ms | ΔV ≈ 1,5 m/s et pic ≈ 1 g : sous les deux seuils |
| Temps d'émission d'un message de 32 octets | Formule Semtech, SF10, 125 kHz, CR 4/5 | ≈ 0,45 s (SF7 : ≈ 0,07 s ; SF12 : ≈ 1,8 s) |
| Messages possibles par heure (1 % du temps) | 36 s / 0,45 s | ≈ 80 messages/h par appareil |
| Bilan de liaison borne-borne | PIRE 16 dBm + antenne 5 dBi − câble 1 dB + sensibilité 132 dB | ≈ 152 dB d'affaiblissement admissible |
| Portée borne-borne, antennes à 3 m | modèle à deux rayons, marge 15 dB | ≈ 8,0 km (théorique) → espacement prévu **5 km** |
| Portée véhicule → borne | antenne à 1,5 m, dans l'habitacle (−8 dB) | ≈ 3,6 km (≈ 5,6 km avec antenne de toit) |
| Horizon radio, antennes à 3 m | d = 4,12 (√h₁ + √h₂) km | ≈ 14 km |
| Délai choc → SMS (2 relais, 3 sauts) | 0,15 + 15 s compte à rebours + 0,45 s d'envoi + 3 × ≈ 1 s par saut + ≈ 10 s pour le SMS | ≈ 29 s (≈ 40 s si des messages sont répétés ; ≤ 60 s visés) |
| Consommation d'une borne | ≈ 13 mA sous 3,3 V, rendement 90 %, marge ×1,7 | ≈ 2 Wh/jour (valeur de conception) |
| Batterie de borne | LiFePO4 3,2 V × 6 Ah × 80 % | ≈ 15 Wh → ≈ 7,7 jours sans soleil |
| Panneau de borne | 2 Wh / (5 h × 0,55) = 0,73 W | **3 W** retenu (poussière, chaleur, recharge rapide) |
| Autonomie du supercondensateur (véhicule) | ½ × 10 F × (5,0² − 2,0²) × 85 % / 0,4 W | ≈ 220 s ≈ 3,7 min |
| Consommation du boîtier véhicule | ≈ 120 mA sous 3,3 V ≈ 0,4 W ; chaîne de convertisseurs ≈ 77 % → ≈ 0,52 W ; valeur de conception 0,7 W | ≈ 0,5 à 0,7 W pris au véhicule (≈ 45 à 60 mA sous 12 V) |

## 7. Matériel (nomenclature)

Résumé (détail, caractéristiques, matériel à éviter : [`docs/materiel.md`](docs/materiel.md)).
Prix : **estimations** en ligne fin 2026, hors port et douane ; 1 USD ≈ 177,7 FDJ.

| Ensemble | Contenu principal | Qté | Prix estimé | Statut |
|---|---|---|---|---|
| Boîtier véhicule | ESP32, RFM95W 868 MHz + antenne, ADXL375, MPU-6050, GPS NEO-6M, convertisseur LM2596HV, protection (fusible, TVS, diode), supercondensateur 5,5 V ≈ 10 F, convertisseur abaisseur-élévateur 3,3 V, bouton, buzzer, LED, boîtier PETG | 1 | ≈ 95 $ (≈ 16 900 FDJ) | À commander |
| Borne relais solaire | ESP32, RFM95W + antenne fibre de verre 5 dBi + câble, panneau 6 V 3 W, LiFePO4 3,2 V 6 Ah, chargeur LiFePO4 avec thermistance, convertisseur 3,3 V, boîtier IP65 blanc, pare-soleil, mât 3 m | 2 | ≈ 115 $ chacune (≈ 20 400 FDJ) | À commander |
| Passerelle | ESP32, RFM95W + antenne 5 dBi, module 4G (SIM7600 ou A7670), alimentation 5 V 3 A, boîtier | 1 | ≈ 110 $ (≈ 19 500 FDJ) | À commander |
| Mise au point | 2 modules INA219 (mesure de consommation), chariot d'essai, mousse, câbles | 1 lot | ≈ 20 $ | À commander / fablab |
| Carte SIM et crédit SMS de la passerelle | — | 1 | À compléter | À demander |

**Budget total estimé : ≈ 450 à 520 $ (≈ 80 000 à 92 000 FDJ)** : somme des lignes ci-dessus ≈ 455 $
(95 + 2 × 115 + 110 + 20), ≈ 500 $ avec 10 % de pièces de rechange, le haut de la fourchette couvrant les écarts de prix.
**Budget réel : à compléter.** **Fournisseurs à Djibouti : à compléter** (aucun contacté).

**Outillage :** fer à souder, multimètre (avec calibre mA), imprimante 3D (PETG), perceuse et forets
pour les boîtiers, pince à sertir SMA/N si possible, ordinateur portable, téléphone avec application de
relevé de signal, mètre ruban, GPS de référence (téléphone), échelle stable. Disponibilité au fablab :
**à compléter**.

**Matériel refusé :** batterie LiPo/Li-ion dans les boîtiers exposés à la chaleur, MPU-6050 seul pour la
détection de choc (sature à 16 g), PLA, module SIM800L (2G), modules LoRa 433 MHz mélangés avec des
868 MHz, antennes « 10 dBi » sans fiche technique. Détail dans `docs/materiel.md`.

## 8. Alimentation et câblage

### Boîtier véhicule

```
 12/24 V (prise accessoire ou + après contact)
   │
 [fusible 1 A] ─ [diode Schottky SS34, anti-inversion] ─┬─ [TVS SMBJ36A vers masse]
                                                        │
                                              [LM2596HV réglé à 5,3 V]
                                                        │ 5,3 V
                       ┌──────────[4,7 Ω 2 W]───────────┤
                       │                                │
              [supercondensateur 5,5 V ≈ 10 F]     [diode D2]
                       │                                │
                   [diode D3] ─────────────────────── 5V_SYS ── [abaisseur-élévateur 3,3 V] ── 3V3
                                                                       │
                                     ESP32 (broche 3V3), RFM95W, GPS, ADXL375, MPU-6050
```

- Le LM2596**HV** accepte jusqu'à 60 V à l'entrée : il supporte le 24 V des camions et ses surtensions
  (la diode TVS écrête les pointes au-delà d'environ 40 V ; le fusible protège le câble).
- Le supercondensateur se charge lentement par la résistance de 4,7 Ω ; si le 12/24 V disparaît, il
  alimente `5V_SYS` par la diode D3.
- Un pont diviseur (100 kΩ / 10 kΩ) sur l'entrée 12/24 V permet de savoir si l'alimentation du véhicule
  est présente (et donc si le moteur tourne : > 13 V).
- **Masse commune** à tous les modules. Fil d'alimentation fixé et protégé (gaine) ; aucun fil ne passe
  près des airbags ni des pédales.

**Tableau des broches (ESP32, boîtier véhicule) — prévision :**

| Fonction | Broche ESP32 | Remarque |
|---|---|---|
| SPI SCK / MISO / MOSI | GPIO18 / GPIO19 / GPIO23 | Partagé RFM95W + ADXL375 |
| RFM95W NSS / RST / DIO0 / DIO1 | GPIO5 / GPIO14 / GPIO26 / GPIO33 | DIO0 = fin d'émission / réception |
| ADXL375 CS / INT1 | GPIO4 / GPIO34 | INT1 = FIFO pleine ou choc (GPIO34 : entrée seule) |
| I²C SDA / SCL | GPIO21 / GPIO22 | MPU-6050 (adresse 0x68) |
| GPS TX → ESP32 RX2 / ESP32 TX2 → GPS RX | GPIO16 / GPIO17 | 9 600 bauds |
| Bouton « annuler » | GPIO32 | Vers la masse, rappel interne |
| Bouton « SOS manuel » | GPIO13 | Vers la masse, appui long 3 s |
| Buzzer (via transistor 2N2222) | GPIO25 | — |
| LED rouge (alerte) / LED verte (accusé reçu) | GPIO27 / GPIO2 | Résistances 330 Ω |
| Tension 12/24 V (pont diviseur) | GPIO35 | ADC1, entrée seule |
| Tension du supercondensateur (pont 100 k / 100 k) | GPIO39 | ADC1, entrée seule |

### Borne relais

```
 Panneau 6 V 3 W ── [diode Schottky] ── chargeur LiFePO4 (3,6 V, thermistance collée à la batterie)
                                               │
                                        LiFePO4 3,2 V 6 Ah ── [fusible 2 A]
                                               │
                                [abaisseur-élévateur 3,3 V] ── ESP32 + RFM95W
                                               │
                     pont diviseur 100 k / 100 k → GPIO35 (tension batterie)
```

- Vérifier que la tension **à vide** du panneau « 6 V » (souvent 7 à 8 V) ne dépasse pas la tension d'entrée
  maximale du chargeur LiFePO4 choisi (certains modules s'arrêtent à 6 V) : à contrôler à l'achat
  (`docs/materiel.md`). Courant de charge maximal ≈ 3 W / 6 V = 0,5 A, soit ≈ 0,08 C pour 6 Ah : sans danger.
- La carte ESP32 est alimentée **par sa broche 3V3** (on contourne son régulateur et sa LED
  d'alimentation, qui gaspillent de l'énergie). Une carte ESP32 « basse consommation » est préférable
  (voir `docs/materiel.md`).
- Capteur de température DS18B20 (GPIO27, rappel 4,7 kΩ) collé contre la batterie : la charge est
  **coupée par le programme au-dessus de 45 °C** si le chargeur n'a pas de thermistance.
- Antenne reliée par un câble coaxial court (≤ 1 m) avec parafoudre ou au moins mise à la terre du mât.

**Broches de la borne (prévision) :** SPI et RFM95W comme le boîtier véhicule ; GPIO35 tension
batterie ; GPIO27 DS18B20 ; GPIO25 coupure de la charge (1 = interdite) ; GPIO2 LED d'état (éteinte en
fonctionnement normal).

### Passerelle

Alimentation 5 V 3 A sur secteur (ou solaire renforcé, voir `docs/calculs.md`). Le module 4G demande
des **pointes de courant d'environ 2 A** : alimentation séparée de 3,8 à 4,2 V (ou 5 V selon le module)
avec un condensateur de 1 000 µF au plus près du module. Liaison série avec l'ESP32 sur GPIO16 / GPIO17
(le GPS n'existe pas sur la passerelle) ; broche de mise en marche du module sur GPIO15.

## 9. Fabrication et mécanique

Détail et réglages : [`docs/fabrication.md`](docs/fabrication.md).

| Pièce | Procédé | Points clés |
|---|---|---|
| Boîtier véhicule | Impression 3D **PETG**, 4 parois, remplissage 40 % | Fixation **rigide** sur une partie solide du véhicule (pas sur une mousse ou un tableau de bord souple) ; flèche gravée indiquant l'avant ; trappe pour le bouton annuler |
| Platine véhicule | Plaque à souder 7 × 9 cm, barrettes femelles | Modules démontables ; accéléromètre vissé (pas collé) près du point de fixation |
| Borne relais | Boîtier ABS/ASA IP65 blanc ≈ 200 × 120 × 75 mm, presse-étoupes, aérateur à membrane, sachet déshydratant | Pare-soleil en tôle ou PETG au-dessus du boîtier ; batterie dans la partie la plus ombragée |
| Mât | Tube acier galvanisé ≈ 3 m (6 m en option), pied lesté ou scellé, colliers inox | Antenne verticale au sommet, panneau orienté **plein sud**, incliné ≈ 15° (latitude de Djibouti ≈ 11,6° N) |
| Chariot d'essai de choc | Planche à roulettes ou chariot sur rampe + butée avec mousse | Reproduire des ΔV de 1 à 4 m/s sans danger (rubrique 13) |

**Ordre de montage :** voir `docs/fabrication.md` (étapes F1 à F10, chaque étape suivie d'une
vérification).

## 10. Programme

Le programme est **écrit** (25/12/2026) dans [`firmware/sentinelle/`](firmware/sentinelle/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 dans les quatre rôles : véhicule 440 653 octets (33 %), borne 368 165 (28 %), passerelle 375 987 (28 %), test de portée 354 350 (27 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec une vraie radio** : la portée et les fausses alertes restent à mesurer.

**Un seul programme pour toutes les cartes :** le rôle (véhicule, borne, passerelle, essai de portée) se choisit dans `config.h`.

| Rôle | Ce que fait la carte |
|---|---|
| `ROLE_VEHICULE` | Lit l'accéléromètre à 800 Hz dans une tâche à part, détecte le choc ou le retournement, compte à rebours, alerte, enregistre 2 s de mesures |
| `ROLE_BORNE` | Écoute, relaie, dort entre deux messages, envoie son état toutes les 6 h, coupe la charge au-dessus de 45 °C |
| `ROLE_PASSERELLE` | Vérifie la signature, envoie un SMS par accident, puis l'accusé final |
| `ROLE_PING` | Essais de portée T1 à T4 |

**Machine d'états du boîtier véhicule :**

```
SURVEILLANCE ──(pré-déclenchement)──► ANALYSE (150 ms)
     ▲                                   │ choc confirmé
     │ annulé / faux choc                ▼
     └──────────────────────────── COMPTE_A_REBOURS (15 s, buzzer)
                                         │ fin, véhicule arrêté ou retourné
                                         ▼
                                  ALERTE_ENVOYEE (répétition toutes les 60 s, ≤ 1 % du temps)
                                         │ accusé final reçu            │ bouton annuler
                                         ▼                              ▼
                                  ACQUITTEE (LED verte)          ANNULEE (message « annulé »)
```

### Format du message (32 octets)

| Champ | Octets | Contenu |
|---|---|---|
| Version / type | 1 + 1 | Alerte, annulation, accusé, état de borne, ping |
| N° de l'émetteur d'origine | 4 | Numéro du boîtier (pas la plaque) |
| N° du message | 2 | Nouveau à **chaque** envoi, répétitions comprises (anti-doublon) |
| Sauts / rang | 1 + 1 | Compteur de sauts (max 15), rang de l'émetteur courant |
| Latitude, longitude | 4 + 4 | Entiers en 10⁻⁷ degré |
| Heure GPS (UTC) | 4 | Secondes depuis 1970 |
| ΔV, pic, vitesse avant choc | 1 + 1 + 1 | 0,1 m/s ; g ; km/h |
| Drapeaux | 1 | Position valide, retournement, alimentation coupée, SOS manuel |
| N° d'accident | 2 | Le même pour toutes les répétitions : un seul SMS par accident |
| Signature | 4 | HMAC-SHA256 tronqué (clé dans `config.h`) |

### Signature des messages

La signature (4 octets d'un HMAC-SHA256) ne couvre que les champs que les bornes **ne modifient pas** : les
champs « sauts » et « rang » changent à chaque relais et sont donc **exclus** du calcul. Un numéro de message
croissant par boîtier permet de refuser les anciens messages rejoués. 4 octets = 1 chance sur 2³² de
deviner une signature : suffisant pour un prototype (à réexaminer avant un vrai déploiement).

### Fichiers

```
firmware/sentinelle/
  sentinelle.ino      choisit le rôle, commandes au clavier
  detection.h         choc, retournement, états du boîtier, seuils      (logique pure, testée)
  protocole.h         message, relais, temps d'émission, un SMS par accident   (logique pure, testée)
  signature.h         HMAC-SHA256                                       (logique pure, testée)
  radio.h             module LoRa, file d'émission
  vehicule.h  borne.h  passerelle.h  ping.h   le matériel de chaque rôle
  config.exemple.h    modèle de réglages (publié) ; config.h, avec la clé et les numéros, n'est JAMAIS publié
logiciel/
  rejouer_crash.cpp   rejoue un enregistrement avec le même detection.h que l'ESP32 (essai T0)
  analyse_portee.py   tableau taux / distance (essais T1 à T4)
tests/                test_sentinelle.cpp (logique), test_analyse_portee.py
```

### Mise en route

1. Arduino IDE : carte **esp32 d'Espressif**, bibliothèques `RadioLib` (8.0.0), `TinyGPSPlus` (1.0.3), `OneWire`, `DallasTemperature`.
   ADXL375, MPU-6050 et module 4G sont pilotés directement.
2. Copier `config.exemple.h` en `config.h` : rôle, numéro de la carte, et **la même clé** sur toutes les cartes.
3. **Visser l'antenne avant d'alimenter** : une radio qui émet sans antenne peut être détruite.
4. Essai sur table : une carte véhicule, une borne, une passerelle. Mettre `MODE_OBSERVATION false`, taper `c` sur le véhicule (choc
   simulé), attendre 15 s : la passerelle écrit le SMS et la LED verte du véhicule s'allume.
5. Dans le véhicule : garé à plat, taper `z` pour enregistrer la verticale.

**Réglages prudents par défaut :** le véhicule est en mode observation (il n'émet jamais) et la passerelle écrit les SMS sans les envoyer
(`SMS_REELS false`). Tous les SMS commencent par « ESSAI ».

| Rôle | Commandes (Moniteur série) |
|---|---|
| Véhicule | `i` mesures, `z` verticale, `c` choc simulé, `d` liste des chocs, `d 3` enregistrement n° 3, `effacer` |
| Borne | `i` état, `e` envoyer l'état (mettre `DORMIR false` pour utiliser le Moniteur série) |
| Passerelle | `i` état |
| Portée | `g 50` lancer 50 messages (émetteur), `d 1500` noter la distance (écoute), `sf 7` changer le facteur d'étalement |

### Choix faits en écrivant le programme

- **Chaque répétition a un nouveau numéro.** Avec le même numéro, une borne qui avait déjà vu l'alerte l'aurait ignorée : une alerte perdue au
  milieu de la chaîne n'aurait jamais pu repasser. Le numéro d'accident évite les SMS en double.
- **La verticale vient du MPU-6050**, pas de l'ADXL375 : un zéro faux de 0,4 g donnerait ≈ 20° d'erreur. Les deux capteurs doivent être montés
  dans le même sens. La verticale n'est jamais corrigée si l'angle dépasse 15° : un véhicule couché ne doit pas devenir « normal ».
- **Sans GPS** (tunnel, démarrage), un choc est gardé : l'occupant a 15 s pour annuler.
- **L'accusé ne part que si le réseau a accepté le SMS.** Si le SMS échoue, le véhicule continue de répéter et la passerelle réessaie.
- **La règle du 1 % est appliquée par le programme**, avec la moitié du temps réservée aux alertes.

### Limites connues

- **Essais de portée longs :** avec la règle du 1 %, un message SF10 toutes les 45 s, donc **200 messages ≈ 2 h 30 par point**. Pour T3 (7 points),
  prévoir 50 messages par point (≈ 40 min) ou demander au régulateur une bande à 10 % du temps.
- **Retournement avec le contact coupé :** si le boîtier dort, il se réveille au mouvement mais perd les premières millisecondes du choc.
- **Coupure de charge de la borne :** la sortie GPIO 25 (à 1 = charge interdite) est **ajoutée** au schéma ; elle va vers l'entrée thermistance ou
  « CE » du chargeur, à vérifier sur sa fiche.
- 4 octets de signature et une clé commune à toutes les cartes : suffisant pour un prototype, pas pour un vrai déploiement.

### Tests de la logique

Les tests sont exécutés **par le compilateur** (`static_assert`, ≈ 1 min 30) : exemples officiels de SHA-256 et HMAC, message modifié octet par octet
(T17), chocs de synthèse (30 km/h, nid-de-poule, dos d'âne, freinage, coup de poing, chariot de T7), états du boîtier (T14, T16), et une chaîne
de 3 bornes : 100 alertes sur 100 arrivent une seule fois (T10), puis avec 30 % de messages perdus sur chaque liaison. Ce sont des
**simulations** : elles ne remplacent ni T3, ni T7, ni T9. `rejouer_crash.cpp` : syntaxe vérifiée, pas encore exécuté (pas de g++ sur le poste).

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. **Une étape n'est finie que lorsque son essai passe.** Les durées sont
des **estimations** pour une équipe à temps partiel. Les deux points de vigilance du dossier (portée,
fausses alertes) sont traités **tôt**.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Demandes : bande radio autorisée, accord pour essais au bord de la route, encadrant présent ; relevé des zones sans réseau sur un trajet | Réponses écrites ; carte du relevé (T2, partie réseau) | 2-4 semaines (en parallèle) | — |
| 1 | Deux ESP32 + RFM95W au labo : programme `sentinelle` en `ROLE_PING` | T1 : ≥ 99 messages sur 100, RSSI et SNR affichés | 1-2 séances | Matériel reçu |
| 2 | Portée sur le campus puis **sur une route de la région** (antennes sur mâts de 3 m), SF7 à SF12 | T2, **T3** : courbe taux de réception / distance ; distance à 95 % notée | 3-4 séances | Étapes 0 et 1, autorisation |
| 3 | Portée véhicule → borne (antenne dans l'habitacle, puis sur le toit) | T4 | 1-2 séances | Étape 2 |
| 4 | GPS seul, accéléromètres seuls : précision, démarrage, cadence de 1 000 mesures/s sans perte | T5, T6 | 2 séances | — |
| 5 | Détection sur PC : `detection.h` + rejeu de crash-tests publics et d'enregistrements synthétiques | T0 | 2-3 séances | — |
| 6 | Détection sur l'ESP32 avec le chariot et les faux chocs | T7, T8 | 2-3 séances | Étapes 4 et 5 |
| 7 | Boîtier véhicule complet : alimentation 12/24 V, supercondensateur, compte à rebours, annulation | T14, T16 | 3 séances | Étape 6 |
| 8 | Roulages en **mode observation** (aucune émission d'alerte), réglage des seuils | **T9** : 0 fausse alerte confirmée sur ≥ 300 km | 3-6 semaines (trajets réguliers) | Étape 7 |
| 9 | Relais : 3 cartes au labo, anti-doublon, rang, accusés ; passerelle SMS vers un téléphone de test ; signature | T10, T17, puis T11 au labo | 3-4 séances | Étape 1 |
| 10 | Bornes solaires : consommation sur 24 h, 7 jours au soleil, température dans le boîtier | T12, T13 | 2 semaines | Étape 9 |
| 11 | **Démonstration complète sur le terrain** : véhicule à l'arrêt (choc simulé par le bouton SOS ou par le chariot), 2 bornes, passerelle | T11 sur le terrain ; T15 (1 mois dehors) | 2 séances + 1 mois | Étapes 2 à 10 |
| 12 | Améliorations : véhicules qui relaient pour les autres, SX1262, écoute périodique (CAD), tableau de bord | À définir | — | Étape 11 |

**Jalons :** liaison et portée mesurées (fin étape 3) ; détection validée au labo (fin étape 6) ;
chaîne complète au labo (fin étape 9) ; démonstration terrain (fin étape 11). Dates : **à compléter**.

## 12. Essais

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). Aucun essai n'a encore été fait.

| N° | Essai | Méthode (résumé) | Résultat attendu | Statut |
|---|---|---|---|---|
| T0 | Détection sur PC | Rejeu de crash-tests publics + nids-de-poule enregistrés | ≥ 95 % des crashs détectés, 0 faux sur les roulages | À faire |
| T1 | Liaison LoRa au labo | 100 messages numérotés | ≥ 99/100, RSSI/SNR notés | À faire |
| T2 | Portée en ville / campus et relevé réseau | Distance croissante, plusieurs SF | Courbe taux / distance | À faire |
| T3 | **Portée réelle entre deux bornes sur route** | Mâts 3 m, 200 messages par point | Distance à 95 % ≥ 5 km (objectif) | À faire |
| T4 | Portée véhicule → borne | Véhicule qui s'éloigne, antenne intérieure / toit | ≥ 2,5 km | À faire |
| T5 | GPS | Point connu, démarrage froid / chaud | ≤ 10 m (95 %), ≤ 60 s à froid | À faire |
| T6 | Accéléromètres | 1 g sur chaque axe, cadence | ± 5 % ; 0 mesure perdue | À faire |
| T7 | Chariot sur rampe | ΔV de 1 à 4 m/s | Détecté au-dessus de 2,5 m/s, pas en dessous | À faire |
| T8 | Faux chocs au labo | Chutes, coups, porte, secousses | 0 alerte confirmée sur 50 | À faire |
| T9 | **Roulages réels (taux de fausses alertes)** | Mode observation, ≥ 300 km | 0 fausse alerte confirmée | À faire |
| T10 | Relais multi-sauts | 3 bornes, 100 alertes | 100/100, une seule fois, pas de boucle | À faire |
| T11 | **Délai choc → réception** | 20 alertes, heures GPS / passerelle | ≤ 60 s dans 90 % des cas | À faire |
| T12 | Autonomie solaire | INA219 24 h + 7 jours dehors | ≤ 2 Wh/j ; batterie ≥ 50 % | À faire |
| T13 | Température dans la borne | Sonde, plein soleil, été | Batterie ≤ 45 °C en charge | À faire |
| T14 | Coupure d'alimentation véhicule | Débrancher pendant l'alerte | ≥ 150 s de marche, ≥ 3 envois (0, 60, 120 s) | À faire |
| T15 | Endurance 1 mois dehors | Bornes sur site | Aucune panne, état reçu toutes les 6 h | À faire |
| T16 | Annulation | Bouton pendant / après le compte à rebours | Pas d'envoi / message « annulé » reçu | À faire |
| T17 | Message forgé | Signature fausse | Rejeté partout | À faire |

## 13. Sécurité

Ce projet n'a ni haute tension ni batterie LiPo, mais **les essais se font au bord de routes
fréquentées par des camions, en pleine chaleur**, et dans des véhicules. Ces règles sont
**obligatoires**.

| Risque | Protection prévue |
|---|---|
| **Circulation** pendant les essais de portée (T3, T4, T11) | **Autorisation** préalable (autorités compétentes, à préciser) ; **un encadrant informé et, pour les sorties sur route, présent ou désigné** ; au moins 3 personnes ; gilets haute visibilité ; véhicules garés **hors de la chaussée** ; mâts installés loin du bord ; jamais de travail sur la chaussée ; pas d'essai de nuit |
| **Chaleur** (insolation, déshydratation) | Essais tôt le matin ou en fin d'après-midi ; 3 L d'eau par personne ; ombre (parasol) ; téléphone chargé ; ne jamais laisser une personne seule |
| **Conduite** pendant les roulages (T9) | Le conducteur ne fait **que conduire** ; un passager gère l'ordinateur ; code de la route respecté ; **aucun freinage brusque ni choc volontaire** pour « tester » |
| Boîtier dans l'habitacle | Fixation rigide (il ne doit pas devenir un projectile) ; hors de la zone des airbags et des pédales ; câbles attachés |
| **Pas de crash réel** | Les chocs sont reproduits **uniquement** avec le chariot d'essai (masse ≤ 5 kg, vitesse ≤ 4 m/s, butée en mousse, personne dans l'axe) et par rejeu de données publiques |
| Électricité du véhicule (12/24 V, forts courants de la batterie) | Fusible 1 A **au plus près** du point de raccordement ; branchement sur la prise accessoire ou par un électricien auto ; jamais directement sur les bornes de la batterie sans fusible |
| Batteries LiFePO4 des bornes | Chargeur adapté LiFePO4 (3,6 V) ; coupure de la charge au-dessus de 45 °C ; fusible 2 A ; pas de batterie abîmée ou gonflée ; transport dans une boîte isolée |
| Mât et échelle | Installer les mâts au sol puis les dresser à deux ; échelle tenue ; pas d'installation par vent fort |
| Foudre | Mât relié à la terre ; antenne débranchée si orage annoncé pendant un essai |
| **Fausse alerte aux vrais secours** | Pendant tout le projet, les SMS partent **uniquement vers des téléphones de test de l'équipe**. Aucun lien avec les secours sans **accord écrit** des services concernés et de l'université |
| Réglementation radio | Fréquence, puissance et temps d'émission conformes à l'autorisation obtenue ; **pas d'essai sur le terrain avant confirmation** |
| Vie privée | Position envoyée seulement en cas d'alerte ; aucune plaque d'immatriculation dans les messages ; journaux de roulage anonymisés avant publication (pas de trajet identifiable dans ce dépôt) |

## 14. Coût, énergie et impact

**Coût de fabrication (estimation) :** ≈ 95 $ le boîtier véhicule prototype (≈ 40 à 60 $ en petite
série, estimation), ≈ 115 $ la borne, ≈ 110 $ la passerelle.

**Coût d'utilisation :**
- **Bornes :** énergie solaire, 0 FDJ d'électricité ; batterie LiFePO4 à remplacer tous les ≈ 5 ans
  (estimation, plus tôt si elle chauffe).
- **Boîtier véhicule :** ≈ 0,7 W (valeur de conception) pendant la conduite ; pour 8 h/jour, ≈ 2 kWh/an
  (0,7 × 8 × 365) pris à l'alternateur (négligeable).
- **Passerelle sur secteur :** ≈ 0,2 W en moyenne → ≈ 1,75 kWh/an × 0,28 $ ≈ 0,5 $/an ≈ **90 FDJ/an**
  (estimation) + abonnement SIM et SMS (**à compléter**).

**Exemple de déploiement (estimation, à refaire avec les vraies mesures de portée) :** une zone sans
réseau de 50 km, passerelle à une extrémité, bornes tous les 5 km (à 5, 10, … 50 km) → 10 bornes ≈
1 150 $ + 1 passerelle ≈ 110 $, soit ≈ 1 260 $ (≈ 224 000 FDJ).

**Service rendu :** réduire le délai d'alerte de « jusqu'au passage d'un autre véhicule » à moins d'une
minute (objectif, essai T11). L'effet réel sur les secours dépend de leur organisation : **à étudier
avec les services concernés**.

**À grande échelle :** équiper les camions du corridor Djibouti–Éthiopie (par les transporteurs ou les
assurances) et poser des bornes dans les zones blanches. Les bornes pourraient aussi transmettre
d'autres données (météo, état de la route). Limite : sans borne à portée, l'alerte attend qu'une borne
ou un autre véhicule équipé passe à portée (étape 12 du plan).

## 15. Entretien et durabilité

| Contrainte | Mesure prévue | Entretien |
|---|---|---|
| Chaleur | Boîtiers **blancs** + **pare-soleil** ; batterie LiFePO4 à l'ombre, coupure de charge > 45 °C ; supercondensateur (pas de Li-ion) dans le véhicule ; PETG (jamais PLA) | Vérifier les températures reçues (message d'état toutes les 6 h) |
| Poussière | Boîtiers IP65, presse-étoupes, aérateur à membrane | Nettoyer le panneau tous les 1 à 3 mois (fréquence à mesurer : baisse de charge visible dans les messages d'état) |
| Air salin (bornes près de la côte) | Vernis de tropicalisation sur les cartes, visserie **inox A4**, connecteurs N étanchés (ruban auto-amalgamant) | Inspection visuelle tous les 6 mois |
| UV | Boîtier ABS/ASA traité UV, câbles noirs résistant aux UV | Remplacer les colliers plastiques tous les ans |
| Vol / vandalisme | Mât de 3 m, boîtier fermé par vis inox, aspect discret | — |
| Pièces d'usure | Batterie (≈ 5 ans, estimation), joint, déshydratant | Changer le sachet déshydratant à chaque ouverture |
| Vibrations (véhicule) | Modules vissés, connecteurs verrouillés, colle de maintien sur les gros composants | Contrôle à chaque relevé de journal |

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir : distance de portée mesurée (T3, T4) comparée aux ≈ 8,0 km
et ≈ 3,6 km estimés ; taux de détection et de fausses alertes (T0, T7 à T9) ; délai mesuré (T11) ;
consommation réelle des bornes (T12) comparée aux ≈ 2 Wh/jour ; ce qui marche, ce qui ne marche pas,
améliorations.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 19 décembre 2026 | Dossier complet rédigé à partir de la fiche du dossier de présentation : cahier des charges, calculs, nomenclature, plan, fiches d'essais. Aucun matériel commandé, aucun essai fait. |
| 19 décembre 2026 | Relu et corrigé : fichiers manquants créés (`CLAUDE.md`, `docs/materiel.md`, `docs/fabrication.md`, `docs/essais.md`) ; calculs refaits avec python3 ; portée véhicule → borne 3,5 → 3,6 km et borne → borne 7,9 → 8,0 km (3,56 et 7,98 km) ; courant de charge 0,5 A = 0,08 C (et non « ≤ 0,5 C » avec la mauvaise comparaison) ; consommation véhicule : 120 mA sous 3,3 V (≈ 0,4 W) et non sous 5 V, chaîne de convertisseurs ≈ 77 % → 0,52 W (0,7 W gardé comme valeur de conception) ; exemple de déploiement 50 km : 10 bornes (et non 11) ≈ 1 260 $ ; exigence X9/T14 rendue cohérente avec la répétition toutes les 60 s (≥ 150 s, 3 envois à 0, 60, 120 s ; supercondensateur ≈ 220 s) ; pire cas du délai (≈ 40 s) corrigé ; signature : champs sauts/rang exclus ; remarque statistique sur « 0 fausse alerte sur 300 km » ; vérification de la tension à vide du panneau ; budget détaillé ligne par ligne ; chariot d'essai : durée d'arrêt nécessaire pour atteindre 4 g. Aucun code à vérifier (aucun programme). |
| 25/12/2026 | Programme écrit (`firmware/sentinelle/`), outils PC et tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 dans les quatre rôles : véhicule 440 653 octets (33 %), borne 368 165 (28 %), passerelle 375 987 (28 %), test de portée 354 350 (27 %) ; tests de la logique réussis. Aucun essai sur carte ni par radio, aucun matériel. |
| À compléter | — |

## 18. Références et licences

- Fiche U-08 du dossier de présentation de la promotion Electric Engineering 3 (2026-2027).
- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Semtech, fiche technique **SX1276/77/78/79** (sensibilité, consommation) et note **AN1200.13**
  « LoRa Modem Designer's Guide » (calcul du temps d'émission).
- HopeRF, fiche technique **RFM95W**.
- Analog Devices, fiche technique **ADXL375** (± 200 g, FIFO).
- TDK InvenSense, fiche technique **MPU-6000/MPU-6050**.
- u-blox, fiche technique **NEO-6** (précision, temps de démarrage).
- ETSI EN 300 220 (règles européennes des bandes 863-870 MHz, servant d'hypothèse) ; réglementation de
  Djibouti : **à compléter**.
- NHTSA (États-Unis), base de données publique des crash-tests (enregistrements d'accéléromètres), pour
  l'essai T0 ; conditions d'utilisation à vérifier.
- Global Solar Atlas (Banque mondiale / Solargis) : ensoleillement de Djibouti (à consulter pour
  remplacer l'hypothèse de 5 h).
- Règlement (UE) 2015/758 (eCall), pour la comparaison.
- Bibliothèques : RadioLib (MIT), TinyGPSPlus (LGPL-2.1), Adafruit ADXL375 et MPU6050 (BSD), TinyGSM
  (LGPL-3.0). Meshtastic (GPL-3.0) seulement pour un premier essai de portée, sans reprise de code.
- Aucun code repris pour l'instant.
