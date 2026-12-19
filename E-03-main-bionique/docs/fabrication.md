# Fabrication (E-03)

Rien n'est encore fabriqué (19/12/2026). Ce fichier donne l'ordre des étapes et les réglages de départ ;
les noter et les corriger au fur et à mesure (avec photos dans `docs/photos/`). L'imprimante 3D du fablab
et ses réglages réels sont **à compléter**.

Ordre général (chaque étape se termine par un essai, voir README rubrique 11) :

1. Canal EMG fait maison sur plaque à pastilles → essai E0 (fantôme, sans personne).
2. Boîtier du brassard et câblage des capteurs → essai E1 (sécurité) puis E2.
3. Impression et montage d'**un** doigt → essai partiel de E4.
4. Main complète, avant-bras et support → E4, E5.
5. Électronique de la main (PCA9685, INA219, FSR, arrêt d'urgence) → E4 à E7.
6. Cylindre dynamométrique → E5.

---

## 1. Canal EMG fait maison (plaque à pastilles)

Schéma et valeurs : `calculs.md` §2. Tout se fait **hors tension**, et le canal n'est essayé que sur le
**fantôme** (E0) avant d'être posé sur un bras.

1. Souder les **supports** de l'AD623 (DIP-8) et du MCP6004 (DIP-14), pas les circuits eux-mêmes (on les
   met à la fin : ils craignent la chaleur et l'électricité statique).
2. Souder le régulateur MCP1700-3302 avec ses deux condensateurs de 1 µF (entrée 5 V de la batterie
   externe, sortie 3,3 V). Vérifier au multimètre : 3,3 V ± 0,1 V à vide.
3. Pont V_ref (15 kΩ / 10 kΩ + 10 µF) et suiveur (ampli A du MCP6004). Vérifier : ≈ 1,32 V.
4. Résistances de 220 kΩ en série sur les **trois** entrées (électrode +, électrode −, référence), au plus
   près du connecteur jack.
5. R_G = 24,9 kΩ entre les broches 1 et 8 de l'AD623 ; broche 5 (REF) sur V_ref.
6. Passe-haut (ampli B) : 2 × 100 nF film, 56 kΩ vers la sortie, 110 kΩ vers V_ref.
7. Gain (ampli C) : 1 kΩ vers V_ref, 10 kΩ + ajustable 200 kΩ en contre-réaction. Régler l'ajustable au
   **milieu** pour commencer.
8. Passe-bas (ampli D) : 2 × 24 kΩ, 22 nF vers la sortie, 10 nF vers V_ref.
9. Condensateurs de découplage de 100 nF au plus près des broches d'alimentation de chaque circuit.
10. Sortie vers l'ESP32 du brassard (GPIO 32, ADC1) par une résistance de 1 kΩ.
11. Contrôle avant de mettre les circuits : continuité de chaque liaison au multimètre, **pas de court-circuit
    entre 3,3 V et masse**. Puis insérer les circuits (encoche dans le bon sens).

Conseils : fils courts, plan de masse en étoile vers V_ref, câble d'électrodes **blindé** avec le blindage
relié à V_ref côté carte seulement.

## 2. Brassard

- **Boîtier** imprimé en PETG (≈ 90 × 60 × 30 mm, à dessiner) : ESP32, canal fait maison, LED, bouton ;
  passages pour le câble USB de la batterie et les câbles des capteurs. Fentes pour la bande à scratch.
- La batterie externe se porte dans une poche ou sur la bande du haut du bras, **pas** collée à la peau
  (chaleur).
- Les capteurs MyoWare se clipsent directement sur les électrodes. Fixer chaque câble à la bande élastique
  (boucle anti-arrachement) : un câble qui bouge crée des artefacts.

### Pose des électrodes (protocole, à suivre à chaque essai)

Recommandations SENIAM (projet européen sur l'EMG de surface) adaptées à l'avant-bras :

1. Vérifier que la peau n'est ni blessée ni irritée. Sinon, pas d'essai sur ce bras.
2. Nettoyer la peau à l'alcool, laisser **sécher** (30 s). Si besoin, raser la zone (rasoir personnel).
3. Repérer le muscle : demander une contraction et palper.
   - Canal 1 : fléchisseurs des doigts, face intérieure, au tiers supérieur de l'avant-bras (côté coude).
   - Canal 2 : extenseur commun des doigts, face extérieure, au tiers supérieur.
   - Canal 3 (fait maison) : position à choisir en E3 (fléchisseur radial du carpe ou muscles du côté du
     pouce), celle qui distingue le mieux la pince et le pointer.
4. Deux électrodes par canal, **alignées avec les fibres du muscle**, centres espacés de ≈ 20 mm.
5. Électrode de référence sur une zone osseuse : la pointe du coude (olécrane), du même bras.
6. Marquer la position au feutre (photo) pour la retrouver aux séances suivantes : la reconnaissance des
   gestes dépend beaucoup de la position exacte.
7. Attendre ≈ 2-5 min que le gel se stabilise avant la calibration.
8. Après l'essai : retirer doucement, nettoyer la peau à l'eau, jeter les électrodes (usage unique).

**Toutes les électrodes sur le même avant-bras** : jamais de courant possible d'un bras à l'autre à travers
la poitrine.

## 3. Main et avant-bras (impression 3D)

### Choix du modèle

Base prévue : la **main InMoov** (Gaël Langevin, licence CC BY-NC), déjà retenue par le projet E-02 :
documentation abondante, mêmes pièces de rechange, même logique de tendons. La licence interdit l'usage
commercial : pour une production locale à vendre, il faudra un dessin propre (amélioration future).
Autres modèles ouverts étudiés : README rubrique 5.

### Réglages de départ

| Réglage | PETG (structure) | TPU 95A (embouts, paume) |
|---|---|---|
| Buse | 235-245 °C | 220-230 °C |
| Plateau | 75-85 °C (colle ou adhésif si besoin) | 40-60 °C |
| Ventilation | 30-50 % | 0-30 % |
| Hauteur de couche | 0,2 mm (0,12-0,16 mm pour les doigts) | 0,2 mm |
| Parois | 3-4 | 2-3 |
| Remplissage | 30-40 % gyroïde (doigts : 50 %) | 20-30 % (souplesse) |
| Vitesse | 40-60 mm/s | 15-25 mm/s, rétraction faible ou nulle |
| Supports | Seulement où nécessaire (paume, avant-bras) | Éviter |

Le PETG absorbe l'humidité de l'air (fils, bulles, surface rugueuse) : garder la bobine dans un sac fermé
avec un sachet déshydratant, et la sécher (≈ 65 °C pendant 4 h) si elle a pris l'humidité.

### Étapes

1. **Pièce d'essai** : imprimer un cube et une charnière d'essai pour régler les jeux (l'axe de Ø 3 mm doit
   tourner sans jeu ni point dur). Noter le jeu retenu.
2. **Un seul doigt** (l'index) : imprimer, ébavurer les canaux des tendons au foret de Ø 1,5-2 mm, monter
   les axes, passer le fil. Vérifier à la main que le doigt se plie et revient sans accrocher.
3. Brancher un servo (programme d'essai au clavier) et vérifier la course réelle : comparer à
   l'estimation ≈ 160° de rotation pour ≈ 28 mm de tendon (`calculs.md` §6.1).
4. Si l'index fonctionne : imprimer les 4 autres doigts, la paume, le pouce et l'avant-bras.
5. Monter les **5 servos** dans l'avant-bras, poulies de rayon ≈ 10 mm.
6. Passer les tendons : nœud au bout du doigt (nœud de pêcheur + goutte de colle), enroulement sur la poulie,
   tension réglée **servo au centre (90°) et doigt à moitié plié** pour garder de la course des deux côtés.
7. Retour des doigts : élastique sur le dessus du doigt (ou 2ᵉ fil, méthode InMoov, recommandée par E-02 :
   le servo ne force plus au repos).
8. Embouts en **TPU** collés sur les dernières phalanges ; logement des FSR sous les embouts du pouce et de
   l'index (le FSR doit être pressé à plat, sans plier sa partie active).
9. Fixer l'avant-bras sur le **support de table** (la main n'est pas portée par l'utilisateur dans ce projet).
10. Peser la main + l'avant-bras (objectif ≤ 800 g, `calculs.md` §6.7).

## 4. Électronique de la main

Câblage détaillé : README rubrique 8.

1. Bloc 6 V → adaptateur jack → **fusible 5 A** → **arrêt d'urgence** (NF) → INA219 (côté IN+ / IN−) →
   bornier V+ du PCA9685. Masse du bloc → bornier GND du PCA9685 → GND de l'ESP32 de la main.
2. Condensateur 1 000 µF / 16 V sur le bornier du PCA9685 (respecter la polarité).
3. Remplacer le shunt 0,1 Ω de l'INA219 par un 0,01 Ω 1 W (dessouder, ressouder ; vérifier au multimètre).
4. Bus I²C (SDA 21, SCL 22) : PCA9685 + INA219 (adresses différentes : 0x40 et 0x41 si le cavalier A0 de
   l'INA219 est fermé — vérifier avec un programme de scan I²C, car le PCA9685 utilise aussi 0x40 par
   défaut).
5. FSR : chaque FSR en pont avec 10 kΩ entre 3,3 V et masse, point milieu sur l'ADC1 (GPIO 34 et 35).
6. Premier essai **sans** les tendons accrochés : chaque servo doit aller à 90°, puis aux positions de
   calibration (essai E4).

## 5. Cylindre dynamométrique

1. Dessiner deux demi-coques formant un cylindre de Ø 50 mm × 100 mm, PETG 100 % de remplissage près des
   fixations.
2. Visser la cellule de charge en barre entre les deux demi-coques (une extrémité sur chaque coque,
   **flèche** de la cellule dans le sens de l'effort), avec un petit jeu entre les coques pour qu'elles ne se
   touchent pas.
3. HX711 relié à l'ESP32 de la main (2 broches libres, par exemple GPIO 16 = DT et GPIO 17 = SCK, alimenté
   en 3,3 V) ou à une carte Arduino prêtée par le fablab (à compléter) ; le cylindre n'est **jamais** relié
   au brassard.
4. Étalonner (`calculs.md` §8) : poser le cylindre debout, masses connues sur la coque du dessus, noter la
   lecture ; tracer F = f(lecture), vérifier que c'est une droite.
5. Imprimer un repère sur le cylindre : on le place toujours au même endroit dans la main.
