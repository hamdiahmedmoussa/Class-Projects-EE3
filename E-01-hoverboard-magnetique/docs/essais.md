# Fiches d'essais (E-01)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante, montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans
`docs/photos/` et le fichier CSV du journal quand il existe. **Aucun essai n'a encore été fait**
(11/12/2026).

Règles pour tous les essais :

- **Essais E2 à E8 (rotor aimanté en rotation) : encadrant présent** (Dr Fathi Farah Fadoul ou Mme Hamda
  Abdi Atteyeh, ou personne désignée), carter fermé, lunettes, personne dans le plan des rotors.
  Liste de contrôle du README (rubrique 13) cochée avant de commencer.
- Toujours noter la **température ambiante** et la **température de la plaque** au début et à la fin
  (la conductivité baisse quand le métal chauffe).
- Les trois mesures promises par le dossier : **hauteur de lévitation**, **portance selon la vitesse de
  rotation**, **puissance consommée**.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi avant
  de passer à l'essai suivant.

---

## S0 : simulation Wokwi du programme

- **But :** vérifier la logique du programme (rampe, limites, arrêts) avant d'avoir le matériel.
- **Montage :** un ESP32 seul (réel ou Wokwi), `MODE_SIMULATION true` : banc imaginaire, ESC toujours à 1 000 µs. Pannes : `z 1` à `z 4`
  (README, rubrique 10). La liaison perdue est vérifiée par les tests, puis sur la vraie planche.
- **Méthode :** dérouler les scénarios du tableau.
- **Critère de réussite :** toutes les réactions conformes.

| Scénario | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Mise sous tension | 1 000 µs sur les deux sorties pendant 3 s, pas d'armement si consigne ≠ 0 | | |
| Consigne 0 → 5 000 tr/min | Montée progressive (≤ 200 tr/min par seconde) | | |
| Vitesse « mesurée » > 6 000 tr/min | Arrêt, raison affichée, réarmement bloqué | | |
| Bouton d'arrêt appuyé (ou fil coupé) | Les deux sorties à 1 000 µs en < 0,5 s | | |
| Liaison télécommande coupée > 200 ms (phase 4) | Arrêt | | |
| Température simulée > seuil | Arrêt | | |
| Commande `b` (balayage) | Paliers de 1 000 à 6 000 tr/min, une ligne CSV par palier | | |

- **Conclusion :**

---

## E0 : démonstrations de Lenz (sans moteur)

- **But :** voir les courants de Foucault avant de construire le banc ; vidéo pour la présentation.
- **Montage :** un aimant N42 (ou un empilement) qui tombe dans un tube vertical de ≈ 30 cm :
  PVC, aluminium, cuivre. Puis un aimant qui glisse sur la plaque d'aluminium inclinée à 30-45°.
- **Méthode :** chronométrer 5 chutes par tube (vidéo au ralenti du téléphone si possible), moyenne.
- **Mesures :**

| Tube | Chute 1 (s) | 2 | 3 | 4 | 5 | Moyenne |
|---|---|---|---|---|---|---|
| PVC | | | | | | |
| Aluminium | | | | | | |
| Cuivre | | | | | | |

- **Critère de réussite :** chute nettement plus lente dans les tubes métalliques que dans le PVC, et
  plus lente dans le cuivre que dans l'aluminium (meilleur conducteur).
- **Conclusion :**

---

## E1 : commande et arrêts, rotor sans aimants

- **But :** valider le programme, les ESC, la mesure de vitesse et de puissance, et les arrêts, **sans
  aucun aimant**.
- **Montage :** banc, moteur avec un disque PETG nu (sans aimants) portant la pastille de vitesse ;
  alimentation 12 V / 30 A, coupe-batterie, fusible, INA226 ; carter fermé.
- **Méthode :**
  1. Calibrer les ESC **sans disque monté** ; désactiver le frein ; vérifier le sens de rotation.
  2. Monter le disque nu. Relever la table PWM → vitesse (1 100 à 2 000 µs par pas de 100 µs) avec le
     TCRT5000 et le tachymètre laser.
  3. Relever la puissance à vide à chaque palier.
  4. Tester chaque arrêt : bouton, touche `x`, coupe-batterie, limite de vitesse (abaisser
     temporairement la limite à 3 000 tr/min).
- **Mesures :**

| PWM (µs) | Vitesse ESP32 (tr/min) | Vitesse laser (tr/min) | Écart (%) | Tension (V) | Courant (A) | Puissance (W) |
|---|---|---|---|---|---|---|
| 1 100 | | | | | | |
| 1 200 | | | | | | |
| … | | | | | | |
| 2 000 | | | | | | |

| Arrêt | Temps de réaction mesuré (vidéo) | OK ? |
|---|---|---|
| Bouton | | |
| Touche `x` | | |
| Coupe-batterie | | |
| Limite de vitesse | | |

- **Critère de réussite :** écart de vitesse ESP32 / laser ≤ 2 % ; consigne coupée en < 0,5 s par
  chaque arrêt ; aucune vibration anormale.
- **Conclusion :**

---

## E2 : survitesse du rotor aimanté (sans plaque)

- **But :** prouver que les aimants tiennent à la **vitesse maximale possible** (≈ 8 800 tr/min avec une
  batterie 3S pleine), avant tout autre essai. Point de vigilance n° 1 du dossier.
- **Montage :** banc, rotor aimanté, **aucune plaque** (élévateur au plus bas), carter fermé, tout le
  monde à ≥ 1,5 m et hors du plan du rotor, encadrant présent. Alimentation réglée à 12,6 V (comme une
  LiPo pleine), limite logicielle relevée **pour cet essai seulement**.
- **Méthode :**
  1. Paliers de 2 000, 4 000, 6 000 tr/min, 30 s chacun ; arrêt et inspection après chaque palier.
  2. Plein gaz (vitesse maximale à vide) pendant **60 s**.
  3. Arrêt, inspection : aimants, frette, fissures du PETG, vis, jeu du moteur. Photo.
  4. Remettre la limite logicielle à 6 000 tr/min et le vérifier.
- **Mesures :** vitesse maximale atteinte : ……… tr/min ; vibrations (rien / faibles / fortes) : ……… ;
  état après essai : ………
- **Critère de réussite :** aucun aimant déplacé, aucune fissure, vibrations faibles à toutes les vitesses.
  **Un échec = on ne passe pas à E3** : revoir la frette, le collage ou l'équilibrage.
- **Conclusion :**

---

## E3 : courbe portance / vitesse (un rotor, aluminium)

- **But :** le **résultat scientifique principal** : portance et puissance en fonction de la vitesse,
  à plusieurs hauteurs, comparées au modèle de Reitz.
- **Montage :** banc complet (`fabrication.md` §2), plaque aluminium 1050 250 × 250 × 3 mm sur la
  balance (et/ou le capteur HX711), fil horizontal, DS18B20 sur la plaque.
- **Méthode :**
  1. Plaque abaissée (h ≥ 20 mm). Tarer la balance avec la plaque.
  2. Démarrer le rotor, monter à 1 000 tr/min.
  3. Remonter la plaque à la hauteur de mesure (h = 8 mm d'abord, puis 5, puis 3 mm).
  4. Paliers de 1 000, 2 000, 3 000, 4 000, 5 000, 6 000 tr/min, **10 s** par palier ; noter la
     lecture de la balance à la fin du palier (ou laisser le programme faire le balayage `b`).
  5. Redescendre la plaque, ralentir, arrêter. Laisser refroidir la plaque sous 35 °C avant la hauteur
     suivante.
  6. Option : fil horizontal sur un dynamomètre → force de traînée → puissance mécanique `τ·ω`.
- **Calculs :** portance `F = (lecture en g) × 9,81 / 1 000` N ; puissance électrique `P = U × I`.
- **Mesures (une table par hauteur) :**

Hauteur h = ……… mm ; température ambiante ……… °C ; plaque au début ……… °C, à la fin ……… °C

| Vitesse (tr/min) | Balance (g) | Portance (N) | Tension (V) | Courant (A) | Puissance (W) | Traînée (N, option) | Portance estimée (N) |
|---|---|---|---|---|---|---|---|
| 1 000 | | | | | | | |
| 2 000 | | | | | | | |
| 3 000 | | | | | | | |
| 4 000 | | | | | | | |
| 5 000 | | | | | | | |
| 6 000 | | | | | | | |

- **Exploitation :** tracer portance et puissance en fonction de la vitesse (tableur ou Python) ; en
  déduire `F_0` et `w` mesurés en ajustant `F_L = F_0·v²/(v²+w²)` ; comparer à `calculs.md` §14.
- **Critère de réussite :** portance **≥ 6 N à 3 mm** à 5 000 ou 6 000 tr/min ; courbe croissante qui se
  stabilise à grande vitesse (forme du modèle) ; mesures répétables à ± 10 % (refaire un palier).
- **Conclusion :**

---

## E4 : échauffement

- **But :** vérifier que la plaque, les aimants et le moteur restent dans leurs limites, et voir l'effet
  de la chaleur sur la portance.
- **Montage :** comme E3, h = 3 mm, aluminium.
- **Méthode :** 5 000 tr/min pendant 3 min ; relever toutes les 30 s la portance, la puissance, la
  température de la plaque (DS18B20 + thermomètre IR sur ruban noir), du moteur ; à l'arrêt, température
  des aimants (thermomètre IR sur le fond du rotor). **Arrêter dès que la plaque dépasse 60 °C.**
- **Mesures :**

| Temps (s) | Portance (N) | Puissance (W) | T plaque (°C) | T moteur (°C) |
|---|---|---|---|---|
| 0 | | | | |
| 30 | | | | |
| … | | | | |
| 180 | | | | |

T aimants à l'arrêt : ……… °C ; T ambiante : ……… °C

- **Critère de réussite :** plaque < 60 °C, aimants < 60 °C, moteur < 80 °C après 3 min ; sinon, fixer
  une durée maximale de fonctionnement et des pauses.
- **Conclusion :**

---

## E5 : cuivre contre aluminium (et fer arrière)

- **But :** mesurer le gain du cuivre (portance plus forte, puissance plus faible) et, en option, celui du
  fer arrière ; décider si l'arène en cuivre vaut ≈ 150 USD.
- **Montage :** comme E3, avec la plaque de cuivre 250 × 250 × 3 mm ; puis rotor avec couvercle acier.
- **Méthode :** protocole E3 complet à h = 3 et 5 mm.
- **Mesures :** mêmes tables que E3, pour chaque configuration :

| Configuration | Portance à 3 mm, 5 000 tr/min (N) | Puissance (W) | Portance / puissance (N/W) | w ajusté (m/s) |
|---|---|---|---|---|
| Aluminium, couvercle alu | | | | |
| Cuivre, couvercle alu | | | | |
| Aluminium, fer arrière | | | | |
| Cuivre, fer arrière | | | | |

- **Critère de réussite :** comparaison faite avec les mêmes réglages ; rapport portance/puissance du
  cuivre ≥ 1,3 fois celui de l'aluminium (estimation ≈ 1,65 d'après les `w`).
- **Conclusion (dont décision sur l'arène en cuivre et le couvercle) :**

---

## E6 : planche guidée (2 rotors contrarotatifs)

- **But :** première lévitation de la planche complète, sans risque qu'elle s'échappe.
- **Montage :** planche complète sur LiPo 3S chargée, dans les guides verticaux (`fabrication.md` §3.3),
  au-dessus de la plaque de l'arène abaissée (h ≥ 20 mm) ; planche pesée : ……… g.
- **Méthode :**
  1. Les deux rotors à 4 000 tr/min, même vitesse.
  2. Remonter lentement la plaque jusqu'à ce que la planche décolle de ses appuis.
  3. Paliers de 4 000, 5 000, 6 000 tr/min : hauteur (VL6180X + cales), puissance, rebonds (vidéo au
     ralenti).
  4. Mesurer le couple résiduel : force sur un guide (dynamomètre) ou rotation si on libère un guide.
  5. Redescendre la plaque, arrêter.
- **Mesures :**

| Vitesse (tr/min) | Hauteur (mm) | Puissance (W) | Courant (A) | Oscillations (oui / non, fréquence) | Remarques |
|---|---|---|---|---|---|
| 4 000 | | | | | |
| 5 000 | | | | | |
| 6 000 | | | | | |

- **Critère de réussite :** planche décollée, **hauteur ≥ 3 mm**, pas de contact pendant 30 s, roulis
  stable.
- **Conclusion :**

---

## E7 : planche libre dans l'arène

- **But :** lévitation stable sans guide ; régulation du lacet ; sécurité de la télécommande ; autonomie.
- **Montage :** arène fermée (`fabrication.md` §4), télécommande ESP-NOW « homme mort », MPU-6050 actif.
- **Méthode :**
  1. Lancement comme E6 (plaque abaissée, puis remontée), guides retirés.
  2. Régulation du lacet coupée puis active : relever la vitesse de rotation de la planche (°/s).
  3. **Perte de liaison volontaire** (éteindre la télécommande) : mesurer le temps jusqu'à l'arrêt.
  4. Autonomie : vol continu jusqu'à la coupure à 3,5 V/élément (en surveillant la température),
     ou extrapolation à partir de l'énergie consommée en 1 min.
- **Mesures :** rotation sans régulation ……… °/s ; avec régulation ……… °/s ; temps d'arrêt après perte
  de liaison ……… s ; hauteur ……… mm ; énergie par minute ……… Wh ; autonomie ……… min.
- **Critère de réussite :** 30 s sans contact ; rotation < 30°/s avec régulation ; arrêt en < 0,5 s si
  la liaison est perdue.
- **Conclusion :**

---

## E8 : déplacement par inclinaison des rotors (bonus)

- **But :** montrer qu'incliner les rotors fait avancer la planche.
- **Montage :** planche avec les 2 servos d'inclinaison ; dans l'arène ; un fil relie la planche à un
  dynamomètre fixé à la paroi.
- **Méthode :** inclinaison de 0, 2, 4 et 5° (les deux rotors dans le même sens) à 5 000 tr/min ; lire la
  force de poussée sur le dynamomètre ; puis fil retiré, vidéo du déplacement.
- **Mesures :**

| Inclinaison (°) | Poussée (N) | Hauteur (mm) | Puissance (W) |
|---|---|---|---|
| 0 | | | |
| 2 | | | |
| 4 | | | |
| 5 | | | |

- **Critère de réussite :** poussée mesurable (> 0,05 N) qui augmente avec l'inclinaison ; planche qui
  avance sans toucher la plaque.
- **Conclusion :**
