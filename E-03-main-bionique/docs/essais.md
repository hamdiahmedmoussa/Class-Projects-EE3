# Fiches d'essais (E-03)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante, montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans
`docs/photos/` et le fichier CSV quand il existe. **Aucun essai n'a encore été fait** (19/12/2026).

Règles pour tous les essais :

- **Aucun essai sur une personne avant que E1 (vérification de sécurité électrique) soit réussi**, et E1
  est refait après toute modification du câblage du brassard.
- Essais sur une personne : **volontaire** de la promotion, informé et d'accord, sans blessure ni irritation
  de la peau, sans stimulateur cardiaque ni autre implant électronique. Encadrant prévenu de la séance.
- **Pas de nom dans ce dépôt** : chaque volontaire reçoit un code (V01, V02…). La correspondance code / nom
  et les accords restent chez le coordinateur, hors du dépôt. Les fichiers de signaux sont nommés avec le
  code seulement.
- Les trois mesures promises par le dossier : **taux de gestes correctement reconnus** (E6, E9, E10),
  **délai de réaction** (E6, E11), **force de serrage** (E5, E7).
- Noter à chaque fois : position des électrodes (photo), temps depuis la pose, température ambiante.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi avant
  de passer à l'essai suivant.
- Annoncer chaque taux avec son incertitude (`calculs.md` §9).

| N° | Essai | Personne ? | Dépend de |
|---|---|---|---|
| S0 | Simulation Wokwi des deux programmes | Non | — |
| E0 | Canal fait maison sur fantôme | Non | — |
| E1 | Vérification de sécurité électrique | Non | E0 |
| E2 | Premier signal EMG (capteur du commerce), choix des positions | Oui | E1 |
| E3 | Canal fait maison sur l'avant-bras | Oui | E0, E1 |
| E4 | Main : course et calibration des doigts | Non | — |
| E5 | Force de serrage maximale et courant | Non | E4 |
| E6 | Commande tout-ou-rien (ouvrir / fermer) | Oui | E2, E4 |
| E7 | Commande à deux sites et dosage de la force | Oui | E5, E6 |
| E8 | Saisie d'objets du quotidien | Oui | E7 |
| E9 | Reconnaissance des gestes hors ligne | Oui | E2, E3 |
| E10 | Reconnaissance des gestes en ligne | Oui | E9, E4 |
| E11 | Délai de réaction | Oui | E6 ou E10 |
| E12 | Endurance, sueur et chaleur | Oui | E10 |

---

## S0 : simulation Wokwi

- **But :** vérifier la logique des deux programmes avant d'avoir le matériel.
- **Montage :** deux simulations séparées (Wokwi ne simule pas la liaison ESP-NOW entre deux cartes).
  Brassard : 2 potentiomètres remplacent les enveloppes EMG des canaux 1 et 2, un bouton = calibration.
  Main : ESP32 + 5 servos ; les paquets du brassard sont remplacés par des commandes tapées au moniteur série.
- **Méthode :** dérouler les scénarios.
- **Critère de réussite :** toutes les réactions conformes.

| Scénario | Réaction attendue | Obtenue | OK ? |
|---|---|---|---|
| Brassard : potentiomètres au minimum | « repos » | | |
| Brassard : potentiomètre 1 au-dessus du seuil | « fermer », intensité qui suit le potentiomètre | | |
| Brassard : potentiomètre 2 au-dessus du seuil | « ouvrir » | | |
| Brassard : potentiomètre au maximum (saturation) | « contact douteux », LED allumée | | |
| Main : commande « fermer 50 % » | Les 5 doigts vont à 50 % de leur course, sans à-coup | | |
| Main : plus de commande pendant 300 ms | Les doigts **gardent** leur position | | |
| Main : « contact douteux » | Les doigts gardent leur position | | |
| Main : courant simulé > limite | Arrêt du serrage, message | | |

- **Conclusion :**

---

## E0 : canal fait maison sur fantôme (sans personne)

- **But :** mesurer le gain et la bande passante réels du canal fait maison (`calculs.md` §2).
- **Montage « fantôme » :** générateur de fonctions → pont diviseur 100 kΩ / 100 Ω (division par ≈ 1 000)
  → entrées + et − du canal ; référence du canal sur le point bas du diviseur. Canal alimenté par la
  batterie externe. Oscilloscope sur la sortie (ici on peut, **personne n'est branché**).
- **Méthode :** sinus de 2 mV crête à crête à l'entrée (2 V au générateur). Relever la sortie pour 5, 10,
  20, 50, 100, 200, 450, 1 000 Hz. Puis entrée à zéro (entrées reliées à la référence) : relever le bruit de
  sortie (valeur efficace).

| Fréquence (Hz) | Entrée (mV cc) | Sortie (V cc) | Gain mesuré | Gain en dB |
|---|---|---|---|---|
| 5 | 2 | | | |
| 10 | 2 | | | |
| 20 | 2 | | | |
| 50 | 2 | | | |
| 100 | 2 | | | |
| 200 | 2 | | | |
| 450 | 2 | | | |
| 1 000 | 2 | | | |

Bruit de sortie entrées court-circuitées : ……… mV eff. → ramené à l'entrée : ……… µV eff.

- **Critère de réussite :** gain à 100 Hz = 1 000 ± 20 % (après réglage de l'ajustable) ; coupures à − 3 dB
  à 20 Hz ± 3 Hz et 450 Hz ± 50 Hz ; bruit ramené à l'entrée < 5 µV eff. ; tension continue de sortie au
  repos = 1,32 V ± 0,1 V.
- **Conclusion :**

---

## E1 : vérification de sécurité électrique (avant toute pose d'électrode)

- **But :** prouver qu'il n'existe **aucun chemin électrique** entre les électrodes et le secteur.
- **Méthode :** liste à cocher, brassard complet monté, batterie externe **débranchée de son chargeur**.

| Contrôle | Méthode | Résultat | OK ? |
|---|---|---|---|
| Le brassard n'a qu'une source : la batterie externe | Visuel | | |
| Aucun câble entre le brassard et la main, le PC ou un appareil secteur | Visuel | | |
| Isolement brassard ↔ main | Multimètre (Ω) entre la masse du brassard et la masse de la main : circuit ouvert (> 10 MΩ ou « OL ») | | |
| Résistances de 220 kΩ en place sur les 3 entrées du canal fait maison | Multimètre, alimentation coupée | | |
| Toutes les électrodes prévues sur le même avant-bras | Protocole | | |
| La batterie externe ne se recharge pas pendant l'essai (règle affichée) | Visuel | | |
| Arrêt d'urgence de la main : coupe bien le + des servos | Appuyer, mesurer 0 V au bornier | | |
| Perte de la liaison radio : la main garde sa position | Éteindre le brassard | | |

- **Critère de réussite :** toutes les lignes OK. Sinon, **aucun essai sur une personne**.
- **Conclusion :**

---

## E2 : premier signal EMG (capteurs du commerce) et choix des positions

- **But :** voir un EMG propre, choisir la position des électrodes, régler les seuils de qualité du contact.
- **Montage :** brassard (2 MyoWare), électrodes posées selon le protocole (`fabrication.md` §2). Les données
  passent par radio à la main, qui les transmet au PC (traceur série).
- **Méthode :** pour chaque canal : 10 s de repos, puis 5 contractions de 3 s (fermer le poing / ouvrir
  grand la main), 5 s de repos entre deux. Relever la RMS au repos et en contraction. Essayer 2 ou 3
  positions pour chaque canal.

| Canal | Position (photo n°) | RMS repos | RMS contraction | Rapport signal/bruit (contraction / repos) | 50 Hz visible ? |
|---|---|---|---|---|---|
| 1 | | | | | |
| 2 | | | | | |

- Vérifier aussi : la batterie externe ne s'éteint pas toute seule (courant trop faible).
- **Critère de réussite :** rapport signal/bruit ≥ 10 sur chaque canal ; les deux canaux se distinguent
  nettement (fermer → surtout le canal 1, ouvrir → surtout le canal 2) ; aucun « contact douteux » avec des
  électrodes bien posées, et alerte déclenchée quand on décolle volontairement une électrode.
- **Conclusion :**

---

## E3 : canal fait maison sur l'avant-bras

- **But :** comparer le canal fait maison à un capteur du commerce posé à côté.
- **Condition :** E0 et E1 réussis.
- **Méthode :** même protocole que E2 ; puis tester 2 positions pour le canal 3 (fléchisseur radial du
  carpe, muscles du côté du pouce) en faisant les gestes « pince » et « pointer ».
- **Mesures :** RMS repos, RMS contraction, rapport signal/bruit, part du 50 Hz (avant le coupe-bande),
  saturations éventuelles (tension continue des électrodes).
- **Critère de réussite :** rapport signal/bruit ≥ 10 ; pas de saturation après 2 min de stabilisation ; la
  position retenue pour le canal 3 réagit davantage à la pince ou au pointer qu'aux autres gestes.
- **Conclusion :**

---

## E4 : main, course et calibration des doigts (sans EMG)

- **But :** régler les angles « ouvert » (0 %) et « fermé » (100 %) de chaque doigt, vérifier la course.
- **Méthode :** d'abord servos **sans tendon** (aller à 90°, puis balayage lent), puis avec tendons :
  calibration au clavier, doigt par doigt, enregistrée en mémoire. Mesurer l'angle de flexion de chaque
  doigt (rapporteur) et la rotation du servo nécessaire.

| Doigt | Angle servo ouvert | Angle servo fermé | Rotation (°) | Flexion obtenue | Bruit / point dur ? |
|---|---|---|---|---|---|
| Pouce | | | | | |
| Index | | | | | |
| Majeur | | | | | |
| Annulaire | | | | | |
| Auriculaire | | | | | |

Masse main + avant-bras : ……… g.

- **Critère de réussite :** chaque doigt va de tendu à plié sans forcer en butée (courant au repos
  < 100 mA par servo) ; rotation ≤ 180° ; masse ≤ 800 g.
- **Conclusion :**

---

## E5 : force de serrage maximale et courant

- **But :** mesurer la force réelle (`calculs.md` §6) et étalonner le courant et les FSR comme mesures
  indirectes de la force.
- **Montage :** cylindre dynamométrique étalonné (`fabrication.md` §5), INA219, FSR.
- **Méthode :** commande au clavier, fermeture par paliers de 10 % au-delà du contact ; 3 répétitions.
  Pour la pince : un objet plat (cale de 10 mm) entre pouce et index posé sur la balance, ou FSR étalonnés.
  **Ne pas rester plus de 2 s au blocage** (échauffement).

| Prise | Commande (%) | Force (N) essai 1 | 2 | 3 | Courant total (A) | FSR pouce / index |
|---|---|---|---|---|---|---|
| Globale (cylindre Ø 50) | 60 | | | | | |
| Globale | 80 | | | | | |
| Globale | 100 | | | | | |
| Pince | 100 | | | | | |

- Tracer : force en fonction du courant (droite d'étalonnage), force en fonction de la lecture des FSR.
- **Critère de réussite :** prise globale ≥ 15 N ; pince ≥ 3 N ; relation force / courant à peu près
  linéaire (utilisable pour la limite de sécurité).
- **Conclusion :**

---

## E6 : commande tout-ou-rien (ouvrir / fermer)

- **But :** première commande de la main par les muscles ; premier taux et premier délai.
- **Méthode :** l'opérateur annonce au hasard (tirage préparé à l'avance) « ouvre » ou « ferme », **40
  commandes** (20 de chaque). Le volontaire contracte. Réussite = la main fait le bon mouvement en moins de
  2 s, sans mouvement parasite. Compter aussi les mouvements non demandés pendant 2 min de repos (bras
  immobile, puis bras qui bouge sans serrer).

| Commandes | Réussies | Taux | Mouvements parasites en 2 min (bras immobile / bras qui bouge) |
|---|---|---|---|
| 40 | | | / |

- **Critère de réussite :** taux ≥ 95 % (≥ 38 sur 40) ; au plus 1 mouvement parasite en 2 min bras immobile.
- **Conclusion :**

---

## E7 : commande à deux sites et dosage de la force

- **But :** vérifier qu'on peut **doser** la force de serrage avec l'intensité de la contraction.
- **Méthode :** la main serre le cylindre dynamométrique. Le volontaire vise trois niveaux annoncés :
  faible, moyen, fort ; 10 essais par niveau, ordre au hasard. Il voit (ou non, deuxième série) l'affichage
  de la force.

| Niveau visé | Cible (N) | Forces mesurées (10 essais) | Moyenne | Écart-type |
|---|---|---|---|---|
| Faible | ≈ 3 | | | |
| Moyen | ≈ 8 | | | |
| Fort | ≥ 15 | | | |

- **Critère de réussite :** les trois niveaux sont distincts (les moyennes sont séparées d'au moins deux
  écarts-types) ; aucun dépassement de la limite de courant.
- **Conclusion :**

---

## E8 : saisie d'objets du quotidien

- **But :** démonstration utile : saisir, tenir et relâcher des objets, en dosant la force.
- **Méthode :** 5 tentatives par objet : saisir sur la table, soulever de 10 cm, tenir 30 s, reposer, lâcher.

| Objet | Réussites / 5 | Remarques (glisse, écrase, tombe) |
|---|---|---|
| Bouteille d'eau 0,5 L (≈ 500 g) | | |
| Gobelet en plastique souple **vide** (ne pas l'écraser) | | |
| Balle de tennis | | |
| Clé ou carte (pince) | | |
| Stylo (pince) | | |

- **Critère de réussite :** bouteille tenue 30 s dans au moins 4 essais sur 5 ; gobelet saisi sans être
  écrasé dans au moins 4 essais sur 5.
- **Conclusion :**

---

## E9 : reconnaissance des gestes hors ligne

- **But :** mesurer ce que le classifieur peut faire avec les signaux enregistrés.
- **Gestes :** repos, ouvrir, fermer, pince, pointer (5 classes).
- **Méthode :** enregistrement guidé par le programme du PC (consigne à l'écran) : chaque geste tenu 3 s,
  repos 3 s, **10 répétitions par geste**, dans un ordre au hasard. Entraîner la LDA et mesurer le taux par
  validation croisée **par répétition** (on n'entraîne jamais et on ne teste jamais sur la même
  répétition). Refaire avec 3 classes (repos, ouvrir, fermer), puis avec les 2 canaux du commerce seulement,
  puis avec les 3 canaux.

| Configuration | Taux hors ligne | Gestes les plus confondus |
|---|---|---|
| 3 classes, 2 canaux | | |
| 5 classes, 2 canaux | | |
| 5 classes, 3 canaux | | |

- Joindre la **matrice de confusion** (image dans `docs/photos/`).
- **Critère de réussite :** 3 classes ≥ 90 % ; 5 classes ≥ 85 %.
- **Conclusion :**

---

## E10 : reconnaissance des gestes en ligne

- **But :** le taux qui compte : en direct, la main obéit-elle ?
- **Méthode :** modèle chargé dans le brassard. L'opérateur annonce **20 fois chaque geste** (100 au total,
  ordre au hasard). Réussite = la main prend la bonne posture en moins de 2 s et la garde 1 s.

| Geste | Réussites / 20 |
|---|---|
| Repos | |
| Ouvrir | |
| Fermer | |
| Pince | |
| Pointer | |
| **Total** | **/ 100** |

- **Critère de réussite :** taux total ≥ 80 % (± 8 points, `calculs.md` §9) ; aucun geste sous 60 %.
- **Conclusion :**

---

## E11 : délai de réaction

- **But :** mesurer le délai entre le début de la contraction et le début du mouvement (`calculs.md` §5).
- **Montage :** le brassard allume une LED dès que la RMS brute du canal dépasse un seuil bas
  (= début de contraction, **avant** fenêtre et classifieur). Téléphone à 240 images/s qui filme à la fois la
  LED et la main. En plus, le brassard enregistre lui-même le temps entre le début de contraction et
  l'envoi de la décision.
- **Méthode :** 20 fermetures et 20 ouvertures. Compter les images entre l'allumage de la LED et le premier
  mouvement visible d'un doigt (1 image = 4,2 ms). Mesurer aussi le temps de fermeture complète.

| Mesure | Moyenne (ms) | Minimum | Maximum |
|---|---|---|---|
| Début contraction → décision envoyée (journal du brassard) | | | |
| Début contraction → début du mouvement (vidéo) | | | |
| Fermeture complète | | | |

- **Critère de réussite :** début du mouvement ≤ 300 ms en moyenne ; fermeture complète ≤ 1 s.
- **Conclusion :**

---

## E12 : endurance, sueur et chaleur

- **But :** vérifier que le système reste fiable pendant une vraie séance, avec la chaleur de Djibouti.
- **Méthode :** séance de 30 min (ou 1 h) dans une salle **sans** climatisation si possible : refaire un
  test court en ligne (20 commandes) toutes les 10 min, sans recalibrer. Relever la température ambiante, la
  température des servos (thermomètre IR), l'état des électrodes (décollement), la charge de la batterie (pourcentage au début et à la fin : il sert à
  **extrapoler l'autonomie** du brassard, objectif ≥ 8 h ; pour une vraie mesure, laisser le brassard
  allumé sans personne jusqu'à l'arrêt de la batterie et noter la durée).

| Temps (min) | Température ambiante | Taux (/20) | Température servo le plus chaud | Contact douteux ? |
|---|---|---|---|---|
| 0 | | | | |
| 10 | | | | |
| 20 | | | | |
| 30 | | | | |

- **Critère de réussite :** taux qui ne baisse pas de plus de 10 points sur 30 min ; servos < 60 °C ; aucune
  pièce en PETG déformée.
- **Conclusion :**
