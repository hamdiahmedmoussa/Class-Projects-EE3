# Fiches d'essais (E-05)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante, montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans
`docs/photos/` et le fichier CSV du journal quand il existe. **Aucun essai n'a encore été fait**
(19/12/2026).

Règles pour tous les essais :

- **Essais T2 à T5 et T9 : encadrant présent** au moins la première fois (Dr Fathi Farah Fadoul ou
  Mme Hamda Abdi Atteyeh, ou personne désignée). Règles de sécurité du README (rubrique 13) relues.
- Avant chaque mise sous tension : **aucun objet métallique** sur la piste ou le banc, alimentation
  limitée à 3 A (0,5 à 1 A pour un nouveau montage), arrêt d'urgence essayé.
- Toujours noter la **température ambiante**, la **fréquence** utilisée et la **tension du bus**.
- La mesure promise par le dossier : **rendement du transfert selon la distance et le décalage**.
- Rendement continu-continu : `η = P_reçue (INA219 véhicule) / P_entrée (INA219 bus)`. Vérifier une fois
  chaque INA219 avec un multimètre (tension et courant).
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi avant
  de passer à l'essai suivant.

---

## S0 : simulation Wokwi du programme de la piste

- **But :** vérifier la logique de commutation et les arrêts avant d'avoir le matériel.
- **Montage :** ESP32 simulé ; 8 boutons à la place des capteurs Hall, 8 LED à la place des broches SD,
  1 LED sur la sortie 100 kHz (ou analyseur logique de Wokwi), potentiomètre à la place du courant mesuré.
- **Méthode :** dérouler les scénarios du tableau. Une LED allumée = SD à 0 (bobine allumée) ; SD est
  active au niveau haut sur l'IR2184, donc le programme inverse le niveau pour une vraie broche SD.
- **Critère de réussite :** toutes les réactions conformes.

| Scénario | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Mise sous tension | Toutes les LED SD éteintes | | |
| Boutons 1, 2, 3… appuyés dans l'ordre | LED 1, puis 2 (1 s'éteint), puis 3… : jamais 2 LED allumées | | |
| Aucun bouton pendant 0,5 s après le dernier | LED éteinte | | |
| Courant simulé > 2,8 A | Tout s'éteint, raison affichée, réarmement bloqué | | |
| Bouton d'arrêt NF ouvert | Tout s'éteint en < 10 ms | | |
| Commande `3` puis `0` au clavier | LED 3 allumée puis éteinte | | |
| Commande `b` (balayage) | Fréquence de 85 à 115 kHz par pas, une ligne CSV par pas | | |

- **Conclusion :**

---

## T0 : caractérisation des bobines

- **But :** connaître L, R et Q de chaque bobine pour calculer les condensateurs.
- **Montage :** pont LCR à 100 kHz, ou méthode par résonance (`fabrication.md`, § 0.4).
- **Méthode :** mesurer chaque bobine seule, posée sur une table en bois, loin de tout métal.
- **Critère de réussite :** L ≈ 17 µH ± 20 % ; Q ≥ 40 à 100 kHz ; toutes les bobines à ± 5 % les unes des
  autres (sinon refaire la bobine ou l'accorder individuellement).

| Bobine | Ø int. / ext. (mm) | Spires | R continu (Ω) | L (µH) | Q à 100 kHz | C1 retenu (nF) | Cf retenu (nF) |
|---|---|---|---|---|---|---|---|
| P1 | | | | | | | |
| P2 | | | | | | | |
| … P8 | | | | | | | |
| V (véhicule) | | | | | | C2 = | — |
| Lf n° … | — | | | | — | — | — |

- **Écart avec l'estimation (L ≈ 17,4 µH, R ≈ 0,1 Ω en continu) :**
- **Conclusion :**

---

## T1 : demi-pont et arrêts, sans bobine

- **But :** vérifier l'étage de puissance et les arrêts avant de brancher une bobine.
- **Montage :** un étage, bus à 6 V limité à 0,5 A ; point milieu sur 1 µF + 10 Ω (charge) ; oscilloscope
  sur le point milieu et sur l'entrée IN.
- **Méthode :** 1) mise sous tension de l'ESP32 seul : la sortie doit rester à zéro ; 2) SD à 0 (driver actif) : signal
  carré à 100 kHz ; 3) mesurer le temps mort ; 4) appuyer sur le bouton d'arrêt, puis sur l'arrêt
  d'urgence ; 5) monter à 15 V, 5 min, toucher les MOSFET (thermomètre IR).
- **Critère de réussite :** sortie à zéro au démarrage ; carré propre (dépassement < 30 % sur les fronts) ;
  temps mort ≈ 0,3-0,6 µs ; arrêt logiciel < 10 ms ; arrêt d'urgence immédiat ; MOSFET < 50 °C.

| Mesure | Valeur | OK ? |
|---|---|---|
| Sortie au démarrage | | |
| Fréquence mesurée (réglée à 100 kHz) | | |
| Temps mort mesuré | | |
| Dépassement sur les fronts | | |
| Délai d'arrêt (bouton NF) | | |
| Température des MOSFET après 5 min à 15 V | | |

- **Conclusion :**

---

## T2 : résonance et premier transfert (bus 6 V)

- **But :** trouver la fréquence de travail et vérifier que le courant de la bobine reste constant avec
  ou sans récepteur (propriété du réseau LCC).
- **Montage :** banc, une paire de bobines, réseau LCC accordé (T0), récepteur centré à **10 mm** sur une
  résistance de 15 Ω ; bus **6 V** limité à 1 A ; oscilloscope : tension du point milieu et courant de la
  bobine (sonde de courant, ou tension sur une résistance de 0,1 Ω en série).
- **Méthode :** commande `b` (balayage de 85 à 115 kHz par pas de 0,5 kHz) ; puis, à la fréquence
  retenue, retirer le récepteur et noter le courant de la bobine.
- **Critère de réussite :** maximum de puissance reçue entre 90 et 110 kHz ; à la fréquence retenue, le
  courant est un peu en retard sur la tension (commutation douce) ; courant de bobine **sans récepteur**
  à ± 20 % de celui avec récepteur.

| f (kHz) | V bus | I bus (A) | P entrée (W) | P reçue (W) | η |
|---|---|---|---|---|---|
| 85 | | | | | |
| … | | | | | |
| 115 | | | | | |

| À la fréquence retenue f = … kHz | Avec récepteur | Sans récepteur |
|---|---|---|
| Courant de la bobine (A eff.) | | |
| Puissance d'entrée (W) | | |

- **Conclusion :**

---

## T3 : rendement selon la distance (bus 15 V)

- **But :** la **première mesure promise par le dossier**.
- **Montage :** banc ; récepteur **centré** ; cales de 6, 10, 15, 20, 30 mm ; charges de 10 Ω et 22 Ω ;
  bus 15 V limité à 3 A. **Ne pas descendre sous 6 mm** à 15 V (courant du bus ≈ 1,2 A à 5 mm, mais courant alternatif > 2,6 A dans Lf et les MOSFET).
- **Méthode :** pour chaque distance et chaque charge : attendre 10 s, noter la moyenne de l'INA219 du bus
  et de l'INA219 du véhicule sur 5 s (journal CSV). Mesurer aussi la tension à vide V2 (charge retirée,
  au multimètre en alternatif sur la bobine réceptrice, avant le pont) pour en déduire
  `k = V2 / (ωL · I1)`.
- **Critère de réussite :** η ≥ 50 % et P reçue ≥ 3 W à 10 mm (exigences X2, X3) ; décroissance de η avec
  la distance de même allure que le calcul ; 5 points au moins (X4).

| Distance (mm) | Charge (Ω) | P entrée (W) | P reçue (W) | η mesuré | η estimé | k mesuré | k estimé |
|---|---|---|---|---|---|---|---|
| 6 | 10 | | | | ≈ 79 % | | ≈ 0,60 |
| 10 | 10 | | | | ≈ 74 % | | ≈ 0,46 |
| 15 | 10 | | | | ≈ 64 % | | ≈ 0,34 |
| 20 | 10 | | | | ≈ 51 % | | ≈ 0,25 |
| 30 | 10 | | | | ≈ 27 % | | ≈ 0,15 |
| (mêmes distances) | 22 | | | | | | |

(Estimations pour 10 Ω = plafonds du modèle de `calculs.md` § 8 ; ≈ 6 points de moins avec 22 Ω ; on attend en pratique 10 à 25 points de moins.)

- **Graphique à faire :** η et P reçue en fonction de la distance, mesures et estimations sur le même
  graphique.
- **Conclusion :**

---

## T4 : rendement selon le décalage

- **But :** la **deuxième mesure promise** ; l'alignement est un point de vigilance du dossier.
- **Montage :** banc ; distance **10 mm** ; charge 10 Ω ; bus 15 V.
- **Méthode :** décalage latéral de 0 à 50 mm par pas de 5 mm (au moins 0, 10, 20, 30, 40, 50) ; mêmes
  mesures que T3. Refaire 3 points à 5 mm de distance.
- **Critère de réussite :** au moins 5 points (X5) ; η et P reçue divisés par environ 2 à 20 mm, presque
  nuls vers 40 mm (estimation) ; courant de la bobine stable à toutes les positions (LCC).

| Décalage (mm) | P entrée (W) | P reçue (W) | η mesuré | k mesuré | k estimé | I bobine (A) |
|---|---|---|---|---|---|---|
| 0 | | | | | ≈ 0,46 | |
| 10 | | | | | ≈ 0,40 | |
| 20 | | | | | ≈ 0,28 | |
| 30 | | | | | ≈ 0,15 | |
| 40 | | | | | ≈ 0,05 | |
| 50 | | | | | ≈ 0 | |

- **Décalage au-delà duquel la recharge s'arrête (Vdc < ≈ 6,7 V) :** … mm (estimation ± 15 mm, ± 10 mm si k est surestimé de 15 %)
- **Conclusion :**

---

## T5 : échauffement

- **But :** vérifier le point de vigilance « échauffement ».
- **Montage :** banc ; bus 15 V ; DS18B20 sur la bobine émettrice, sur C1, sur Lf et dans l'air ambiant ;
  thermomètre IR pour les MOSFET, la bobine réceptrice, les diodes et la résistance de charge.
- **Méthode :** 1) 10 min avec le récepteur centré à 10 mm sur 10 Ω ; laisser refroidir ; 2) 10 min
  **sans récepteur** (bobine seule allumée) ; relever toutes les minutes. Puis poser une **rondelle
  d'acier** sur la bobine pendant 30 s, encadrant présent, pour constater l'échauffement d'un objet
  étranger (ne pas toucher : thermomètre IR).
- **Critère de réussite :** tous les composants < 60 °C au bout de 10 min, ambiance ≤ 35 °C (X6) ;
  sinon, réduire le courant (Lf plus grand) ou la durée d'activation.

| t (min) | T ambiante | T bobine | T C1 | T Lf | T MOSFET | T récepteur | T diodes |
|---|---|---|---|---|---|---|---|
| 0 | | | | | | | |
| 2 | | | | | | | |
| 5 | | | | | | | |
| 10 | | | | | | | |

- **Rondelle d'acier : température après 30 s :** … °C
- **Conclusion :**

---

## T6 : recharge des supercondensateurs à l'arrêt

- **But :** vérifier la chaîne complète du véhicule et mesurer l'énergie réellement stockée.
- **Montage :** banc ; électronique du véhicule (pont, module CC/CV réglé à 5,2 V / 1 A, supercondensateurs)
  ; récepteur centré à 10 mm ; bus 15 V. Supercondensateurs déchargés à 2,0 V au départ.
- **Méthode :** lancer la recharge, chronométrer jusqu'à 5,2 V ; intégrer l'énergie d'entrée (journal) ;
  vérifier que la piste éteint la bobine à 5,2 V. Calculer la capacité réelle `C = I·t / ΔV` sur la
  partie à courant constant.
- **Critère de réussite :** 2,0 → 5,2 V en ≤ 60 s (X7) ; tension de chaque élément ≤ 2,7 V (équilibrage) ;
  bobine éteinte automatiquement à la fin.

| Mesure | Valeur | Estimation |
|---|---|---|
| Durée 2,0 → 5,2 V | | ≈ 40 s |
| Énergie d'entrée (J) | | ≈ 240 J (144 J / ≈ 0,6) |
| Énergie stockée `½C(V2² − V1²)` (J) | | ≈ 144 J |
| Rendement de bout en bout | | ≈ 55-65 % |
| Capacité mesurée (F) | | 12,5 F |
| Tension max de chaque élément | | ≤ 2,7 V |

- **Conclusion :**

---

## T7 : commutation des bobines sur la piste

- **But :** vérifier qu'une seule bobine est allumée, celle sous le véhicule.
- **Montage :** piste complète, bus 6 V puis 15 V ; récepteur sur son support avec l'aimant à 40 mm devant ;
  oscilloscope sur 2 broches SD voisines ; journal CSV.
- **Méthode :** 1) pousser le support à la main d'un bout à l'autre, lentement puis vite ; 2) laisser le
  récepteur arrêté au-dessus d'une bobine (mode dynamique) ; 3) poser l'aimant seul (sans récepteur) sur
  un capteur.
- **Critère de réussite :** jamais deux SD au niveau bas (bobines allumées) en même temps (oscilloscope) ; bascule < 5 ms après le
  capteur (X8) ; bobine éteinte après le délai réglé (0,5 à 1 s) sans nouveau passage (X9) ; avec
  l'aimant seul, la bobine s'éteint faute de puissance reçue (télémétrie).

| Contrôle | Résultat | OK ? |
|---|---|---|
| Capteurs 1 à 8 détectés dans l'ordre (aller lent) | | |
| Capteurs détectés (aller rapide, ≈ 0,5 m/s) | | |
| Recouvrement de deux SD (oscilloscope) | | |
| Délai capteur → SD (µs) | | |
| Extinction à l'arrêt (délai mesuré) | | |
| Aimant seul : extinction | | |
| Parasites sur les capteurs quand une bobine est active | | |

- **Conclusion :**

---

## T8 : véhicule sans recharge

- **But :** connaître le véhicule seul : guidage, vitesse, consommation, liaison radio.
- **Montage :** piste éteinte ; véhicule chargé à 5,2 V ; journal des deux côtés.
- **Méthode :** passages à 4 consignes de vitesse ; vitesse mesurée par les capteurs Hall (80 mm / Δt) ;
  consommation par la baisse de tension des supercondensateurs (`ΔE = ½C(V1² − V2²)`) ; pertes de paquets
  ESP-NOW.
- **Critère de réussite :** le véhicule roule de bout en bout sans se coincer, de 0,1 à 0,5 m/s ;
  télémétrie sans trou > 200 ms ; consommation mesurée (à comparer à ≈ 1,9 W).

| Consigne (%) | Vitesse mesurée (m/s) | Puissance consommée (W) | Paquets perdus (%) |
|---|---|---|---|
| | | | |

- **Masse du véhicule :** … g (estimation 250 g)
- **Conclusion :**

---

## T9 : recharge en mouvement

- **But :** la démonstration principale : le véhicule se recharge en roulant ; bilan d'énergie d'un
  passage.
- **Montage :** piste à 15 V, mode dynamique ; véhicule à 3,5 V au départ (pour que le module CC/CV
  puisse charger) ; distance 10 mm.
- **Méthode :** pour chaque vitesse (0,1 / 0,2 / 0,3 / 0,5 m/s) et chaque décalage (0, 10, 20 mm) :
  3 passages. Pour chaque passage, `bilanPassage()` donne l'énergie d'entrée, l'énergie reçue, la
  variation d'énergie stockée et la vitesse.
- **Critère de réussite :** énergie reçue > 0 à chaque passage (X10) ; rendement dynamique mesuré et
  comparé au rendement statique (X11) ; aucune bobine allumée sans véhicule.

| Vitesse (m/s) | Décalage (mm) | E entrée (J) | E reçue (J) | η_dyn | ΔE stockée (J) | E consommée estimée (J) | Bilan (reçu / consommé) |
|---|---|---|---|---|---|---|---|
| 0,3 | 0 | | | | | ≈ 7,6 | ≈ 0,5 à 0,75 (estimation) |
| | | | | | | | |

- **Part de piste équipée qu'il faudrait pour un bilan nul (calcul à partir des mesures) :** … %
  (estimation ≈ 70 % avec le modèle filaire, > 100 % si k est surestimé de 15 %)
- **Conclusion :**

---

## T10 : améliorations (bonus)

- **But :** mesurer, une par une, les options qui pourraient améliorer le couplage moyen.
- **Méthode :** protocole de T4 (décalage, au banc) et de T9 (passage, sur la piste) pour chaque option.

| Option | Ce qu'on change | Mesure | Résultat | Gain par rapport à la référence |
|---|---|---|---|---|
| Deux bobines allumées | Bobines i et i+1 allumées quand le récepteur est entre les deux (même sens d'enroulement, en phase) | P reçue au milieu, énergie par passage | | |
| Feuille de ferrite | Ferrite sous la bobine émettrice (et au-dessus de la réceptrice) | k, η à 10 mm ; nouvelle f0 (L augmente : refaire l'accord) | | |
| Bobine rectangulaire | Une bobine 120 × 60 mm sur le banc (refaire L, C1, Cf) | k selon le décalage longitudinal | | |
| Série-série | Lf et Cf retirés, C1 recalculé ; **6 V max, 1 A max, encadrant présent, jamais sans récepteur** | η et courant de bobine selon la distance | | |

- **Conclusion :**
