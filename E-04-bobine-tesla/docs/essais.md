# Fiches d'essais (E-04)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante et humidité (l'humidité change beaucoup la longueur des arcs), montage, mesures, ce qui a
marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans `docs/photos/`. **Aucun essai n'a
encore été fait** (décembre 2026).

Règles pour tous les essais :

- Les trois mesures promises par le dossier : **fréquence de résonance**, **longueur des arcs**,
  **puissance absorbée**.
- **Essais E7 à E11 (bus secteur, 311 V, haute tension au sommet) : encadrant présent obligatoire**
  (Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh ou personne désignée), zone de sécurité balisée de 3 m,
  liste de contrôle du README (rubrique 13) cochée et signée avant de commencer.
- **Essai E6 (bus 24-48 V) : encadrant présent obligatoire lui aussi**, zone balisée de 3 m, au moins
  deux personnes dont une à l'arrêt d'urgence (coupure de l'alimentation de labo). Le bus est en basse
  tension, mais le sommet de la bobine produit déjà plusieurs kilovolts en haute fréquence.
- Essais S0, E1, E2, E4, E5 (pas de haute tension) et E3 (slayer 9-12 V) : possibles sans encadrant,
  encadrant informé ; néon de E3 tenu par une perche isolante.
- Une valeur mesurée qui s'écarte de plus de 20 % de l'estimation (`calculs.md` § 9) : chercher
  pourquoi avant de passer à l'essai suivant.
- Après chaque coupure : attendre 2 min, **mesurer le bus (< 30 V)**, décharger le topload avec la
  perche avant de toucher.

---

## S0 : simulation (circuit LC et programme de l'interrupteur)

- **But :** vérifier les calculs de résonance et la logique de l'interrupteur avant d'avoir le matériel.
- **Montage :** (a) `python logiciel/resonance.py` (circuit L = 19 mH, C = 14 pF, R = 200 Ω), ou LTspice / Falstad ; (b) une carte ESP32-S3 seule,
  `ESSAI_SUR_TABLE true`, analyseur logique ou oscilloscope sur GPIO 15.
- **Méthode :** (a) balayage en fréquence, relever f₀ et la largeur à −3 dB ; (b) dérouler les scénarios.
- **Critère de réussite :** f₀ simulée = 310 kHz ± 5 % et Q simulé ≈ 190 ; tous les scénarios conformes.

| Scénario (programme) | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Mise sous tension, clé non armée | Aucune impulsion | | |
| Armement, mode test 100 Hz, T_on au maximum | Impulsions de 150 µs maximum à 100 Hz | | |
| Note 1 047 Hz, T_on réglé à 150 µs | T_on ramené à ≤ 95 µs (rapport cyclique ≤ 10 %) | | |
| Deux notes simultanées | Rapport cyclique total ≤ 10 %, rafales séparées d'au moins 2 × T_on | | |
| Bouton d'arrêt appuyé (ou fil coupé) | Sortie à 0 en < 10 ms, réarmement exigé | | |
| Plus aucun message MIDI pendant 2 s | Sortie à 0 | | |
| Entrée audio : sinus 440 Hz | Rafales à 440 Hz | | |

- **Résultats :** À compléter
- **Conclusion :** À compléter

---

## E1 : mesures du secondaire au repos

- **But :** vérifier le bobinage.
- **Matériel :** multimètre, pont LCR (labo), règle.
- **Méthode :** mesurer la résistance entre les deux bouts, l'inductance à 1 kHz (et 10 kHz si
  possible), la hauteur bobinée ; noter le nombre de spires compté ; inspecter (pas de chevauchement, pas
  de spire écartée).
- **Critère de réussite :** R = 89 Ω ± 10 %, L = 19 mH ± 10 %, aucun défaut visible.

| Grandeur | Estimation | Mesure | Écart |
|---|---|---|---|
| Nombre de spires | 1 070 | | |
| Hauteur bobinée | 300 mm | | |
| Résistance | 89 Ω | | |
| Inductance (1 kHz) | 19 mH | | |

- **Conclusion :** À compléter

---

## E2 : fréquence de résonance et Q à basse puissance

- **But :** mesurer f₀ et Q **sans aucune haute tension** (première mesure promise).
- **Montage :** GBF (sortie 50 Ω, 5-10 V crête) entre la base du secondaire et la terre, à travers une
  résistance de 50 Ω ; une sonde d'oscilloscope **non branchée**, simplement posée à 30-50 cm du sommet
  (elle capte le champ). Le primaire n'est pas branché.
- **Méthode :** balayer de 100 kHz à 800 kHz, repérer le maximum de signal capté, puis les deux
  fréquences où l'amplitude vaut 0,707 × le maximum. Refaire (a) sans topload, (b) avec topload, (c) avec
  topload et la pointe de sortie d'arc, (d) secondaire posé sur le socle final.
- **Calcul :** `Q = f₀ / (f_haut − f_bas)`, ou `python logiciel/resonance.py mesures.csv`. À Q ≈ 190 la largeur n'est que de ≈ 1,6 kHz :
  mesurer tous les 0,2 kHz autour du pic.
- **Critère de réussite :** un pic net et unique ; f₀ entre 250 et 350 kHz avec topload ; Q > 80.

| Configuration | f₀ estimée | f₀ mesurée | f_bas | f_haut | Q | Écart |
|---|---|---|---|---|---|---|
| Sans topload | 515 kHz | | | | | |
| Avec topload | 310 kHz | | | | | |
| Avec topload + pointe | ≈ 305 kHz | | | | | |
| Sur le socle final | ≈ 300 kHz | | | | | |

- **Conclusion :** À compléter (recalculer C effective = 1 / (4π² f₀² L) avec L mesurée en E1)

---

## E3 : slayer exciter

- **But :** première démonstration de la résonance, en basse tension.
- **Montage :** `fabrication.md` F3 ; alimentation 9 V puis 12 V limitée à 0,5 A.
- **Méthode :** mesurer le courant absorbé ; approcher un tube néon ; mesurer la fréquence avec la sonde
  d'oscilloscope posée à 20 cm (non branchée) ; noter la température du transistor après 2 min.
- **Critère de réussite :** oscillation stable, néon allumé à ≥ 3 cm du sommet, transistor < 60 °C,
  fréquence mesurée = 1,6 MHz ± 30 %.

| Tension | Courant | Fréquence mesurée | Distance d'allumage du néon | Température transistor |
|---|---|---|---|---|
| 9 V | | | | |
| 12 V | | | | |

- **Conclusion :** À compléter

---

## E4 : interrupteur sur table

- **But :** vérifier les impulsions réelles et toutes les sécurités avant de les envoyer à la bobine.
- **Montage :** interrupteur sur batterie, fibre de 5 m, récepteur TOSLINK alimenté en 5 V ; oscilloscope
  voie 1 = sortie GPIO, voie 2 = sortie du récepteur.
- **Méthode :** reprendre les scénarios de S0 ; mesurer T_on min / max, le retard de la fibre ;
  débrancher la fibre pendant une impulsion.
- **Critère de réussite :** T_on max ≤ 150 µs, rapport cyclique ≤ 10 % dans tous les cas, sortie du
  récepteur à 0 quand la fibre est débranchée, arrêt en < 10 ms.

| Mesure | Attendu | Mesuré | OK ? |
|---|---|---|---|
| T_on max (potentiomètre au maximum) | ≤ 150 µs | | |
| Rapport cyclique max à 1 kHz | ≤ 10 % | | |
| Retard émetteur → récepteur | < 1 µs | | |
| Fibre débranchée | sortie = 0 | | |
| Bouton d'arrêt | sortie = 0 en < 10 ms | | |

- **Conclusion :** À compléter

---

## E5 : carte de commande et TCG, sans puissance

- **But :** vérifier les signaux de grille avant de brancher un bus.
- **Montage :** carte de commande alimentée en 12 V ; GBF à 310 kHz (signal carré 0-5 V) à la place de
  la rétroaction ; interrupteur envoyant des rafales de 100 µs à 100 Hz ; transistors montés mais
  **drains non alimentés**.
- **Méthode :** mesurer à l'oscilloscope V_GS de chaque transistor (sonde entre grille et source de ce
  transistor) ; vérifier que les deux signaux sont en opposition ; envoyer une impulsion de 500 µs au
  limiteur 74HC123 et vérifier qu'il coupe à 200 µs.
- **Critère de réussite :** V_GS = ± 11 à 13 V, fronts < 100 ns, pas de chevauchement des deux
  conductions, aucune oscillation parasite > 3 V, limiteur coupe à 200 µs ± 20 %.

| Mesure | Attendu | Mesuré |
|---|---|---|
| V_GS haut / bas, transistor haut | ≈ +12 / −12 V | |
| V_GS haut / bas, transistor bas | ≈ +12 / −12 V, en opposition | |
| Temps de montée | < 100 ns | |
| Durée max après limiteur | 200 µs | |
| Échauffement du TCG après 5 min | tiède | |

- **Conclusion :** À compléter

---

## E6 : SSTC en basse tension (24 puis 48 V, encadrant présent)

- **But :** premier fonctionnement complet, verrouillage sur la résonance, sans danger secteur.
- **Montage :** alimentation de laboratoire limitée à 2 A puis 4 A ; primaire 8 spires ; rétroaction par
  le TC ; interrupteur en mode test (100 Hz, T_on 50 puis 100 µs).
- **Méthode :** mesurer la fréquence de fonctionnement (sonde posée à distance), le courant moyen de
  l'alimentation, la forme de V_DS du transistor bas (sonde entre drain et source, **bus ≤ 48 V
  uniquement**), la température du radiateur après 5 min. Approcher un néon tenu par une perche isolante.
  Essayer 8, 7 puis 6 spires.
- **Critère de réussite :** fréquence de fonctionnement = f₀ mesurée en E2 ± 5 %, démarrage à chaque
  rafale, néon allumé à distance, radiateur < 50 °C, aucun transistor détruit.

| Bus | Spires | T_on | Fréquence | Courant moyen | Néon (distance) | Radiateur | Remarque |
|---|---|---|---|---|---|---|---|
| 24 V | 8 | 50 µs | | | | | |
| 48 V | 8 | 100 µs | | | | | |
| 48 V | 6 | 100 µs | | | | | |

- **Conclusion :** À compléter (réglage de la rétroaction retenu)

---

## E7 : montée progressive au secteur (encadrant présent)

- **But :** passer au bus 311 V sans casse.
- **Montage :** prise → wattmètre → transformateur d'isolement → variac → arrêt d'urgence → fusible T4A →
  montage. Zone balisée 3 m. Oscilloscope **non relié** au bus : mesure de fréquence par sonde posée à
  distance, courant primaire par un transformateur de courant (tore + 100 spires + charge 10 Ω) dont la
  sortie seule va à l'oscilloscope.
- **Méthode :** paliers 30, 60, 100, 150, 220 V au variac ; à chaque palier : 3 rafales de 10 s en mode
  test (100 Hz, T_on 100 µs), noter la puissance, le courant primaire crête, la longueur d'arc à l'œil ;
  couper, attendre, toucher le radiateur seulement après décharge (ou thermomètre infrarouge).
- **Critère de réussite :** aucun claquage ni fusible grillé jusqu'à 220 V ; courant primaire crête
  ≤ 25 A ; radiateur < 60 °C.

| Tension variac | Bus estimé | Puissance (wattmètre) | Courant primaire crête | Arc (estimé) | Radiateur | Remarque |
|---|---|---|---|---|---|---|
| 30 V | 42 V | | | | | |
| 60 V | 85 V | | | | | |
| 100 V | 141 V | | | | | |
| 150 V | 212 V | | | | | |
| 220 V | 311 V | | | | | |

- **Signature de l'encadrant présent :** À compléter (sur la fiche papier, pas dans ce dépôt)
- **Conclusion :** À compléter

---

## E8 : longueur des arcs (encadrant présent)

- **But :** deuxième mesure promise.
- **Montage :** cible = boule ou tige métallique reliée à la terre HF, montée sur un rail isolant qui
  permet de régler la distance au point de sortie d'arc ; règle graduée en fond, caméra à 3 m.
- **Méthode :** pour chaque réglage (T_on, fréquence de rafale), approcher la cible jusqu'à ce que l'arc
  l'atteigne à chaque rafale, puis l'éloigner jusqu'à ce qu'il ne l'atteigne plus que 1 fois sur 2 :
  cette distance est la **longueur d'arc** retenue. Noter aussi la longueur des aigrettes libres (vidéo).
  Noter température et humidité.
- **Critère de réussite :** arc ≥ 10 cm vers la cible à 220 V, T_on = 150 µs.

| T_on | Fréquence de rafale | Rapport cyclique | Distance cible (1 fois sur 2) | Aigrettes libres | Humidité |
|---|---|---|---|---|---|
| 50 µs | 100 Hz | 0,5 % | | | |
| 100 µs | 100 Hz | 1 % | | | |
| 150 µs | 100 Hz | 1,5 % | | | |
| 150 µs | 300 Hz | 4,5 % | | | |
| 150 µs | 600 Hz | 9 % | | | |

- **Conclusion :** À compléter (tracer longueur d'arc en fonction de T_on)

---

## E9 : puissance absorbée et échauffement (encadrant présent)

- **But :** troisième mesure promise ; vérifier le refroidissement par 40 °C.
- **Montage :** wattmètre de prise en amont de tout ; thermomètre infrarouge.
- **Méthode :** mesurer la puissance à vide (interrupteur désarmé : pertes à vide du transformateur
  d'isolement et du variac, plus le bloc 12 V du driver et du ventilateur s'il est branché derrière le
  même wattmètre ; noter le branchement choisi), puis pour chaque réglage de E8 ; fonctionnement de
  3 min au réglage le plus fort, températures à 1, 2, 3 min. **Puissance absorbée par la bobine =
  mesure − mesure à vide.** Énergie d'une séance complète relevée sur le wattmètre.
- **Critère de réussite :** puissance moyenne mesurée dans la plage 30-120 W à D = 5-10 % (sinon
  expliquer l'écart) ; radiateur < 60 °C après 3 min ; fusible intact.

| Réglage | Puissance mesurée | Puissance estimée (bobine seule, hors à vide) | Radiateur 1 / 2 / 3 min |
|---|---|---|---|
| À vide (désarmé) | | ≈ 15 W (estimation, selon le branchement) | |
| D = 1,5 % | | ≈ 9-18 W | |
| D = 4,5 % | | ≈ 27-54 W | |
| D = 9 % | | ≈ 54-108 W | |

Estimations = puissance pendant la rafale (≈ 0,6-1,2 kW, `calculs.md` § 4) × D.
| Énergie d'une séance | | ≈ 0,06 kWh | |

- **Conclusion :** À compléter

---

## E10 : modulation musicale (encadrant présent)

- **But :** démontrer que les arcs suivent la musique.
- **Montage :** (a) mode audio : téléphone → jack de l'interrupteur ; (b) mode morceaux : mélodies enregistrées dans l'ESP32 ;
  (c) option MIDI en direct : PC portable **débranché du secteur, hors de la zone**, relié en USB à
  l'interrupteur (lui-même sur batterie) ; application
  d'analyse de spectre sur un téléphone à 3 m.
- **Méthode :** jouer une gamme (Do4 à Do5), mesurer la fréquence de chaque note avec l'application ;
  jouer deux morceaux ; enregistrer vidéo et son.
- **Critère de réussite :** fréquence entendue = fréquence demandée ± 2 % sur toutes les notes de la
  gamme ; mélodie reconnaissable par un auditeur extérieur au projet.

| Note | Fréquence demandée | Fréquence mesurée | Écart |
|---|---|---|---|
| Do4 (60) | 261,6 Hz | | |
| Mi4 (64) | 329,6 Hz | | |
| Sol4 (67) | 392,0 Hz | | |
| La4 (69) | 440,0 Hz | | |
| Do5 (72) | 523,3 Hz | | |

- **Conclusion :** À compléter

---

## E11 : répétition générale de la démonstration (encadrant présent)

- **But :** vérifier que la démonstration publique est sûre et se déroule sans surprise.
- **Méthode :** installer la zone (balisage 3 m, panneaux, extincteur), désigner la personne à l'arrêt
  d'urgence, dérouler la liste de contrôle, faire la démonstration complète (néon, arcs, musique) en
  chronométrant, puis la procédure d'arrêt et de décharge.
- **Critère de réussite :** liste de contrôle complète, aucun spectateur dans la zone, arrêt d'urgence
  testé en début de séance, aucun appareil électronique perturbé hors zone, démonstration ≤ 10 min.
- **Conclusion :** À compléter
