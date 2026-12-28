# Projet E-07 : Le volant d'inertie

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : peut-on stocker de l'électricité dans un mouvement de rotation ? Défi : stocker sans procédé
chimique et restituer instantanément lors d'une coupure. Solution : **disque lourd mis en rotation par un
moteur ; à la coupure, le même moteur fonctionne en générateur**. Fonctions : stocker sous forme
cinétique, restituer instantanément, maintenir l'alimentation pendant une coupure brève. Permet de
**comparer sur un même banc volant et batterie** : énergie stockée, pertes par heure, temps de réponse.
Composants : disque, machine réversible + contrôleur, roulements, carter. Mesures : **énergie stockée,
perte de vitesse par heure, durée d'alimentation pendant une coupure**. Faisabilité « bonne » (mécanique
simple). Vigilance : **carter de protection et vitesse maximale limitée**.

## Statut (19/12/2026)

Dossier de conception complet (README + docs). **Programme écrit le 25/12/2026. Rien de commandé, rien
de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Disque** : acier S235/S275 découpé puis **tourné**, Ø 200 × 20 mm, ≈ 4,93 kg, J ≈ 0,0247 kg·m²,
  alésage Ø 20 H7 + clavette 6 mm + 2 bagues d'arrêt. Fonte (disque de musculation, de frein) et plastique refusés.
- **Vitesse** : service **3 000 tr/min** (≈ 1,2 kJ ≈ 0,34 Wh, bord à 31 m/s) ; limites logicielles par
  phase 1 000 / 1 500 / 3 000 tr/min (arrêt à + 5 %) ; **maximum physique ≈ 4 560 tr/min** fixé par
  24 V × 190 KV. Contrainte au bord de l'alésage ≈ 6 MPa (15 MPa au maximum physique) : marge ≥ 16.
- **Axe vertical** : arbre C45 Ø 20, 2 paliers **UCF204** (bas sous la plaque de base, haut sur la plaque
  haute) ; 3ᵉ bague d'arrêt posée sur le palier haut qui porte le poids. Vitesse critique ≈ 20 000 tr/min.
- **Carter** : anneau en tube acier Ø 273 × 6,3 mm, h 80 mm, serré entre plaques d'acier 350 × 350 × 10
  (base) et × 8 (haut) par 4 tiges M12 8.8 ; hublot polycarbonate pour le tachymètre ; capot sur l'accouplement.
- **Équilibrage statique** sur deux règles, objectif G6.3 : ≤ 1,1 g à 90 mm.
- **Machine** : brushless **6354 190 KV à capteurs Hall** (K_e ≈ 0,050 V·s/rad, ≈ 15,8 V à 3 000 tr/min)
  + contrôleur **ZS-X11H** commandé en PWM par l'ESP32 (niveau 3,3 → 5 V ; logique EN à vérifier).
  Moteur à balais MY1016 refusé (≈ 30 W de pertes à vide), ESC de drone refusé (décroche), VESC = amélioration.
- **Électrique (architecture « en ligne »)** : alimentation Mean Well **LRS-150-24** → F1 → **S1 « réseau »**
  (coupure simulée) → D1 MBR3045 → INA226 → **bus 24 V** (2 × 2 200 µF) → ZS-X11H (via S2) et
  **LTC3780** → 12 V → INA219 → charge (lampe 5 W ou 15 Ω ≈ 9,6 W) + bobine K1.
  Mode générateur **passif** : phases → **pont triphasé** → nœud G → D2 → bus. Aucune commutation.
- **Frein** : relais auto **K1 fermé au repos** + résistance **2,2 Ω 100 W** sur le nœud G ;
  bobine alimentée par le 12 V via le contact B de l'arrêt d'urgence et un IRLZ44N (GPIO 32).
  Arrêt d'urgence 2 NF : A sur EN du ZS-X11H, B sur K1. 3 000 → 300 tr/min en ≈ 62 s.
- **Mesures** : TCRT5000 (marque alu sur fond noir), tachymètre laser de référence, MPU-6050 (vibrations,
  arrêt automatique), 3 DS18B20, INA226 (0x40) + INA219 (0x41). ESP32 alimenté par un **portable sur
  batterie** pendant les mesures. Broches : rubrique 8 du README.
- **Comparaison** : batterie **4S 18650 + BMS** sur le même bus (F3, S3, D3), disque arrêté ; autodécharge sur 7 jours.

## Estimations clés (à confirmer)

Pertes à 3 000 tr/min ≈ 7,5 W (paliers 0,006 + moteur 0,013 + air 0,005 N·m) ; moitié de l'énergie
perdue en ≈ 100 s, arrêt ≈ 6 min (perte par heure = 100 %). Maintien : ≈ 57 s à 5 W utiles, ≈ 40 s à
10 W (+ 2,5 W d'auxiliaires, jusqu'à bus 6 V ≈ 1 520 tr/min, il reste ≈ 26 % de l'énergie). Charge 0 → 3 000 en
≈ 90 s, ≈ 2,2 A, ≈ 1,9 kJ au réseau. Rendement aller-retour ≈ 20 % (15-25 %). Vitesse d'éclatement idéale
≈ 18 200 tr/min (6 × la vitesse de service) ; énergie à absorber par le carter si le disque se libère ≤ 1,2 kJ. Budget ≈ 500 USD (≈ 575 avec imprévus, ≈ 102 200 FDJ).

## Programme (écrit le 25/12/2026, jamais essayé)

`firmware/volant_banc/` : logique pure dans `banc.h` ; détail : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrai banc 348 255 octets (26 %), simulation 333 191 octets (25 %) ; tests de la logique réussis.
`appliquer()` est la seule fonction qui commande le moteur et le frein. `MODE_SIMULATION true` et `PHASE 1` (1 000 tr/min, sans disque) **doivent
rester les valeurs publiées** ; monter la phase seulement après l'essai réussi et avec l'encadrant. 1 kΩ vers la masse sur GPIO 25 et 26 :
sinon ESP32 débranché = moteur à fond. Tests : `tests/test_volant.cpp`, exécuté par le compilateur ; **le relancer après toute modification**.

## Prochaines étapes

1. Faire valider calculs et sécurité par les encadrants ; trouver le lieu d'essai et l'atelier d'usinage.
2. Essai S0 sur une carte seule (`MODE_SIMULATION true`).
3. Commander le matériel ; E1 (moteur seul, K_e, frein), puis E0/E2 (disque), E3 → E8.

## À compléter (informations de l'équipe)

Budget réel et qui paie, matériel du fablab (imprimante 3D, perceuse à colonne, oscilloscope,
tachymètre), atelier d'usinage, lieu d'essai validé, fournisseurs et prix réels à Djibouti, dates.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
