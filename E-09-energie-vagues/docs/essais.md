# Fiches d'essais (E-09)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante, montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter les photos et vidéos dans
`docs/photos/` et le nom du fichier CSV du journal. **Aucun essai n'a encore été fait** (19/12/2026).

Règles pour tous les essais :

- **E9 (mer) : encadrant présent** (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh, ou personne
  désignée), autorisation du lieu, au moins 3 personnes, gilets portés, liste de contrôle du README
  (rubrique 13) cochée. Pas d'essai en mer avant la réussite de E5 et E7.
- Banc et bassin : au moins 2 personnes ; arrêt d'urgence testé au début de chaque séance.
- Toujours noter la **température** (la résistance des bobines en dépend) et la **charge utilisée** (R).
- Les mesures promises par le dossier : **puissance produite selon la hauteur des vagues** et **tenue des
  matériaux au sel**.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi
  avant de passer à l'essai suivant.

---

## S0 : simulation du programme

- **But :** vérifier la logique du programme (mesures, analyse des vagues, CSV) avant le matériel.
- **Montage :** une carte ESP32 seule, `MODE_SIMULATION true` : vagues de 7 cm toutes les secondes, moteur simulé.
- **Méthode :** `s`, attendre 60 s, `i` ; puis `b`, `f 0.7`, `i`, `x`. Avec le vrai sonar : lever et baisser une planche
  devant le capteur, environ 1 aller-retour par seconde, et compter.
- **Critère de réussite :** nombre de vagues détectées = nombre d'allers-retours (± 1 sur 30) ; période
  calculée correcte à ± 10 % ; toutes les colonnes CSV présentes ; touche `x` arrête le moteur simulé.
- **Résultats :** vagues faites ___ / détectées ___ ; période vraie ___ s / calculée ___ s ; CSV OK : oui / non
- **Conclusion :**

---

## E0 : étude de la ressource (bureau + observation)

- **But :** estimer les vagues du golfe de Tadjourah et choisir les jours et le lieu d'essai.
- **Méthode :**
  1. Télécharger les séries de vagues (Hs, Te ou Tp, direction) au point de grille le plus proche du
     site choisi : **Copernicus Marine Service** (produit de vagues mondial) et/ou **ERA5** (ECMWF).
     Citer la source et la résolution (les modèles mondiaux sont grossiers dans un golfe : le dire).
  2. Calculer pour chaque mois : Hs moyenne, Te moyenne, puissance moyenne `0,49 · Hs² · Te` (kW/m),
     part des jours « calmes » (Hs < 0,5 m).
  3. Sur le site : 3 observations filmées (mire graduée, 5 min), compter les vagues et estimer H et T.
- **Critère de réussite :** tableau mensuel rempli, puissance moyenne annuelle estimée, période la plus
  favorable aux essais identifiée, observations du site comparées aux données.
- **Résultats :**

| Mois | Hs moyenne (m) | Te moyenne (s) | P moyenne (kW/m) | Jours calmes (%) |
|---|---|---|---|---|
| | | | | |

- Puissance moyenne annuelle estimée : ___ kW/m ; observations du site : H ≈ ___ m, T ≈ ___ s
- **Conclusion :**

---

## E1 : première bobine

- **But :** voir la loi de Faraday en vrai ; premier ordre de grandeur du champ B.
- **Montage :** une bobine (gorge 1, ≈ 450 spires) sur le tube PVC, reliée à l'oscilloscope ; le
  translateur (ou 2 aimants + 1 entretoise sur une tige M6).
- **Méthode :**
  1. Pousser le translateur à la main à travers la bobine, lentement puis vite.
  2. Lâcher le translateur verticalement à travers la bobine depuis une hauteur connue h (vitesse
     ≈ √(2gh), freinage négligé) : h = 5 cm (≈ 1,0 m/s) puis 10 cm (≈ 1,4 m/s). **Prévoir un
     réceptacle mou** en bas.
  3. Lire la tension crête ; en déduire `B ≈ e / (N · l · v)`.
- **Critère de réussite :** tension visible, alternance à chaque entretoise, tension plus grande quand
  c'est plus rapide ; B entre 0,15 et 0,35 T (sinon revoir l'estimation de K avant E2).
- **Mesures :** spires ___ ; R bobine ___ Ω ; e crête (h = 5 cm) ___ V ; e crête (h = 10 cm) ___ V ;
  B déduit ___ T
- **Conclusion :**

---

## E2 : constante K du générateur (banc, à vide)

- **But :** mesurer `K` (V par m/s) et vérifier que la tension est proportionnelle à la vitesse.
- **Montage :** stator complet (6 bobines en série, non enrobé) sur le banc ; oscilloscope et INA226 ;
  aucune charge (circuit ouvert) ; programme en mode `BANC`.
- **Méthode :** rayons 25, 35, 50 mm × fréquences 0,3 / 0,5 / 0,7 / 1,0 Hz. Pour chaque point : relever
  la tension crête de l'enveloppe à l'oscilloscope et la tension efficace au multimètre (mode AC, si
  sa bande passante convient) ; calculer `v_max = 2π f r`.
- **Critère de réussite :** points alignés (tension ∝ vitesse) ; `K = E_crête / v_max` ≈ 74 V/(m/s)
  ± 30 % (ou écart expliqué) ; tension toujours < 30 V (TVS) ; arrêt d'urgence efficace.

| r (mm) | f (Hz) | v_max (m/s) | E crête (V) | K = E/v (V·s/m) |
|---|---|---|---|---|
| 25 | 0,3 | 0,047 | | |
| 25 | 0,5 | 0,079 | | |
| 25 | 0,7 | 0,110 | | |
| 25 | 1,0 | 0,157 | | |
| 35 | 0,3 | 0,066 | | |
| 35 | 0,5 | 0,110 | | |
| 35 | 0,7 | 0,154 | | |
| 35 | 1,0 | 0,220 | | |
| 50 | 0,3 | 0,094 | | |
| 50 | 0,5 | 0,157 | | |
| 50 | 0,7 | 0,220 | | |
| 50 | 1,0 | 0,314 | | |

- **Également mesurer :** R_int à froid ___ Ω à ___ °C ; forme d'onde (photo de l'écran)
- **Conclusion :** K mesuré = ___ V/(m/s) (estimation 74)

---

## E3 : charge optimale et puissance au banc

- **But :** trouver la résistance de charge qui donne le plus de puissance ; vérifier P ≥ 0,3 W.
- **Montage :** banc, rayon 50 mm, 0,7 Hz ; pont Schottky + condensateur + INA226 + commutateur de
  résistances.
- **Méthode :** pour chaque R : 1 min de fonctionnement, puissance moyenne sur les 30 dernières secondes
  (programme). Noter la température du stator.
- **Critère de réussite :** courbe P(R) avec un maximum ; R optimale entre 22 et 100 Ω (estimation
  ≈ 42 Ω, un peu plus bas à cause du pont) ; **P max ≥ 0,3 W** (estimation ≈ 0,7 W après le pont).

| R (Ω) | P estimée (W) | V moy (V) | I moy (A) | P mesurée (W) |
|---|---|---|---|---|
| 10 | 0,49 | | | |
| 22 | 0,71 | | | |
| 47 | 0,78 | | | |
| 100 | 0,66 | | | |
| 220 | 0,42 | | | |

(Les valeurs « estimées » sont avant le pont de diodes : la mesure après le pont sera ≈ 10 % plus basse.)

- **Conclusion :** R optimale ___ Ω ; P max ___ W

---

## E4 : rendement du générateur et démonstration

- **But :** mesurer `η = P_électrique / P_mécanique` ; montrer qu'on peut stocker l'énergie produite.
- **Montage :** banc avec capteur de force (tare faite translateur accroché, banc arrêté) ; charge optimale.
- **Méthode :**
  1. Étalonner le capteur de force avec des masses connues (0,5 / 1 / 2 kg).
  2. Fonctionnement à 0,5 et 0,7 Hz, rayon 50 mm : enregistrer F et l'angle de manivelle ; calculer
     `P_méca = moyenne(F · v)`.
  3. Recommencer **à vide** (circuit ouvert) : la puissance mécanique restante = frottements.
  4. Démonstration : supercondensateur à la place de la résistance ; temps pour atteindre 5 V ; DEL.
- **Critère de réussite :** η mesuré et expliqué (estimation ≤ 50 % à la charge adaptée) ; frottements
  connus ; supercondensateur chargé à 5 V, DEL allumée.
- **Mesures :** P méca (0,7 Hz) ___ W ; P élec ___ W ; η ___ % ; P frottements ___ W ;
  temps de charge à 5 V ___ min ; durée d'allumage de la DEL ___ min
- **Conclusion :**

---

## E5 : étanchéité du stator et du translateur

- **But :** vérifier que l'enrobage tient avant de mettre le générateur dans l'eau.
- **Montage :** stator enrobé et translateur enrobé dans un bac d'**eau salée à ≈ 38 g/L** (38 g de sel par
  litre ; l'eau du golfe est probablement un peu plus salée que la moyenne mondiale de 35 g/L : estimation) ; le câble sort de l'eau.
- **Méthode :** mesurer au multimètre (calibre le plus haut) la résistance entre chaque fil du stator et
  une électrode (vis inox) plongée dans l'eau : avant, après 1 h, 24 h, 7 jours. Mesurer aussi la
  résistance des bobines. Inspecter le translateur (taches de rouille sous la gaine).
- **Critère de réussite :** isolement **≥ 20 MΩ** (ou « hors calibre ») à chaque mesure ; résistance des
  bobines inchangée (± 3 %) ; aucune rouille visible sur les aimants.

| Moment | Isolement fil 1 (MΩ) | Isolement fil 2 (MΩ) | R bobines (Ω) | Translateur |
|---|---|---|---|---|
| Avant | | | | |
| 1 h | | | | |
| 24 h | | | | |
| 7 jours | | | | |

- **Conclusion :**

---

## E6 : vagues du canal à houle

- **But :** savoir quelles vagues le batteur produit, et vérifier la sonde à vagues.
- **Montage :** canal rempli à 0,5 m ; JSN-SR04T au milieu du canal, 30 cm au-dessus de l'eau calme ;
  mire graduée filmée au même endroit ; programme en mode `BASSIN` ; pas encore de flotteur.
- **Méthode :** 3 courses du volet × 3 fréquences (0,83 / 1,0 / 1,25 Hz, soit T = 1,2 / 1,0 / 0,8 s).
  2 min de stabilisation, puis 2 min d'enregistrement par réglage. Comparer la hauteur du capteur et celle
  lue sur la vidéo.
- **Critère de réussite :** vagues régulières ; H entre 4 et 10 cm couvert ; écart capteur / vidéo
  ≤ 1 cm ; même réglage refait un autre jour → même H à ± 10 %.

| Course volet | T visée (s) | H capteur (cm) | H vidéo (cm) | T mesurée (s) | Remarques (réflexions, déferlement) |
|---|---|---|---|---|---|
| | 0,8 | | | | |
| | 1,0 | | | | |
| | 1,2 | | | | |

- **Conclusion :** tableau réglage → (H, T) retenu pour E7

---

## E7 : puissance en bassin selon la hauteur des vagues

- **But :** la mesure principale en bassin : puissance électrique selon H et T.
- **Montage :** cadre au milieu du canal, stator enrobé au-dessus, flotteur relié au translateur ;
  VL53L1X au-dessus du flotteur ; JSN-SR04T à 30 cm à côté ; charge optimale de E3 (et une charge plus
  forte et plus faible pour comparer, au moins pour un réglage).
- **Méthode :** pour chacun des 9 réglages (3 H × 3 T de E6) : 1 min de stabilisation, 3 min
  d'enregistrement ; P moyenne, H moyenne, T moyenne, amplitude du flotteur.
- **Critère de réussite :** 9 points mesurés ; P croît avec H (proche de H²) ; ordre de grandeur
  0,1 à 0,5 W (estimation) ; rapport de capture `P / (P_vague × 0,25 m)` calculé pour chaque point.

| H (cm) | T (s) | P vague (W/m) | Amplitude flotteur (mm) | P électrique (W) | Rapport de capture |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

---

## E8 : tenue des matériaux au sel (8 semaines)

- **But :** la deuxième mesure promise : classer les matériaux selon leur tenue à l'eau de mer.
- **Échantillons (2 de chaque : un immergé, un en aspersion/air salin) :** inox A2, inox A4, acier zingué,
  acier galvanisé à chaud, aluminium, couple inox A4 + aluminium vissés, PETG nu, PETG verni époxy,
  PLA (témoin), PVC, époxy seule, aimant N42 nu, aimant N42 enrobé, fil émaillé.
- **Méthode :**
  1. Peser chaque échantillon (± 1 g, ± 0,1 g si possible), photographier sur fond blanc avec étiquette.
  2. Série « immersion » : bocaux d'**eau de mer prélevée** (ou eau salée à ≈ 38 g/L), changée chaque
     semaine, au soleil (comme en vrai).
  3. Série « air salin » : sur un support à l'extérieur, aspergés d'eau de mer chaque jour (ou exposés en
     bord de mer si un emplacement sûr existe).
  4. Chaque semaine : photo, aspect (rouille, piqûres, gonflement, décoloration), pas de pesée avant la fin
     (sauf aimant nu).
  5. À 8 semaines : rinçage eau douce, séchage 24 h, pesée, photo.
- **Critère de réussite :** toutes les fiches remplies ; classement établi ; le choix de conception
  (PVC, PETG enrobé, inox A4, aimants enrobés) confirmé ou corrigé (surveiller la corrosion par crevasse
  de l'A4 sous les écrous, surtout en eau chaude). Noter la température de l'eau des bocaux (40 °C et plus
  au soleil).

| Échantillon | Masse avant (g) | Masse après (g) | Variation (%) | Aspect à 8 semaines | Note (0 = détruit, 5 = intact) |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

---

## E9 : essai en mer calme

- **But :** le résultat promis : puissance produite par les vagues du golfe de Tadjourah.
- **Préalables :** E5 et E7 réussis ; autorisation écrite du lieu ; accord de l'encadrant ; prévision météo
  calme ; liste de contrôle cochée.
- **Montage :** cadre sur la jetée ou le ponton, hauteur réglée selon la marée ; flotteur dans ≥ 1 m d'eau ;
  corde de sécurité ; boîtier IP65 à l'ombre ; JSN-SR04T sur une perche au-dessus de l'eau à côté du
  flotteur (ou mire graduée filmée) ; MPU-6050 dans le flotteur (option) ; charge optimale.
- **Méthode :** 3 séances de 30 min au moins, des jours différents. Enregistrement continu ; repère
  (bouton) à chaque changement ; vidéo de la mire 5 min au début et à la fin ; noter vent, heure de marée,
  température de l'eau et de l'air.
- **Critère de réussite :** au moins 3 séances complètes ; P moyenne, H et T relevées ; comparaison avec
  le bassin (rapport de capture) et avec E0 ; aucun incident ; tout le matériel récupéré.

| Date | Heure | Vent | H moyenne (m) | T moyenne (s) | P vague (kW/m) | P électrique moy. (W) | P max (W) | Incidents |
|---|---|---|---|---|---|---|---|---|
| | | | | | | | | |

- **État du matériel après la séance :** isolement ___ MΩ ; corrosion ; dépôts ; usure
- **Conclusion :**

---

## Démonstration finale

- Banc en fonctionnement (P affichée en direct sur le téléphone), supercondensateur qui allume une DEL.
- Vidéos du bassin et de la mer ; courbes P(H) bassin et mer ; tableau de corrosion avec les échantillons.
- Chiffre final : ressource estimée du golfe (kW/m) et extrapolation (`calculs.md`, section 8).
