# Fabrication et montage (E-07)

Rien n'est encore fabriqué (19/12/2026). Ces étapes sont le plan prévu ; noter dans chaque étape les
cotes réelles, les réglages et une photo (`docs/photos/`, nommer les fichiers `etapeN-description.jpg`).
Atelier d'usinage, fablab et outils disponibles : **à compléter**.

## Vue d'ensemble

```
                    ┌──────────┐  moteur 6354 190 KV
                    └────┬─────┘
                ║ ║ ║    │         3 entretoises M5 × 50 + plaque alu 6 mm
                    ┌────┴────┐    accouplement à mâchoires 8 × 20 (sous capot)
   ═════════════════╪═════════╪═══════════  palier UCF204 haut vissé SUR la plaque haute
   ═════════════════════════════════════════ plaque haute acier 350 × 350 × 8
   │  ║ (tige M12)  ┌──────────────┐  (tige M12) ║ │
   │  ║  anneau     │ ═════════════│═══ disque Ø 200 × 20 (clavette + bague au-dessus et au-dessous)
   │  ║  Ø 273      └──────────────┘             ║ │   hauteur intérieure 80 mm
   ═════════════════════════════════════════ plaque de base acier 350 × 350 × 10
   ═════════════════╪═══════════  palier UCF204 bas vissé SOUS la plaque de base
                 pieds ≥ 60 mm
```

Cotes principales (à confirmer selon les pièces reçues) :

| Élément | Cote |
|---|---|
| Diamètre intérieur de l'anneau | 273 − 2 × 6,3 ≈ 260 mm → jeu radial disque / anneau ≈ 30 mm |
| Hauteur intérieure | 80 mm → ≈ 30 mm au-dessus et au-dessous du disque |
| Entraxe des paliers | ≈ 80 + 8 + 10 + 2 × (épaisseur de bride / 2) ≈ 120 mm |
| Position des 4 tiges M12 | Carré de 300 mm (hors de l'anneau) |
| Trou central des plaques | Ø 30 mm (passage de l'arbre, sans contact) |

## Étape 1 : faire usiner le disque et l'arbre

1. Tôle acier S235/S275 de 20 à 22 mm : découper un brut **Ø 210 mm** (laser, plasma ou jet d'eau),
   avec un avant-trou Ø 15 mm au centre.
2. Au tour : dresser les **deux faces** (épaisseur finale 20,0 mm, faces parallèles à 0,05 mm près),
   **tourner le bord** à Ø 200 mm, chanfreiner 1 × 45°, **aléser Ø 20 H7** dans le même serrage que le
   bord (pour que l'alésage soit bien centré).
3. Rainure de clavette 6 mm (mortaiseuse ou brochage) dans l'alésage.
4. Arbre C45 Ø 20 h6, longueur 250 mm : rainure de clavette de 30 mm placée au milieu de l'intérieur du
   carter (≈ 95 mm de l'extrémité basse, à ajuster), chanfreins aux deux bouts. Méplat sous chaque vis de
   blocage des paliers et des bagues.
5. Demander à l'atelier : pas de soudure sur le disque, pas de trou autre que l'alésage.

**Contrôle (essai E0) :** pesée (≈ 4,9 kg), cotes au pied à coulisse, ajustement disque / arbre glissant
juste (sans jeu visible), aucune fissure ni crique sur le bord. Noter le calcul de `J` avec les cotes réelles.

## Étape 2 : peindre et marquer

1. Dégraisser. Peindre en **noir mat** la face supérieure du disque et son bord (pas l'alésage, pas
   la rainure). Protéger les autres pièces d'acier contre la rouille (peinture ou huile).
2. Coller **une** bande de ruban aluminium (10 × 20 mm) sur la face supérieure, à ≈ 80 mm du centre :
   c'est la marque du TCRT5000 et du tachymètre laser. Pour l'équilibrage, la bande pèse < 0,1 g.

## Étape 3 : équilibrage statique (essai E2)

1. Monter le disque sur l'arbre avec la clavette et les deux bagues d'arrêt (frein filet sur les vis).
2. Poser l'arbre sur **deux règles d'acier horizontales et parallèles** (vérifiées au niveau à bulle),
   espacées de ≈ 180 mm, le disque entre les deux.
3. Lâcher le disque doucement : il roule et s'arrête avec le **point lourd en bas**. Marquer au crayon.
   Recommencer 5 fois depuis des positions différentes : la marque doit revenir au même endroit.
4. Coller de la pâte à modeler (ou un aimant pesé) au point **opposé** (en haut), à 90 mm du centre,
   jusqu'à ce que le disque reste immobile dans n'importe quelle position. Peser cette masse `m_c`.
5. Corriger en **perçant au point lourd**, sur la face inférieure, à 90 mm du centre : foret Ø 8 mm,
   profondeur ≈ `m_c / 0,39 g par mm` (ne pas dépasser 10 mm de profondeur ; sinon répartir sur deux
   trous à ± 15°).
6. Revérifier. Objectif : balourd ≤ 1 g à 90 mm (le disque ne roule plus franchement d'un côté).

## Étape 4 : préparer les plaques et l'anneau

1. Plaques de 350 × 350 mm : les **brider ensemble** et percer les 4 trous Ø 13 (tiges M12) d'un seul
   coup, pour qu'ils soient parfaitement en face. Percer ensemble le trou central Ø 30 mm.
2. Percer les trous de fixation des paliers UCF204 (4 trous, entraxe selon le catalogue du palier,
   ≈ 64 mm) **centrés sur le trou central** : sur la plaque de base (palier dessous) et la plaque haute
   (palier dessus).
3. Plaque haute : trou Ø 20 mm pour le hublot de visée, au rayon de la marque (80 mm) ; trou de passage
   pour le câble du TCRT5000 et des DS18B20 (passe-câble imprimé en PETG).
4. Anneau : dresser les deux faces pour qu'elles soient parallèles (sinon le serrage déforme les plaques).
   Ébavurer. Peindre l'extérieur.
5. Plaque de base : percer 4 trous pour les pieds antivibratoires (dans les angles).

## Étape 5 : assemblage mécanique

1. Visser le palier bas **sous** la plaque de base (vis M10, frein filet, serrage modéré).
2. Glisser l'arbre (avec le disque monté et équilibré) dans le palier bas par le haut ; régler la hauteur
   pour que le disque soit au milieu de l'anneau (30 mm de jeu au-dessus et au-dessous), avec une cale
   provisoire sous le disque.
3. Poser l'anneau centré sur la plaque de base, puis la plaque haute en enfilant le palier haut sur l'arbre.
4. Mettre les 4 tiges M12, serrer les écrous **en croix**, progressivement.
5. Enfiler une **3ᵉ bague d'arrêt** sur l'arbre au-dessus du palier haut et la poser sur la bague
   intérieure de ce palier : c'est elle qui porte le poids de l'arbre et du disque (≈ 50 N), en plus des
   vis de blocage. Serrer les vis de blocage des deux paliers sur l'arbre (sur les méplats), frein filet.
   Retirer la cale provisoire.
6. Tourner l'arbre à la main : rotation libre, sans point dur ni frottement du disque.
7. **Faux-rond** : comparateur sur base magnétique (posé sur la plaque haute, à travers le hublot avant
   d'y mettre le polycarbonate, ou sur le bout d'arbre) ; noter la valeur (objectif : < 0,05 mm sur
   l'arbre). C'est la **valeur de référence** contrôlée avant chaque séance.

## Étape 6 : moteur et accouplement

1. Monter le moteur sur la plaque d'aluminium et les 3 entretoises.
2. Monter l'accouplement : moitié 8 mm sur le moteur, moitié 20 mm sur l'arbre, araignée entre les deux,
   jeu axial ≈ 1-2 mm entre les mâchoires.
3. **Alignement** : comparateur sur une moitié, palpeur sur l'autre ; décalage < 0,1 mm, angle faible.
   Caler la plaque du moteur si nécessaire.
4. Poser le **capot** sur l'accouplement.
5. Tourner à la main : aucun point dur.

## Étape 7 : capteurs

1. TCRT5000 sur son support PETG, sous la plaque haute, face à la piste de la marque, à ≈ 3-5 mm du
   disque. Régler le potentiomètre du module : la DEL du module doit s'allumer **seulement** sur la marque.
2. DS18B20 : une sur chaque palier (collée au mastic thermique et maintenue par un collier), une sur la
   carcasse du moteur.
3. MPU-6050 vissé sur la plaque haute, près du palier haut (axes notés sur la photo).
4. Hublot polycarbonate collé ou vissé sur le trou de visée.

## Étape 8 : électronique (dans le boîtier IP54)

1. Suivre la chaîne de puissance du README (rubrique 8) dans l'ordre. Bornier de bus avec **point de
   masse étoile**.
2. Diodes D1, D2, D3 et pont redresseur sur un dissipateur commun (attention : vérifier quelles bornes
   sont reliées au boîtier ; utiliser des isolants si nécessaire).
3. Résistance de freinage vissée sur une plaque d'aluminium, **à l'extérieur** du boîtier, avec une grille.
4. Régler le LTC3780 à **12,0 V** à vide **avant** de brancher la charge (potentiomètre de tension) ;
   régler sa limite de courant à ≈ 2 A si le module le permet.
5. Câbler le bouton d'arrêt : contact A sur la ligne EN, contact B en série avec la bobine de K1.
6. Vérifier au multimètre, **sans alimentation** : pas de court-circuit entre le bus et la masse, entre
   les phases, sens des diodes.
7. Première mise sous tension **moteur débranché** : bus ≈ 23,5 V, sortie 12,0 V, K1 au repos (frein
   « serré » : contact fermé, mesuré à l'ohmmètre hors tension).

## Réglages à noter

| Réglage | Valeur prévue | Valeur réelle |
|---|---|---|
| Sortie du LTC3780 | 12,0 V | À compléter |
| Seuil de détection de coupure (tension avant D1) | 20 V | À compléter |
| Limite de vitesse en vigueur | 1 000 / 1 500 / 3 000 tr/min selon la phase | À compléter |
| Seuil de vibrations | Fixé en E3 (≈ 2 fois la valeur normale à 3 000 tr/min) | À compléter |
| Distance TCRT5000 / disque | 3-5 mm | À compléter |
| Faux-rond de référence | < 0,05 mm | À compléter |
| Couple de serrage des tiges M12 | Selon le tableau de la classe 8.8 (≈ 40-60 N·m), à confirmer | À compléter |
