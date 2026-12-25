# Fiches d'essais du projet U-02

Remplir une fiche par essai : date, montage, mesures, ce qui a marché, ce qui n'a pas marché.
Ajouter une photo ou une vidéo dans `docs/photos/` quand c'est possible. **Aucun essai n'est encore fait** (le programme est écrit et sa logique testée par le compilateur, mais il n'a tourné sur aucune carte).
Une valeur non mesurée reste vide : ne jamais recopier l'estimation à la place de la mesure.

## E0 : simulation Wokwi

- **Statut : à faire**
- **But :** vérifier la logique avant d'avoir le matériel.
- **Montage :** `firmware/reservoir/diagram.json` (ESP32, écran, bouton, LED d'alarme), ou un ESP32 seul.
  `MODE_SIMULATION true` : les capteurs sont remplacés par un réservoir imaginaire, le relais n'est pas commandé.
- **Méthode :** jouer les scénarios : matin (le soleil monte), remplissage jusqu'à 90 %, flotteur haut,
  cuve basse vide, débit nul pendant le pompage, fuite simulée la nuit, redémarrage de l'ESP32. Touches du Moniteur série : `f` fuite, `r` rupture, `v` cuve vide, `b` vanne
  bouchée, `n` nuages, `o` robinet ouvert, `a` acquitter, `x` arrêt, `+` vitesse.
- **Critère de réussite :** chaque scénario donne l'état attendu de la machine à états ; jamais « pompage »
  affiché quand un flotteur est ouvert (le vrai relais se vérifie en E5).
- **Date :** ___ **Résultat :**
- **Conclusion :**

## E1 : capteur de niveau

- **Statut : à faire**
- **But :** précision du JSN-SR04T avec la correction de température.
- **Montage :** sonde dans sa bride au-dessus d'un seau ou du bidon haut ; règle graduée ; DS18B20 à côté.
- **Méthode :** 10 hauteurs d'eau différentes, 20 lectures chacune ; une série le matin (≈ 25 °C), une à
  midi (≥ 40 °C sous le couvercle).

| Hauteur réelle (cm) | Mesure sans correction (cm) | Mesure corrigée (cm) | Écart (cm) | Écart-type (cm) | T (°C) |
|---|---|---|---|---|---|
| | | | | | |

- **Critère de réussite :** écart ≤ ± 1 cm après correction, sur toute la plage ; aucune lecture aberrante
  après la médiane.
- **Conclusion :**

## E2 : étalonnage des débitmètres

- **Statut : à faire**
- **But :** trouver le facteur K (impulsions par litre) de chaque débitmètre.
- **Méthode :** faire passer 10 L mesurés au seau gradué (ou pesés : 1 kg ≈ 1 L), à 3 débits (≈ 3, 8 et
  15 L/min) ; noter les impulsions ; 3 répétitions.

| Débitmètre | Débit (L/min) | Volume réel (L) | Impulsions | K (imp/L) |
|---|---|---|---|---|
| n°1 | | | | |
| n°2 | | | | |

- **K retenu :** n°1 = ___ ; n°2 = ___ (≈ 450 attendu)
- **Critère de réussite :** après étalonnage, écart ≤ ± 5 % à chaque débit.
- **Conclusion :**

## E3 : mesure électrique

- **Statut : à faire**
- **But :** vérifier l'INA226 et la tension à vide du panneau.
- **Méthode :** comparer tension, courant et puissance de l'INA226 à un multimètre (courant en série sur
  le +), à 3 niveaux de soleil. Mesurer Voc le matin tôt et à midi.

| Heure | V INA226 | V multimètre | I INA226 | I multimètre | Écart (%) |
|---|---|---|---|---|---|
| | | | | | |

- **Voc maximale mesurée :** ___ V (doit rester < 24 V et < tension max de la pompe)
- **Critère de réussite :** écart ≤ ± 3 % ; Voc < 24 V.
- **Conclusion :**

## E4 : pompe sur panneau en couplage direct

- **Statut : à faire**
- **But :** courbe de fonctionnement réelle de la pompe et **litres pompés par kWh**.
- **Montage :** banc (HMT ≈ 2 m) puis démonstrateur (HMT ≈ 5 m). Mesurer la hauteur réelle au mètre.
- **Méthode :** une journée complète, mesures toutes les minutes (P, V, I, débit) ; noter l'heure de
  démarrage et d'arrêt, la météo (poussière, nuages).

| Grandeur | Banc | Démonstrateur | Estimation |
|---|---|---|---|
| HMT mesurée (m) | | | ≈ 2 / ≈ 5 |
| Puissance au démarrage (W) | | | — |
| Heure de démarrage / d'arrêt | | | ≈ 8 h / ≈ 16 h |
| Débit à pleine puissance (L/min) | | | ≈ 15 (à 5 m) |
| Puissance maximale (W) | | | ≈ 50 |
| Litres pompés dans la journée | | | — |
| kWh consommés par la pompe | | | 0,3-0,4 |
| **Litres par kWh** | | | ≈ 18 300 (à 5 m) |
| Rendement fil-à-eau η | | | 15-30 % |

- **Critère de réussite :** journée complète enregistrée sans trou ; courbe débit-puissance tracée ; litres/kWh
  calculés et comparés à l'estimation (expliquer l'écart).
- **Conclusion :**

## E5 : sécurités (débordement et marche à vide)

- **Statut : à faire**
- **But :** prouver que la pompe s'arrête toujours à temps.
- **Méthode :**
  1. Remplissage normal : arrêt logiciel à 90 % ?
  2. Seuil logiciel réglé volontairement trop haut (ou ESP32 **débranché** et relais forcé) : le flotteur
     haut coupe-t-il seul ?
  3. Flotteur bas soulevé puis abaissé à la main (pompe en marche) : arrêt ?
  4. Vanne de refoulement fermée (débit nul, pompe en marche) : arrêt logiciel ≤ 12 s ? (essai **court**)
  5. 10 démarrages/arrêts : l'anti-cycle de 10 min est-il respecté ?

| Test | Temps d'arrêt mesuré (s) | Débordement ? | Résultat |
|---|---|---|---|
| 1 | | | |
| 2 | | | |
| 3 | | | |
| 4 | | | |
| 5 | | | |

- **Critère de réussite :** tests 2 et 3 (flotteurs) : arrêt en < 2 s ; test 4 (débit nul) : arrêt après 10 s
  de débit nul, soit ≤ 12 s au total ; **zéro débordement** ; jamais de marche à sec de plus de 12 s.
- **Conclusion :**

## E6 : détection de fuite

- **Statut : à faire**
- **But :** vérifier les seuils de `calculs.md` (paragraphe 10 : alerte si plus de 4 L perdus).
- **Méthode :** créer des fuites **étalonnées** (petit robinet ou goutteur réglable sur le réservoir,
  débit vérifié à l'éprouvette et au chronomètre) de 1, 2 et 5 L/h, pompe arrêtée ; puis 72 h **sans**
  fuite pour compter les fausses alertes ; puis une fuite après le compteur ≥ 1 L/min la nuit.

| Fuite créée (L/h) | Fuite estimée par le système (L/h) | Délai de détection | Alerte reçue sur le téléphone ? |
|---|---|---|---|
| 5 | | | |
| 2 | | | |
| 1 | | | |
| Fuite après compteur | | | |

- **Fausses alertes en 72 h :** ___
- **Critère de réussite :** 5 L/h détectée en < 1 h ; 1 L/h détectée en une nuit ; moins d'une fausse
  alerte par semaine.
- **Conclusion :**

## E7 : page téléphone

- **Statut : à faire**
- **Méthode :** se connecter au Wi-Fi de l'ESP32 avec 2 téléphones ; vérifier l'affichage (niveau, litres,
  puissance, état, alarmes) ; mesurer le délai de mise à jour ; essayer une commande sans mot de passe et
  sans l'en-tête de la page.
- **Critère de réussite :** mise à jour ≤ 10 s ; valeurs identiques à l'écran OLED ; commandes refusées
  sans mot de passe.
- **Observations :**
- **Conclusion :**

## E8 : endurance

- **Statut : à faire**
- **Méthode :** 7 jours de fonctionnement automatique (puis 30 si possible), boucle fermée avec un débit de
  distribution réglé ; lire les bilans quotidiens.

| Jour | Litres pompés | kWh pompe | L/kWh | Heures de pompage | Marche à vide évitée (h) | Fuites / alarmes | Batterie le matin (V) |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |

- **Critère de réussite :** aucune panne ni redémarrage inexpliqué ; bilans quotidiens complets ; batterie
  jamais sous la coupure basse tension (autonomie de nuit suffisante).
- **Conclusion :**

## E9 : chaleur et surtensions

- **Statut : à faire**
- **Méthode :** température dans le boîtier (DS18B20 supplémentaire ou thermomètre) toutes les heures un
  jour chaud ; température de la batterie ; Voc au lever du soleil et à midi ; aspect de la TVS et des
  connecteurs après E8.
- **Mesures :** T boîtier max ___ °C ; T batterie max ___ °C ; Voc max ___ V
- **Critère de réussite :** boîtier ≤ 60 °C ; batterie ≤ 45 °C en charge ; Voc < tension max de la pompe.
- **Conclusion :**

## E10 : étalonnage du volume du réservoir

- **Statut : à faire**
- **Méthode :** réservoir vide, verser des seaux de 10 L mesurés ; après chaque seau, noter la hauteur
  donnée par le capteur (moyenne de 20 lectures).

| Volume versé (L) | Hauteur mesurée (cm) |
|---|---|
| 0 | |
| 10 | |
| … | |
| 200 | |

- **Critère de réussite :** table complète ; écart entre la table et un contrôle final ≤ 2 %.
- **Conclusion :**

---

Les résultats importants sont reportés dans le README (rubriques 12 et 16) et dans le tableau
« Récapitulatif estimé / mesuré » de `calculs.md`.
