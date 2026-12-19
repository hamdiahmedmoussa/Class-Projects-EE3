# Fabrication (E-09)

Étapes dans l'ordre. Prendre une **photo à chaque étape** (dans `docs/photos/`, nom
`AAAA-MM-JJ_etape-N_description.jpg`) et noter les cotes réelles. Les plans et fichiers 3D iront dans
`plans/` (à créer quand ils existeront). Rien n'est encore fabriqué (19/12/2026).

Sécurité pendant la fabrication : voir README, rubrique 13 (aimants, résine, soudure).

## Réglages d'impression 3D (PETG)

| Réglage | Valeur conseillée (à ajuster sur l'imprimante du fablab) |
|---|---|
| Matière | **PETG** (pas de PLA) |
| Buse / plateau | 235-245 °C / 75-85 °C |
| Couche | 0,2 mm |
| Parois | 4 périmètres (pièces étanches et solides) |
| Remplissage | 40 % (gyroïde) ; 100 % pour les bagues de guidage |
| Ventilation | 30-50 % |
| Après impression | Pièces en contact avec l'eau : 2 couches de vernis époxy ; pièces au soleil : peinture blanche |

---

## Étape 1 : la bobineuse

1. Imprimer un **mandrin** qui se fixe sur la carcasse des bobines (étape 2) et un axe Ø 8 mm.
2. Monter l'axe dans une perceuse à colonne à **vitesse minimale** (ou sur une manivelle à main sur un
   support en bois).
3. Compter les tours : petit aimant collé sur le mandrin + capteur Hall A3144 relié à l'ESP32 (un
   programme de 10 lignes qui affiche le nombre de tours), ou compteur mécanique.
4. Bobine de fil sur un axe libre, avec un frein léger (feutre) pour garder le fil tendu.

## Étape 2 : la carcasse des bobines

1. Imprimer en PETG un tube : Ø intérieur **25,5 mm** (glisse sur le tube PVC Ø 25), épaisseur 1 mm,
   longueur 100 mm, avec **7 joues** de 3 mm d'épaisseur et Ø extérieur 47 mm, espacées pour laisser
   **6 gorges de 12 mm** (pas de 15 mm, comme le translateur).
2. Percer (ou prévoir à l'impression) un petit trou dans chaque joue pour faire passer les fils
   d'une gorge à l'autre et sortir les extrémités.
3. Contrôler au pied à coulisse : pas = 15,0 ± 0,2 mm sur toute la longueur (une erreur de pas
   décale les bobines par rapport aux pôles et fait chuter la tension).

## Étape 3 : le bobinage

1. Bobiner la **gorge 1** : 450 spires de fil 0,4 mm, en couches régulières, sans croiser. Laisser
   20 cm de fil au début et à la fin. Noter le nombre réel de spires.
2. Bobiner les gorges suivantes en **inversant le sens** à chaque gorge (1 : horaire, 2 : antihoraire,
   3 : horaire…). Écrire le sens au feutre sur la joue.
   - Variante : toutes dans le même sens, puis raccorder la fin de la bobine 1 à la fin de la bobine 2,
     le début de la 2 au début de la 3, etc.
3. Gratter l'émail aux extrémités (cutter ou papier de verre fin), étamer, raccorder les bobines en série.
4. **Mesurer** : résistance de chaque bobine (≈ 6,8 Ω attendus) et de l'ensemble (≈ 41 Ω). Une bobine
   très différente des autres = spires en court-circuit ou mauvais contact.
5. **Premier essai (E1)** avant d'enrober : déplacer un aimant à la main dans le tube, regarder la
   tension à l'oscilloscope.
6. Souder le câble H07RN-F 2 × 1,5 mm² ; gaine thermorétractable à colle sur chaque soudure.
7. Coller la sonde DS18B20 contre la bobine 3 (milieu du stator).

## Étape 4 : le translateur

**Danger : pincements et éclats.** Gants épais, lunettes, aimants rangés séparés dans leur emballage
jusqu'à la pose, téléphones et cartes éloignés.

1. Couper le rond d'acier Ø 20 en **17 rondelles de 5 mm** (scie à métaux + gabarit), percer à 6,5 mm
   au centre (perceuse à colonne, étau), ébavurer. Ou utiliser des rondelles épaisses du commerce.
2. Repérer le pôle N de chaque aimant (boussole, ou face qui repousse un aimant de référence marqué) ;
   marquer « N » au feutre.
3. Visser un écrou + rondelle A4 au bout de la tige M6. Enfiler : entretoise, aimant (N vers le haut),
   entretoise, aimant (**N vers le bas**), entretoise, aimant (S vers le bas)… — chaque aimant est
   **retourné** par rapport au précédent.
4. Chaque nouvel aimant repousse le précédent : le pousser **avec l'étau ou un écrou et une clé**
   (jamais avec les doigts entre deux aimants), à l'aide d'un **gabarit tube** (un morceau de tube PVC
   fendu qui maintient la pile alignée).
5. Serrer l'écrou final, contre-écrou (ou écrou freiné). Longueur totale ≈ 245 mm.
6. Vérifier avec un morceau d'acier (un trombone) : il doit être attiré fortement **à chaque
   entretoise** (tous les 15 mm). Un trou dans le motif = aimant mal orienté.
7. Enrober : vernis époxy fin sur toute la pile, puis gaine thermorétractable à paroi mince, chauffée
   doucement (**pas plus de 80 °C sur les aimants**). Fermer les bouts à l'époxy.
8. Contrôler que le translateur glisse **librement** dans le tube PVC Ø 25 (diamètre extérieur fini
   ≤ 21 mm, jeu ≥ 0,5 mm avec l'intérieur du tube). Sinon, poncer la gaine ou changer de tube.

## Étape 5 : le banc à mouvement imposé

1. Monter un cadre vertical en profilés aluminium 2020 (≈ 600 mm de haut).
2. Fixer le **stator** (tube Ø 25 + bobines, pas encore enrobé) verticalement au cadre avec des
   colliers imprimés.
3. Fixer les 2 tiges Ø 8 parallèles ; un chariot imprimé avec 4 LM8UU coulisse dessus.
4. Relier : manivelle (disque imprimé ou alu, trous à 25, 35 et 50 mm) → bielle de 250 mm → capteur de
   force → chariot → tige du translateur.
5. Moteur d'essuie-glace fixé solidement sur une planche ; capteur Hall face à un aimant sur la manivelle.
6. Câbler le BTS7960, l'alimentation 12 V et le bouton coup de poing (rubrique 8 du README).
7. **Aucune pièce en acier à moins de 5 cm des aimants** (ils l'attirent et freinent le mouvement).
8. Carter léger (plaque de plexiglas ou grillage) devant la manivelle.

## Étape 6 : l'électronique de mesure

1. Sur une plaque à pastilles : TVS, pont de 4 SS34, fusible 1 A, condensateur 1 000 µF, INA226,
   bornier vers le commutateur de résistances, zener + supercondensateurs (démonstration).
2. ESP32, microSD, DS3231 sur une deuxième plaque ; I²C commun ; tirages 4,7 kΩ si les modules n'en
   ont pas.
3. Pont diviseur 1 kΩ / 2 kΩ sur l'ECHO du JSN-SR04T.
4. Tout dans le boîtier IP65 ; presse-étoupes pour le câble du stator et les capteurs ; sachet
   déshydratant.
5. Contrôle : sans générateur, l'INA226 lit 0 V et 0 A ; avec une pile de 9 V et une résistance de
   100 Ω à la place du générateur, il lit ≈ 9 V et ≈ 90 mA.

## Étape 7 : l'enrobage du stator (après E2-E4)

1. Placer le stator dans le tube PVC Ø 63 ; centrer avec des bagues imprimées ; boucher le bas.
2. Faire sortir le câble par un **presse-étoupe** dans le bouchon du haut.
3. Préparer la résine (proportions exactes du fabricant, peser), mélanger lentement 3 min.
4. Couler lentement par le côté (ou sous vide si possible) pour chasser les bulles. Tapoter le tube.
5. Laisser durcir le temps indiqué (souvent 24 h à 48 h, plus rapide à la chaleur de Djibouti : surveiller
   l'échauffement d'une grosse masse de résine, **couler en 2 fois** si nécessaire).
6. Le **tube PVC Ø 25 central reste vide** (le translateur y glisse). Boucher ses extrémités avec du ruban
   pendant la coulée.
7. Contrôle : résistance des bobines inchangée ; isolement entre un fil et l'extérieur du tube mouillé
   ≥ 20 MΩ (puis essai E5).

## Étape 8 : le flotteur

1. Couper le tube PVC Ø 250 à 300 mm ; coller une plaque PVC 5 mm au fond (colle PVC + joint silicone
   intérieur).
2. Remplir aux deux tiers de mousse à cellules fermées (découpée en disques) ; placer le lest **au fond**
   (stabilité : le flotteur ne doit pas se coucher).
3. Coller le couvercle ; au centre, fixer l'œillet inox A4 avec une plaque de renfort et du mastic.
4. Essai de flottaison dans un seau d'eau ou au bassin : tirant d'eau mesuré (≈ 0,10 m visé), flotteur
   bien vertical ; ajuster le lest.
5. Peinture blanche ; repères de hauteur tous les 2 cm sur la paroi (lecture vidéo).

## Étape 9 : le canal à houle

1. Choisir l'emplacement : **au sol**, à l'ombre si possible, près d'un point d'eau, loin du passage.
2. Monter le bac : fond et parois en contreplaqué 18 mm, raidisseurs tous les 0,5 m, coins renforcés.
3. Doubler avec la bâche (plis aux coins, pas de coupe dans le fond), fixée en haut des parois.
4. Batteur à une extrémité : volet en contreplaqué articulé au fond par une charnière inox, entraîné par
   le moteur d'essuie-glace via une bielle à rayon réglable.
5. Plage amortissante à l'autre extrémité : pente ≈ 1/3 en grillage recouvert de fibre ou de mousse.
6. **Remplissage progressif** (10 cm, contrôle des parois, 30 cm, contrôle, 50 cm).
7. Monter le cadre en bois au milieu du canal, stator au-dessus de l'eau, flotteur dessous ; JSN-SR04T
   à 30 cm à côté du flotteur, mire graduée fixée sur la paroi.

## Étape 10 : le cadre de jetée (avant E9)

1. Visiter le lieu avec l'encadrant : hauteur de la jetée au-dessus de l'eau à marée haute et basse,
   points de fixation, profondeur sous le flotteur (≥ 1 m), accord du gestionnaire.
2. Fabriquer une potence démontable qui dépasse de ≈ 0,8-1 m du bord, réglable en hauteur par trous
   espacés de 5 cm.
3. Fixation **sans perçage** (serre-joints, sangles) sauf accord écrit.
4. Prévoir une corde de sécurité sur chaque élément (cadre, stator, flotteur) attachée à un point fixe.
5. Répétition complète à terre (montage, démontage) avant la première séance.

## Après chaque séance en mer

Rincer à l'eau douce (flotteur, translateur, tube, cadre, cordes), sécher à l'ombre, inspecter
(fissures de résine, gaine abîmée, rouille), mesurer l'isolement, noter dans la fiche d'essai.
