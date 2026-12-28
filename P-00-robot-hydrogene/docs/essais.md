# Fiches d'essais du robot autonome à hydrogène vert (P-00)

Le dossier de présentation demande **un protocole de mesure écrit avant les essais** : chaque fiche
ci-dessous donne le but, le montage, la méthode et le **critère de réussite** avant que l'essai soit fait.
Les critères sont des propositions, à valider par les encadrants.

Pour chaque essai réalisé, remplir : date, personnes présentes (**fonction seulement**, pas de nom :
« encadrant », « étudiant »), conditions (température, vent, ensoleillement), mesures, photos dans
`docs/photos/`, conclusion. Si l'essai échoue : noter pourquoi et ce qui sera changé, puis le refaire.

**Aucun essai n'a encore été réalisé (11/12/2026, confirmé à la relecture du 19/12/2026).** Aucun
programme n'existe encore dans ce dossier : aucune compilation ni aucun test logiciel n'a été fait ou n'est
à faire pour l'instant (voir README, rubrique 10).

**Règle : aucun essai avec de l'hydrogène (H0 à H5, R5, R7, N4, N5) sans encadrant présent et sans la
procédure écrite validée (essai S0 réussi).**

## Tableau récapitulatif

| N° | Essai | Critère de réussite (résumé) | Année | Statut |
|---|---|---|---|---|
| S0 | Procédure de sécurité et détecteurs | Procédure signée ; alarmes et coupures fonctionnent | 1 | À faire |
| AU | Arrêt d'urgence (refait à chaque nouvelle phase) | Moteurs et H₂ coupés en < 0,5 s | 1-3 | À faire |
| M1 | Étalonnage des INA226 | Écart ≤ 2 % avec le multimètre | 1 | À faire |
| ST1 | Production solaire | ≥ 580 Wh/jour en moyenne sur 7 jours clairs | 1 | À faire |
| ST2 | Éolienne | Courbe puissance / vent ; délestage fonctionne | 1 | À faire |
| H1 | Kit pédagogique : courbes U-I et loi de Faraday | Débit mesuré = Faraday à ± 10 % | 1 | À faire |
| H0 | Étanchéité du circuit | Chute < 1 % en 1 h, aucune bulle, détecteur muet | 1 | À faire |
| H2 | Électrolyseur principal : débit et rendement | ≥ 20 NL/h ; ≤ 6 Wh/NL (≥ 50 % PCI) | 1 | À faire |
| H3 | Remplissage et pesée d'une cartouche | ≥ 90 % de la capacité nominale ; T et P dans les limites | 1 | À faire |
| H4 | Pile sur banc : polarisation et rendement | ≥ 40 % (PCI) à 28 W, y compris à ≥ 35 °C ambiant | 1 | À faire |
| H5 | Chaîne complète sur banc | Bilan complet, rendement mesuré, écart au calcul expliqué | 1 | À faire |
| B1 | Premier bras + main : saisir une cartouche | 10 prises sur 10, tenue 1 min | 1 | À faire |
| R1 | Base sur batterie : vitesse et énergie par mètre | 0,5 m/s ; Wh/m mesuré | 2 | À faire |
| R2 | Stabilité sur plan incliné | Aucun basculement à 10°, bras tendus + 0,5 kg | 2 | À faire |
| R3 | Freinage récupératif | Énergie mesurée ; bus ≤ 14,8 V | 2 | À faire |
| R4 | Pointes de courant des bras | Rail 6 V ≥ 5,0 V ; aucun redémarrage | 2 | À faire |
| R5 | Robot sur pile : autonomie | ≥ 2 h de mission sur hydrogène | 2 | À faire |
| R6 | Deux bras : transporter un objet | 9 sur 10, sans basculement | 2 | À faire |
| R7 | Premier plein (échange de cartouche) | 9 sur 10, aucune fuite, ≤ 5 min | 2 | À faire |
| N1 | Évitement d'obstacles | 20 sur 20 sans contact | 3 | À faire |
| N2 | Décision de retour | 10 sur 10 arrivées avec réserve ≥ 20 % | 3 | À faire |
| N3 | Accostage automatique | ± 2 cm, ± 3°, 9 sur 10 | 3 | À faire |
| N4 | Plein automatique | 9 sur 10, aucune fuite | 3 | À faire |
| N5 | Démonstration complète | 3 cycles mission → retour → plein enchaînés | 3 | À faire |
| V1 | Modules UWB seuls : gant et balises, à 1, 2, 5 et 10 m | Erreur, portée et cadence notées ; reporter l'erreur dans `gant.py` | 3 | À faire |
| V2 | Gestes : 50 « viens », 50 « stop », puis 1 h de gestes ordinaires | ≥ 95 % reconnus ; aucun appel involontaire | 3 | À faire |
| V3 | « Viens » en vrai, salle dégagée, puis avec obstacles, **encadrant près de l'arrêt d'urgence** | 9 sur 10, arrêt à 1 m ± 0,3 m, aucun contact | 3 | À faire |
| V4 | Gant éteint en route, main ouverte, personne qui s'approche | Arrêt en < 1,5 s à chaque fois | 3 | À faire |

---

## S0 : procédure de sécurité et détecteurs

- **But :** ne commencer l'hydrogène qu'avec une procédure écrite, validée, et des alarmes qui marchent.
- **Méthode :**
  1. Rédiger la procédure (README, rubrique 13) et la faire **signer par les encadrants**.
  2. Obtenir la réponse de l'université sur le lieu des essais hydrogène (question 2 du dossier de présentation).
  3. Tester le détecteur certifié avec son gaz d'essai (ou selon sa notice).
  4. Tester les MQ-8 après préchauffage : près d'une petite source d'hydrogène du kit pédagogique (sous
     surveillance), vérifier que l'ESP32 coupe l'électrovanne et l'électrolyseur.
- **Critère de réussite :** procédure signée ; lieu accordé ; détecteur certifié en alarme ; coupure
  automatique en < 2 s après l'alarme MQ-8.
- **Résultats :** date ___ ; lieu accordé : ___ ; temps de coupure : ___ s
- **Conclusion :**

## AU : arrêt d'urgence

- **But :** vérifier que l'arrêt d'urgence coupe tout ce qui est dangereux. À refaire **à chaque phase**
  (banc, station, robot, robot avec pile).
- **Méthode :** appuyer sur le bouton pendant que les moteurs tournent / l'électrolyseur produit ;
  chronométrer avec la vidéo du téléphone (30 images/s) ; vérifier que l'électrovanne H₂ se ferme.
- **Critère de réussite :** moteurs à l'arrêt, électrovannes fermées, électrolyseur coupé en **< 0,5 s** ;
  rien ne redémarre seul quand on relâche le bouton.
- **Mesures :** phase ___ ; temps ___ s ; redémarrage seul : oui / non
- **Conclusion :**

## M1 : étalonnage des INA226

- **Montage :** chaque INA226 avec son shunt, en série avec un multimètre (courant) ; un 2ᵉ multimètre en tension.
- **Méthode :** 5 points de courant (de 10 % à 100 % du calibre), en charge et (pour les voies
  bidirectionnelles) en décharge. Corriger le coefficient d'étalonnage dans le programme.
- **Critère de réussite :** écart ≤ 2 % en courant et ≤ 1 % en tension après correction.

| Voie | Calibre | Écart avant correction | Écart après correction |
|---|---|---|---|
| | | | |

## ST1 : production solaire

- **Méthode :** 7 jours d'enregistrement (1 mesure par minute) : puissance des panneaux, énergie
  chargée dans la batterie, température des panneaux, état de la poussière. Nettoyer le jour 4 et comparer.
- **Critère de réussite :** ≥ **580 Wh/jour** en moyenne sur les jours clairs (besoin calculé) ;
  comparer à l'estimation de ≈ 825 Wh/jour.
- **Mesures :** Wh/jour : J1 ___ J2 ___ J3 ___ J4 ___ J5 ___ J6 ___ J7 ___ ; gain après nettoyage : ___ %
- **Conclusion :**

## ST2 : éolienne de démonstration

- **Méthode :** enregistrer vent (anémomètre) et puissance pendant ≥ 7 jours ; tracer la puissance en
  fonction du vent ; comparer à ½ ρ S v³ Cp ; batterie pleine : vérifier que le délestage s'enclenche.
- **Critère de réussite :** courbe tracée ; Cp estimé ; délestage fonctionnel ; aucune vibration anormale.
- **Mesures :** énergie moyenne par jour : ___ Wh ; vent moyen : ___ m/s ; Cp estimé : ___
- **Conclusion :**

## H1 : kit pédagogique (courbes U-I, loi de Faraday)

- **Méthode :** électrolyseur du kit à 5 courants différents ; mesurer le volume de H₂ produit
  (gazomètre gradué du kit) en un temps donné ; comparer à n = I t / 2F. Courbe U-I de la petite pile.
- **Critère de réussite :** débit mesuré égal au calcul de Faraday à **± 10 %** ; courbes tracées.

| I (A) | U (V) | Temps (s) | Volume mesuré (mL) | Volume Faraday (mL) | Écart |
|---|---|---|---|---|---|
| | | | | | |

## H0 : étanchéité du circuit hydrogène

- **Méthode :** `fabrication.md` § 2.3 (azote, 1 h puis 24 h, produit de recherche de fuites), puis
  contrôle au détecteur certifié de chaque raccord une fois le circuit sous hydrogène.
- **Critère de réussite :** chute de pression corrigée de la température **< 1 % en 1 h** ; aucune bulle ;
  détecteur muet sur chaque raccord.
- **Mesures :** P début ___ bar à ___ °C ; P après 1 h ___ ; après 24 h ___ ; raccords qui fuient : ___
- **Conclusion :**

## H2 : électrolyseur principal (débit et rendement)

- **Montage :** INA226 sur l'alimentation de l'électrolyseur (tout le système : pompe, électronique) ;
  H₂ vers une cartouche pesée (ou débitmètre si disponible).
- **Méthode :** 1 h de production à puissance nominale ; énergie électrique E (Wh) ; masse de H₂ m (g)
  par pesée → volume V = m / 0,0899 (NL).
- **Calcul :** énergie spécifique = E / V (Wh/NL) ; rendement (PCI) = V × 3,00 / E.
- **Critère de réussite :** débit ≥ **20 NL/h** ; énergie ≤ **6 Wh/NL** (rendement ≥ 50 % PCI).
- **Mesures :** E = ___ Wh ; m = ___ g ; V = ___ NL ; ___ Wh/NL ; rendement ___ %
- **Conclusion :** (comparer à l'estimation de 5,5 Wh/NL et ≈ 55 %)

## H3 : remplissage et pesée d'une cartouche

- **Méthode :** `fabrication.md` § 2.4 ; relever toutes les 5 min : pression, température de la cartouche
  et du bain, énergie consommée.
- **Critère de réussite :** masse de H₂ stockée ≥ **90 %** de la capacité nominale (20 NL ≈ 1,8 g) ;
  température et pression toujours sous les maximums du fabricant ; aucune fuite.
- **Mesures :** masse vide ___ g ; masse pleine ___ g ; H₂ ___ g ; durée ___ min ; T max ___ °C
- **Conclusion :**

## H4 : pile à combustible sur banc

- **Méthode :** charge électronique en courant constant, par paliers de 1 A ; à chaque palier (2 min) :
  U, I, débit de H₂ (perte de masse de la cartouche sur 10 min aux paliers principaux), température de
  l'air. Refaire un palier à 28 W par la journée la plus chaude possible (≥ 35 °C).
- **Calcul :** rendement (PCI) = P_électrique / (débit H₂ [NL/s] × 10 790 J/NL).
- **Critère de réussite :** courbe de polarisation tracée ; rendement ≥ **40 %** à 28 W ; fonctionnement
  stable 30 min à ≥ 35 °C (sinon : noter la puissance maximale tenue).

| I (A) | U (V) | P (W) | Débit H₂ (NL/h) | Rendement | T air (°C) |
|---|---|---|---|---|---|
| | | | | | |

## H5 : chaîne complète sur banc

- **Méthode :** journée complète : électricité de la batterie de la station vers l'électrolyseur
  (E₁), H₂ stocké pesé, H₂ consommé par la pile (pesée), électricité sortie de la pile et du DC-DC (E₂).
- **Critère de réussite :** toutes les énergies mesurées ; bilan qui « ferme » (pertes identifiées) à
  ± 10 % ; rendement E₂ / E₁ calculé et comparé à l'estimation de **≈ 22 %**, écart expliqué.
- **Mesures :** E₁ ___ Wh ; H₂ stocké ___ g ; H₂ consommé ___ g ; E₂ ___ Wh ; rendement ___ %
- **Conclusion :**

## B1 : premier bras + main, saisir une cartouche

- **Pré-requis :** essais E1 à E5 du projet E-02 réussis.
- **Méthode :** cartouche **vide ou factice de même masse**, munie de sa poignée ; 10 prises, lever,
  tenir 1 min, reposer.
- **Critère de réussite :** 10 sur 10 ; aucun servo qui chauffe anormalement.
- **Conclusion :**

## R1 : base sur batterie (vitesse et énergie par mètre)

- **Méthode :** téléopération en ligne droite sur 20 m, aller-retour, à 0,3 et 0,5 m/s ; énergie de
  traction (INA226 des variateurs) et énergie totale.
- **Critère de réussite :** 0,5 m/s atteint ; énergie de traction e_m (Wh/m) mesurée sur sol plat et en
  pente, reportée dans `calculs.md` § 10.
- **Mesures :** e_m plat ___ Wh/m ; e_m pente ___ Wh/m ; puissance totale moyenne ___ W
- **Conclusion :**

## R2 : stabilité sur plan incliné

- **Méthode :** plan incliné réglable (planche + cales), robot à l'arrêt puis freinage, de face, de dos
  et de côté ; bras tendus en avant avec 0,5 kg ; sangle de retenue lâche pour éviter la chute réelle.
- **Critère de réussite :** aucune roue ne décolle à **10°** dans toutes les positions.
- **Mesures :** angle où une roue décolle : face ___° dos ___° côté ___°
- **Conclusion :**

## R3 : freinage récupératif

- **Méthode :** accélération à 0,5 m/s puis freinage par le variateur ; descente d'une rampe de hauteur
  connue ; INA226 bidirectionnel : intégrer l'énergie qui revient au bus ; surveiller la tension du bus.
- **Critère de réussite :** énergie récupérée mesurée et comparée au calcul (2,5 J par freinage à
  0,5 m/s ; ≈ 50 % de m g h en descente) ; tension du bus **≤ 14,8 V** (hacheur de freinage).
- **Mesures :** énergie par freinage ___ J ; par descente ___ J ; tension max du bus ___ V
- **Conclusion :**

## R4 : pointes de courant des bras

- **Méthode :** oscilloscope sur le rail 6 V ; mouvements brusques des deux bras ensemble, puis main
  qui serre un objet rigide ; avec et sans banc de supercondensateurs.
- **Critère de réussite :** rail **≥ 5,0 V** en permanence avec les supercondensateurs ; aucun redémarrage
  d'ESP32 ; abaisseur qui ne se met pas en sécurité.
- **Mesures :** tension mini sans supercondensateurs ___ V ; avec ___ V ; pointe de courant ___ A
- **Conclusion :**

## R5 : robot alimenté par la pile (autonomie)

- **Méthode :** circuit de mission défini (parcours en boucle + 1 saisie toutes les 5 min) ; 4 cartouches
  pesées ; rouler jusqu'à ce que la gestion d'énergie demande le retour ; peser les cartouches.
- **Critère de réussite :** **≥ 2 h** de mission sur hydrogène ; batterie tampon jamais sous 20 % ;
  température des cartouches ≤ 50 °C.
- **Mesures :** durée ___ h ; H₂ consommé ___ g ; distance ___ m ; Wh/km ___ ; consommation moyenne ___ W
- **Conclusion :** (comparer à ≈ 25 W et ≈ 20 NL/h)

## R6 : deux bras, transporter un objet

- **Méthode :** saisir un objet de 0,5 kg avec les deux mains, rouler 10 m, le déposer dans une zone de
  20 × 20 cm.
- **Critère de réussite :** 9 réussites sur 10, aucun basculement, objet jamais lâché en route.

## R7 : premier plein (échange de cartouche)

- **Méthode, en 3 étapes :** (a) téléopéré avec cartouches **factices** ; (b) semi-automatique avec
  factices ; (c) avec de vraies cartouches, encadrant présent, détecteur certifié à côté.
- **Critère de réussite :** 9 échanges réussis sur 10 ; aucune fuite détectée après chaque échange ;
  durée **≤ 5 min** ; aucune cartouche tombée.
- **Conclusion :**

## N1 : évitement d'obstacles

- **Méthode :** 20 passages avec obstacles fixes (cartons, chaise) et 5 obstacles « surprise » (personne
  qui passe, à vitesse de marche lente) ; vitesse max 0,5 m/s.
- **Critère de réussite :** 20 sur 20 sans contact ; arrêt ou contournement avec une distance ≥ 0,3 m.

## N2 : décision de retour

- **Méthode :** missions à différentes distances de la station ; on réduit volontairement l'énergie
  disponible (cartouches partiellement vides) pour provoquer la décision.
- **Critère de réussite :** 10 sur 10 retours **avant** la panne, avec une réserve ≥ 20 % de la batterie
  tampon à l'arrivée.

## N3 : accostage automatique

- **Méthode :** départ à 2 m de la station, angles et décalages différents ; mesurer la position finale
  (règle et rapporteur sur repères au sol).
- **Critère de réussite :** **9 sur 10** accostages réussis en ≤ 3 tentatives ; position ± 2 cm,
  angle ± 3° ; contacts de charge alignés.

## N4 : plein automatique

- **Méthode :** comme R7 (c) mais sans intervention humaine, après un accostage automatique.
- **Critère de réussite :** 9 sur 10 ; aucune fuite ; durée ≤ 5 min.

## N5 : démonstration complète

- **Méthode :** mission → détection du besoin d'énergie → retour → accostage → plein → nouvelle
  mission, 3 fois de suite, devant les encadrants. Enregistrer toutes les énergies.
- **Critère de réussite :** 3 cycles enchaînés sans intervention ; rapport chiffré du kWh solaire au
  kilomètre parcouru.
