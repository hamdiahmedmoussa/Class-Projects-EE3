# Fiches d'essais (E-07)

Le protocole est **écrit avant les essais**. Remplir une fiche par essai : date, heure, température
ambiante, montage, mesures, ce qui a marché, ce qui n'a pas marché. Ajouter une photo ou une vidéo dans
`docs/photos/` et le fichier CSV du journal quand il existe. **Aucun essai n'a encore été fait**
(19/12/2026).

Règles pour tous les essais :

- **Essais E3 à E8 (disque en rotation) : encadrant présent** (Dr Fathi Farah Fadoul ou Mme Hamda Abdi
  Atteyeh, ou personne désignée), carter fermé, lunettes, personne dans le plan du disque. Liste de
  contrôle du README (rubrique 13) cochée avant de commencer.
- Ne jamais lever la limite de vitesse du programme avant que l'essai précédent soit réussi et que
  l'encadrant ait donné son accord (noté dans la fiche).
- Toujours noter la **température ambiante** (les pertes et la graisse des roulements en dépendent).
- Les trois mesures promises par le dossier : **énergie stockée**, **perte de vitesse par heure**,
  **durée d'alimentation pendant une coupure**.
- Une valeur mesurée qui s'écarte de plus de 30 % de l'estimation (`calculs.md`) : chercher pourquoi avant
  de passer à l'essai suivant.

---

## S0 : simulation Wokwi du programme

- **But :** vérifier la logique du programme avant d'avoir le matériel.
- **Montage :** une carte ESP32 seule, `MODE_SIMULATION true` : le volant, les tensions et le tachymètre sont simulés.
- **Méthode :** Moniteur série : `a`, `+`, `d`, `c`, `x`, `j`. Les défauts qu'on ne peut pas provoquer au clavier (survitesse, capteur
  de vitesse, bouton) sont vérifiés par `tests/test_volant.cpp`, puis en vrai à l'essai E1.
- **Critère de réussite :** toutes les réactions conformes.

| Scénario | Réaction attendue | Réaction obtenue | OK ? |
|---|---|---|---|
| Mise sous tension | État `ARRET`, frein serré (DEL K1 éteinte), consigne 0 | | |
| Commande `a` puis `d` | Frein desserré, rampe douce vers la consigne | | |
| Vitesse simulée > limite + 5 % | `FREINAGE`, raison « survitesse », réarmement bloqué | | |
| Tension alimentation < 20 V | `COUPURE` en < 10 ms, consigne 0, frein **desserré**, horodatage | | |
| Retour de la tension | Retour en `MAINTIEN` ou `ARRET` selon le réglage | | |
| Consigne > 20 % et aucune impulsion pendant 2 s | Arrêt, raison « capteur de vitesse » | | |
| Bouton d'arrêt | Consigne 0, frein serré, raison affichée | | |
| Commande `x` | Arrêt immédiat | | |
| Ligne CSV | Toutes les colonnes présentes, 1 ligne/s (10 en coupure) | | |

- **Conclusion :**

---

## E0 : contrôle du disque

- **But :** connaître la vraie masse et la vraie inertie ; vérifier la qualité de l'usinage.
- **Montage :** disque seul, balance, pied à coulisse, loupe.
- **Méthode :** peser ; mesurer le diamètre (3 mesures à 60°), l'épaisseur (4 points), l'alésage ;
  inspecter le bord et l'alésage (fissures, criques, bavures).
- **Critère de réussite :** masse 4,9 kg ± 3 % ; épaisseur constante à 0,05 mm ; alésage Ø 20 H7 (l'arbre
  entre sans jeu visible) ; aucune fissure.

| Mesure | Attendu | Mesuré |
|---|---|---|
| Masse | ≈ 4,93 kg | |
| Diamètre (3 mesures) | 200,0 mm | |
| Épaisseur (4 points) | 20,0 mm | |
| Alésage | 20 H7 | |
| J calculé = ½ m R² | ≈ 0,0247 kg·m² | |
| Inspection visuelle | Aucun défaut | |

- **Conclusion :**

---

## E1 : électronique et moteur seul (sans disque)

- **But :** valider la commande, le frein, l'arrêt d'urgence, la sortie 12 V et mesurer `K_e`.
- **Montage :** moteur fixé sur son support, **sans accouplement**, sur la table ; électronique complète ;
  limite logicielle 1 000 tr/min ; tachymètre laser sur une marque collée sur l'axe ; oscilloscope.
- **Méthode :**
  1. Sortie 12 V à vide, puis avec la lampe 5 W et la résistance 15 Ω : tension mesurée.
  2. Commande : rampe à 500 puis 1 000 tr/min ; comparer TCRT5000 (ou signal Hall) et tachymètre.
  3. `K_e` : moteur à 1 000 tr/min, couper la commande (roue libre) et mesurer à l'oscilloscope la
     tension crête entre deux phases au même instant que la vitesse ; `K_e ≈ U_crête / ω`.
  4. Arrêt d'urgence : chronométrer (oscilloscope) le temps entre l'appui et la coupure de EN.
  5. Frein : vérifier que K1 se ferme quand on débranche l'USB de l'ESP32. **Vérifier aussi que le moteur reste arrêté** (à faire en
     premier, moteur posé et rien sur l'axe) : c'est le rôle des 1 kΩ sur GPIO 25 et 26.
  6. Coupure : ouvrir S1, vérifier que le programme passe en `COUPURE`.
- **Critère de réussite :** 12 V ± 2 % dans les trois cas ; écart des vitesses < 2 % ; `K_e` ≈ 0,050 V·s/rad
  ± 15 % ; EN coupé en < 100 ms ; frein serré sans ESP32 ; coupure détectée.

| Mesure | Attendu | Mesuré |
|---|---|---|
| Sortie 12 V à vide / 5 W / 9,6 W | 12,0 V | |
| Vitesse TCRT5000 / tachymètre à 1 000 tr/min | écart < 2 % | |
| `K_e` | ≈ 0,050 V·s/rad | |
| Temps de coupure de EN | < 100 ms | |
| Frein sans ESP32 | Serré | |
| Moteur sans ESP32 (USB débranché, 24 V présent) | Arrêté | |
| Détection de la coupure | < 10 ms | |

- **Conclusion :**

---

## E2 : équilibrage statique

- **But :** réduire le balourd avant toute rotation (méthode : `fabrication.md`, étape 3).
- **Montage :** disque monté sur l'arbre, posé sur deux règles horizontales.
- **Méthode :** repérer le point lourd (5 lâchers) ; trouver la masse de correction ; percer ; revérifier.
- **Critère de réussite :** le disque reste immobile dans 8 positions à 45° ; balourd ≤ 1 g à 90 mm.

| Mesure | Valeur |
|---|---|
| Masse de correction trouvée (à 90 mm) | |
| Trou(s) percé(s) : diamètre, profondeur, position | |
| Balourd restant estimé | |

- **Conclusion :**

---

## E3 : rotation lente sous carter (≤ 1 500 tr/min)

- **But :** vérifier le comportement mécanique avant de monter en vitesse ; fixer le seuil de vibrations.
- **Montage :** banc complet, carter fermé ; limite logicielle 1 500 tr/min ; encadrant présent.
- **Méthode :** paliers de 250 tr/min (250, 500… 1 500), 2 min chacun ; noter vibrations, températures,
  bruit ; à 1 000 et 1 500 tr/min, essai du frein (commande `f`) avec chronométrage.
- **Critère de réussite :** vibrations faibles et sans pic de résonance ; roulements < 45 °C ; aucun bruit
  anormal ; frein conforme au calcul (± 30 %) ; faux-rond inchangé après l'essai.

| Vitesse (tr/min) | Vibrations (g eff.) | T roul. bas (°C) | T roul. haut (°C) | T moteur (°C) | Courant bus (A) | Remarques |
|---|---|---|---|---|---|---|
| 250 | | | | | | |
| 500 | | | | | | |
| 750 | | | | | | |
| 1 000 | | | | | | |
| 1 250 | | | | | | |
| 1 500 | | | | | | |

- Temps de freinage 1 500 → 150 tr/min : 
- Seuil de vibrations retenu : 
- Accord de l'encadrant pour passer à 3 000 tr/min (date) : 
- **Conclusion :**

---

## E4 : montée à 3 000 tr/min et arrêts de sécurité

- **But :** atteindre la vitesse de service en sécurité ; mesurer le temps de charge et l'efficacité des arrêts.
- **Montage :** limite logicielle 3 000 tr/min ; encadrant présent ; personne dans le plan du disque.
- **Méthode :**
  1. Paliers 1 750, 2 000, 2 500, 3 000 tr/min, 2 min chacun (même tableau que E3).
  2. Charge complète 0 → 3 000 tr/min : temps, courant maximal, énergie prise (Wh de l'INA226).
  3. 10 min à 3 000 tr/min : températures (roulements, moteur, diodes).
  4. Arrêt d'urgence depuis 3 000 tr/min : temps jusqu'à 300 tr/min ; température de la résistance.
  5. Arrêt par survitesse simulée (limite abaissée temporairement à 2 800 dans le programme).
- **Critère de réussite :** charge ≤ 2 min avec I ≤ 5 A ; roulements < 60 °C, moteur < 70 °C, résistance
  < 120 °C ; 3 000 → 300 tr/min en ≤ 90 s ; arrêt automatique fonctionnel.

| Mesure | Attendu | Mesuré |
|---|---|---|
| Temps de charge 0 → 3 000 tr/min | ≤ 2 min (≈ 90 s) | |
| Courant maximal | ≤ 5 A | |
| Énergie prise au réseau pour la charge | ≈ 1,9 kJ ≈ 0,53 Wh | |
| Puissance de maintien à 3 000 tr/min | ≈ 9,4 W | |
| Températures après 10 min | < seuils | |
| Freinage d'urgence 3 000 → 300 tr/min | ≤ 90 s (≈ 62 s) | |
| Arrêt sur survitesse simulée | Oui | |

- **Conclusion :**

---

## E5 : pertes (courbe de ralentissement)

- **But :** mesurer la « perte de vitesse par heure » promise par le dossier et séparer les pertes.
- **Montage :** ESP32 alimenté par l'ordinateur portable sur batterie ; à 3 000 tr/min, consigne 0 puis
  **S2 ouvert** (le contrôleur ne débite plus dans le bus) ; frein desserré ; enregistrement de la vitesse
  chaque seconde jusqu'à l'arrêt. Remarque : le pont redresseur reste relié au bus par D2 ; tant que
  l'alimentation est présente (bus à 24 V, au-dessus de la force électromotrice), aucun courant n'en sort,
  donc **laisser S1 fermé** pendant cet essai.
- **Méthode :**
  1. Courbe A : moteur accouplé, roue libre (3 fois).
  2. Pertes du moteur seul : on ne peut pas lancer le disque moteur désaccouplé. On mesure donc, en
     complément de E1, la **puissance absorbée par le moteur seul** (sans disque, sans accouplement) à
     1 000, 2 000 et 3 000 tr/min (limite levée pour ce seul essai, moteur nu, sous l'œil de
     l'encadrant) ; en retirant les pertes cuivre (`R × I²`, R mesurée à l'ohmmètre), on obtient les
     pertes fer et frottements du moteur. Pertes du disque et des paliers = pertes totales (courbe A)
     − pertes du moteur.
  3. Calculer `C_pertes = − J dω/dt` sur des fenêtres de 5 s, puis `P = C × ω`.
- **Critère de réussite :** 3 courbes A répétables (temps d'arrêt à ± 10 %) ; pertes calculées à 3 000,
  2 000 et 1 000 tr/min.

| Mesure | Estimation | Mesuré (moyenne des 3 essais) |
|---|---|---|
| Temps 3 000 → 2 120 tr/min (moitié de l'énergie) | ≈ 100 s | |
| Temps jusqu'à l'arrêt | ≈ 6 min | |
| Perte de vitesse la 1ʳᵉ minute | à mesurer (%/min) | |
| Perte ramenée à l'heure | 100 % | |
| Pertes à 3 000 / 2 000 / 1 000 tr/min | ≈ 7,5 W / ≈ 4,5 W / ≈ 2 W | |

- **Conclusion :**

---

## E6 : énergie stockée et rendement

- **But :** vérifier `E = ½ J ω²` par une mesure électrique.
- **Montage :** à 3 000 tr/min, consigne 0, S1 ouvert ; décharge dans la **résistance de freinage** seule
  (commande `f`) ; mesure de la tension du nœud G et du courant (pince DC ou shunt) à 10 mesures/s.
- **Méthode :** énergie électrique `E_él = ∫ U I dt` jusqu'à l'arrêt ; énergie totale
  `E_mes = E_él + pertes mécaniques pendant la décharge` (pertes tirées de E5) + pertes dans les diodes
  et le bobinage (estimées) ; comparer à ½ J ω².
- **Critère de réussite :** `E_mes` = ½ J ω² ± 20 %.

| Mesure | Estimation | Mesuré |
|---|---|---|
| ½ J ω² à 3 000 tr/min (J de E0) | ≈ 1 217 J | |
| Énergie électrique dans la résistance | ≈ 880 J | |
| Pertes mécaniques pendant la décharge (de E5) | ≈ 160 J | |
| Pertes diodes du pont (+ bobinage, non compté) | ≈ 180 J | |
| Écart | ≤ 20 % | |
| Rendement aller-retour (énergie électrique rendue / énergie prise en E4) | ≈ 45 % (résistance, sans convertisseur) | |

- **Conclusion :**

---

## E7 : coupure simulée

- **But :** mesurer la durée d'alimentation pendant une coupure et le temps de réponse (mesure promise).
- **Montage :** ESP32 sur l'ordinateur portable ; charge 12 V branchée ; oscilloscope voie 1 sur la
  tension avant D1 (déclenchement sur front descendant), voie 2 sur la sortie 12 V ; volant à 3 000 tr/min
  en `MAINTIEN`.
- **Méthode :** ouvrir **S1** ; enregistrer jusqu'à ce que la sortie 12 V passe sous 11,4 V. Essai
  « témoin » : même manœuvre **disque à l'arrêt** (seuls les condensateurs du bus). 3 essais par charge.
- **Critère de réussite :** ≥ 45 s à 5 W ; ≥ 30 s à 10 W ; creux < 0,6 V ; retour stable en < 10 ms.

| Charge utile | Témoin (disque arrêté) | Durée essai 1 | Durée essai 2 | Durée essai 3 | Creux de tension | Vitesse à la fin | Énergie rendue (Wh INA219) |
|---|---|---|---|---|---|---|---|
| 5 W (lampe) | quelques ms (estimation) | | | | | | |
| ≈ 10 W (résistance 15 Ω) | quelques ms | | | | | | |

- Capture d'écran de l'oscilloscope : `docs/photos/E7-coupure-5W.png`
- **Conclusion :**

---

## E8 : comparaison avec la batterie

- **But :** comparer sur le même banc le volant et une batterie (ce que le dossier promet) : énergie
  stockée, pertes par heure, temps de réponse.
- **Montage :** disque **arrêté**, S2 ouvert ; batterie 4S chargée (16,8 V, hors du banc, dans le sac
  ignifugé) branchée par F3, S3 et D3 ; même convertisseur, même charge, même oscilloscope.
- **Méthode :**
  1. **Temps de réponse :** ouvrir S1 avec la charge 5 W puis 10 W ; mesurer le creux comme en E7.
  2. **Énergie :** décharge à 10 W pendant 10 min, énergie rendue (INA219) ; énergie totale = capacité
     indiquée × tension moyenne (ou décharge complète jusqu'à la coupure du BMS si le temps le permet,
     sous surveillance).
  3. **Pertes par heure :** batterie chargée, débranchée, tension au repos notée chaque jour pendant 7 jours
     (à ≈ 25-30 °C, à l'ombre) ; convertir la baisse de tension en % de charge (courbe tension / charge
     des cellules).
- **Critère de réussite :** les trois grandeurs mesurées pour les deux systèmes et rassemblées dans le
  tableau final.

| Grandeur | Volant (E5, E6, E7) | Batterie (E8) |
|---|---|---|
| Énergie stockée | | |
| Énergie par kg | | |
| Perte par heure | | |
| Creux de tension à la coupure (5 W / 10 W) | | |
| Durée de maintien à 10 W | | |
| Rendement aller-retour | | |

- **Conclusion :**
