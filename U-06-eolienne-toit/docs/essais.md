# Fiches d'essais (U-06)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, météo (vent,
température, poussière), montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter une photo ou
une vidéo dans `docs/photos/` et le fichier CSV du journal quand il existe. **Aucun essai n'a encore été
fait** (19/12/2026) : toutes les fiches ci-dessous sont au statut **à faire**, les tableaux de mesures
sont vides.

Règles pour tous les essais :

- Premier essai de chaque étape **en présence d'un encadrant** ; tout essai sur le toit avec un
  encadrant et au moins 2 personnes.
- Essais en rotation : zone balisée de 5 m, arrêt d'urgence à portée de main, frein à disque et goupille
  disponibles.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi
  avant de continuer.

---

## E0 : logique sur PC et Wokwi

- **Statut :** à faire
- **But :** vérifier la machine à états du frein et le délestage avant d'avoir le matériel.
- **Montage :** les scénarios du tableau sont déjà vérifiés par le compilateur (`tests/test_eolienne.cpp`). Reste à les voir sur un
  ESP32 seul avec `MODE_SIMULATION true` : `w 18` tempête, `w 6` retour au calme, `z 1` anémomètre cassé, `z 2` capteur du rotor
  cassé, `z 3` batterie débranchée (le rotor s'emballe), `r` réarmer.
- **Méthode :** dérouler les scénarios du tableau.
- **Critère de réussite :** toutes les lignes « OK ».

| Scénario | État / sortie attendu | Obtenu | OK ? |
|---|---|---|---|
| Mise sous tension | `DEMARRAGE`, frein serré 30 s, puis `MARCHE` | | |
| Vent moyen 10 min = 16 m/s | `FREIN_VENT_FORT` en < 5 s | | |
| Rafale 3 s = 21 m/s, moyenne 10 m/s | `FREIN_VENT_FORT` | | |
| Vent redescendu à 11 m/s pendant 10 min, sans rafale > 17 | Retour `MARCHE` | | |
| Rotor 260 tr/min | `FREIN_SURVITESSE` | | |
| 3 survitesses dans la journée | `DEFAUT`, réarmement manuel seulement | | |
| Bus éolien 42 V | `FREIN_TENSION` | | |
| Anémomètre muet, rotor à 100 tr/min | `DEFAUT` | | |
| SoC 45 % | Charge secondaire coupée, prioritaire alimentée | | |
| SoC 14 % | Les deux charges coupées | | |
| Remontée du SoC à 20 % puis 55 % | Prioritaire rétablie à 20 % (hystérésis), secondaire à 55 % | | |

**Conclusion :**

---

## E1 : étalonnage de l'anémomètre

- **Statut :** à faire
- **But :** vérifier la conversion 0,667 m/s par Hz du kit et la corriger.
- **Montage :** anémomètre du kit et anémomètre portatif **côte à côte** (≈ 0,5 m d'écart, même
  hauteur), sur le toit, par vent régulier ; plusieurs séances pour couvrir 3 à 12 m/s si possible.
  Complément : devant le ventilateur pour les faibles vitesses.
- **Méthode :** relever simultanément la moyenne sur 1 min des deux appareils (le portatif en mode
  moyenne si disponible, sinon 6 lectures espacées de 10 s) ; au moins 20 couples de valeurs.
  Tracer v_portatif en fonction de f (Hz) ; droite v = a · f + b.
- **Critère de réussite :** après correction, écart ≤ 0,5 m/s entre 3 et 15 m/s ; seuil de démarrage
  des coupelles ≤ 1,5 m/s.

| N° | f kit (Hz) | v kit (0,667 × f) | v portatif (m/s) | Écart |
|---|---|---|---|---|
| 1 | | | | |
| 2 | | | | |
| … | | | | |

- **Résultat :** a = ___ ; b = ___ ; écart max après correction : ___ m/s
- **Girouette :** tension lue pour chaque direction (N, NE, E…) comparée à la boussole : ___
- **Conclusion :**

---

## E2 : campagne de mesure du vent sur le toit

- **Statut :** à faire
- **But :** connaître le gisement **avant** de fabriquer l'éolienne (point de vigilance du dossier).
- **Montage :** station de l'étape 1, anémomètre à ≈ 1,75 m au-dessus du toit, à l'emplacement prévu.
- **Méthode :** journal à 1 min (vitesse moyenne, écart-type des valeurs à 1 s, rafale 3 s max,
  direction moyenne). Vidage de la carte SD chaque semaine ; contrôle de l'heure. Durée : **≥ 3 mois**,
  idéalement 12 mois (saison fraîche + Khamsin).
- **Critère de réussite :** ≥ 95 % des minutes valides ; rapport produit avec les éléments ci-dessous.
- **Point de décision :** si le vent moyen mesuré est < 3,5 m/s, discuter avec les encadrants : autre
  toit, mât plus haut, ou projet recentré sur la mesure.

| Mois | Minutes valides (%) | Vent moyen (m/s) | k Weibull | c (m/s) | Vent moyen jour / nuit | Direction dominante | Turbulence moyenne | Rafale max (m/s) | Énergie estimée avec la courbe (Wh/jour) |
|---|---|---|---|---|---|---|---|---|---|
| | | | | | | | | | |

- **Comparaison :** vent moyen du Global Wind Atlas au même point (10 m) : ___ m/s ; rapport
  toit / atlas : ___
- **Conclusion :**

---

## E3 : maquette 1/5 devant un ventilateur

- **Statut :** à faire
- **But :** apprendre à mesurer une courbe Cp(λ) et choisir le recouvrement des godets.
- **Montage :** maquette PETG (`fabrication.md`, étape 2) à 1 m devant le ventilateur ; vitesse de
  l'air mesurée à l'anémomètre portatif en 9 points sur la surface du rotor (moyenne) ; frein de Prony.
- **Méthode :** pour chaque recouvrement (e = 0 ; 0,15 d ; 0,25 d) et chaque vitesse du ventilateur :
  serrer progressivement le frein, relever F₁, F₂ et la vitesse au tachymètre. Calculer
  T = (F₁ − F₂) × r, P = T × ω, Cp = P / (½ ρ A v³), λ = ω R / v.
- **Limites :** l'écoulement d'un ventilateur n'est ni uniforme ni large : les Cp obtenus servent **à
  comparer** les variantes, pas comme valeurs absolues.
- **Critère de réussite :** courbe Cp(λ) obtenue pour les 3 variantes ; démarrage seul de la maquette
  dans toutes les positions ; variante retenue pour la taille réelle.

| e | v air (m/s) | n (tr/min) | F₁ (N) | F₂ (N) | T (N·m) | λ | Cp |
|---|---|---|---|---|---|---|---|
| | | | | | | | |

- **Conclusion (recouvrement retenu) :**

---

## E4 : banc du générateur

- **Statut :** à faire
- **But :** connaître le générateur réel et choisir le rapport de la courroie.
- **Montage :** `fabrication.md`, étape 3 (perceuse à colonne, bras de réaction 0,1 m + capteur de
  force, tachymètre, pont triphasé, résistances de charge).
- **Méthode :**
  1. À vide : tension redressée à 200, 400, 600, 800, 1 000, 1 200 tr/min → Ke (V par tr/min).
  2. Couple de crantage : couple nécessaire pour faire tourner l'arbre à la main (bras + capteur, très
     lentement).
  3. En charge (résistances, puis batterie via le régulateur) : U, I, couple, vitesse → rendement
     η_gén = U · I / (T · ω).
  4. Court-circuit (pont court-circuité, **brièvement**, ≤ 10 s) à 200, 400, 600 tr/min : courant et
     couple de freinage.
- **Critère de réussite :** Ke mesuré ; rapport i calculé (`calculs.md`, section 4) ; rendement ≥ 0,7
  entre 400 et 1 100 tr/min ; couple de crantage ≤ 0,1 N·m (sinon le rotor ne démarrera pas par vent
  faible).

| n (tr/min) | U à vide (V) | U en charge (V) | I (A) | Couple (N·m) | P élec (W) | P méca (W) | η |
|---|---|---|---|---|---|---|---|
| | | | | | | | |

- **Ke =** ___ ; **rapport retenu =** ___ ; **I court-circuit à 400 tr/min =** ___ A ; **couple de
  freinage =** ___ N·m
- **Conclusion :**

---

## E5 : frein électrique et sécurité positive

- **Statut :** à faire
- **But :** prouver que le frein se serre dans **tous** les cas de défaut.
- **Montage :** banc E4 + carte de puissance (pont, MOSFET, commande par optocoupleur, arrêt d'urgence)
  + ESP32. Générateur entraîné à ≈ 600 tr/min (équivalent ≈ 6-7 m/s).
- **Méthode et critère de réussite :**

| Cas | Attendu | Temps de serrage | OK ? |
|---|---|---|---|
| Commande logicielle (`m`) | Frein serré | | |
| Arrêt d'urgence enfoncé | Frein serré, même si l'ESP32 demande « desserré » | | |
| ESP32 débranché | Frein serré | | |
| ESP32 en redémarrage (bouton EN) | Frein serré pendant tout le redémarrage | | |
| Programme bloqué volontairement (boucle infinie) | Chien de garde → redémarrage → frein serré | | |
| Batterie débranchée, frein alimenté par le générateur seul | Frein serré, sans « hoquet » (sinon : condensateur de maintien) | | |
| Seuil de tension 40 V (vitesse augmentée, charge débranchée) | `FREIN_TENSION` | | |

- **Mesures :** vitesse résiduelle avec frein serré sous le couple maximal de la perceuse : ___ tr/min ;
  température du pont après 5 min de freinage : ___ °C
- **Conclusion :**

---

## E6 : équilibrage et rotation du rotor

- **Statut :** à faire
- **But :** un rotor qui tourne sans vibrer.
- **Montage :** rotor sur la tête de mât, sur le bâti au sol, zone balisée.
- **Méthode :** équilibrage statique (`fabrication.md`) ; puis rotation entraînée (générateur en moteur
  à basse tension, ou vent faible) ; téléphone fixé sur la platine, application **phyphox**
  (accéléromètre), à 50, 100, 150 tr/min ; faux-rond des flasques.
- **Critère de réussite :** équilibre indifférent ; vibration à 150 tr/min ≤ 0,5 m/s² efficace
  (estimation à confirmer : comparer d'abord au bruit de fond, rotor arrêté) ; aucun contact,
  aucun bruit de frottement ; faux-rond ≤ 3 mm.

| Vitesse (tr/min) | Vibration (m/s² eff.) | Fréquence dominante (Hz) | Remarques |
|---|---|---|---|
| 0 (bruit de fond) | | | |
| 50 | | | |
| 100 | | | |
| 150 | | | |

- **Masses d'équilibrage ajoutées :** ___ g à ___ mm du centre
- **Conclusion :**

---

## E7 : chaîne électrique complète sur banc

- **Statut :** à faire
- **But :** valider les mesures et la consommation propre avant d'aller dehors.
- **Montage :** banc E4 (générateur entraîné) → pont → INA228 → diode → régulateur hybride ← panneau
  (au soleil) ; régulateur → INA226 → batterie ; charges ; ESP32.
- **Méthode :**
  1. Comparer chaque INA au multimètre (tension) et à la pince DC ou au multimètre en série (courant) à
     3 niveaux de courant.
  2. Vérifier que le régulateur accepte le continu sur son entrée éolienne et que son délestage
     fonctionne quand la batterie est pleine (rotor simulé par la perceuse).
  3. Consommation propre : couper le générateur et le panneau, mesurer le courant batterie pendant
     1 h (ESP32 en fonctionnement normal).
  4. Compteurs jour / nuit : couvrir le panneau → la nuit doit être détectée.
- **Critère de réussite :** erreur ≤ 3 % sur les puissances ; délestage effectif ; consommation propre
  ≤ 0,6 W ; bascule jour / nuit correcte.

| Mesure | INA | Référence | Écart (%) |
|---|---|---|---|
| U éolien | | | |
| I éolien | | | |
| P solaire | | | |
| I batterie | | | |

- **Consommation propre :** ___ W
- **Conclusion :**

---

## E8 : essai au sol en vent réel

- **Statut :** à faire
- **But :** premier fonctionnement réel, avant le toit.
- **Montage :** `fabrication.md`, étape 7 ; station de vent à ≈ 3 m ; journal complet.
- **Méthode :** au moins 5 journées de vent varié ; noter le vent auquel le rotor démarre seul (depuis
  plusieurs positions de départ) et le vent auquel la charge commence ; essai du frein en vrai
  (commande manuelle puis seuil abaissé provisoirement à 8 m/s).
- **Critère de réussite :** démarrage seul ≤ 3,5 m/s dans toutes les positions ; production cohérente
  avec la courbe estimée (± 30 %) ; frein efficace ; λ en charge ≈ 0,7-0,9 (sinon changer le rapport).

| Intervalle de vent (m/s) | Nombre de minutes | P moyenne mesurée (W) | P estimée (W) | λ moyen |
|---|---|---|---|---|
| 3,5-4 | | | 2,1-3,2 | |
| … | | | | |

- **Conclusion :**

---

## E9 : contrôle de la fixation sur le toit

- **Statut :** à faire
- **But :** s'assurer que le mât ne peut pas tomber.
- **Méthode :** contrôle par une **personne qualifiée** (services techniques ou ingénieur structure)
  avant la mise en rotation : état de la dalle, ancrages (type, profondeur, essai de traction si
  demandé), couples de serrage, tension des 3 haubans, serre-câbles, verticalité, liaison à la terre,
  étanchéité du toit.
- **Critère de réussite :** fiche de contrôle signée (le nom de la personne reste **hors du dépôt
  public**, chez le coordinateur).

| Point de contrôle | Valeur / état | OK ? |
|---|---|---|
| Ancrages du pied | | |
| Ancrages des haubans (×3) | | |
| Tension des haubans (×3) | | |
| Couples de serrage (repères de peinture) | | |
| Verticalité | | |
| Terre du mât | | |
| Étanchéité du toit | | |

- **Conclusion :**

---

## E10 : courbe de puissance sur le toit

- **Statut :** à faire
- **But :** la puissance réelle en fonction du vent (méthode simplifiée inspirée de l'IEC 61400-12-1).
- **Méthode :** moyennes sur 1 min de la vitesse du vent (station en amont, corrigée par E1), de la
  puissance éolienne (INA228) et de la vitesse du rotor ; ρ calculé avec la température de l'air ;
  classer les minutes par **intervalles de 0,5 m/s** ; au moins 30 minutes par intervalle ; exclure les
  minutes où le vent vient de derrière l'éolienne par rapport à la station, et les minutes de frein ou de
  délestage. Durée ≥ 1 mois.
- **Critère de réussite :** ≥ 40 W à 10 m/s ; courbe publiée avec le nombre de minutes par intervalle.
- **Limite :** sur un toit peu venté, le vent de 10 m/s est rare (≈ 0,7 % du temps à 4 m/s de moyenne) :
  si l'intervalle compte moins de 30 minutes, l'indiquer et s'appuyer sur E8 (`calculs.md`, section 3).

| Intervalle (m/s) | Minutes | P mesurée (W) | P estimée (W) | Cp mesuré | λ |
|---|---|---|---|---|---|
| | | | | | |

- **Cp mesuré moyen :** ___ (estimation : 0,15)
- **Bruit à 5 m par ≈ 10 m/s :** ___ dB(A) (application du téléphone, indicatif)
- **Conclusion :**

---

## E11 : énergie produite après le coucher du soleil

- **Statut :** à faire
- **But :** répondre à la question du projet.
- **Méthode :** compteurs Wh éolien « jour » et « nuit » (coucher calculé et courant du panneau
  < 50 mA), relevés chaque jour à l'heure du lever ; ≥ 1 mois, idéalement une saison fraîche et un
  été.
- **Critère de réussite :** au moins 30 nuits complètes ; distribution des énergies de nuit (médiane,
  P80) ; comparaison avec l'estimation ; calcul de la réduction de batterie (`calculs.md`, section 7).

| Date | Coucher → lever | Vent moyen la nuit (m/s) | E éolien nuit (Wh) | E éolien jour (Wh) | E solaire (Wh) | E charges (Wh) |
|---|---|---|---|---|---|---|
| | | | | | | |

- **Médiane des nuits :** ___ Wh ; **P80 :** ___ Wh ; **nuits sans production :** ___ %
- **Conclusion :**

---

## E12 : freinage par vent fort réel

- **Statut :** à faire
- **But :** vérifier le frein automatique dans les vraies conditions.
- **Méthode :** lire le journal des événements après chaque épisode de vent fort (Khamsin, coups de
  vent) ; pour chaque déclenchement : cause, temps entre le seuil et le serrage, vitesse du rotor freiné,
  durée, réarmement.
- **Critère de réussite :** chaque dépassement de seuil suivi d'un serrage en < 5 s ; vitesse du rotor
  jamais > 250 tr/min ; rotor freiné ≤ 60 tr/min (sinon : frein mécanique commandé ou mise à l'abri
  systématique).

| Date / heure | Cause | Vent moyen / rafale (m/s) | Délai de serrage (s) | Rotor freiné (tr/min) | Réarmement |
|---|---|---|---|---|---|
| | | | | | |

- **Conclusion :**

---

## E13 : usages prioritaires

- **Statut :** à faire
- **But :** vérifier que l'énergie va d'abord à la charge prioritaire.
- **Méthode :** générateur et panneau déconnectés (frein serré, panneau couvert), décharger la batterie
  par les deux charges ; noter le SoC (comptage des Ah) et la tension aux coupures ; puis recharger et
  noter les remises en marche.
- **Critère de réussite :** secondaire coupée à 50 % (± 5 %), prioritaire à 15 % (± 5 %) ; remises en
  marche avec hystérésis (20 % et 55 %) ; pas de battement (marche / arrêt répétés).

| SoC (%) | Tension (V) | Charge secondaire | Charge prioritaire |
|---|---|---|---|
| | | | |

- **Conclusion :**

---

## E14 : endurance climat

- **Statut :** à faire
- **But :** 30 jours de fonctionnement sans intervention.
- **Méthode :** journal continu ; inspection hebdomadaire (rivets, repères de peinture, courroie,
  haubans, poussière dans les boîtiers, corrosion) ; températures du boîtier et de la batterie.
- **Critère de réussite :** aucune panne ni redémarrage inexpliqué ; boîtier ≤ 60 °C ; batterie ≤ 45 °C en
  charge ; aucun écrou desserré ; données ≥ 95 % des minutes.

| Semaine | Pannes / redémarrages | T max boîtier (°C) | T max batterie (°C) | Inspection mécanique | Remarques |
|---|---|---|---|---|---|
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |

- **Conclusion :**
