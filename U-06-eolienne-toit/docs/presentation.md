# U-06 en clair : l'éolienne de toit

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Un panneau solaire s'arrête au coucher du soleil, juste quand on allume les lampes et le ventilateur. Il faut alors une grosse batterie, chère et fragile à la
chaleur. Le vent, lui, souffle aussi la nuit.

Mais **personne ne sait combien de vent passe sur un toit de Djibouti-ville**. Les cartes donnent le vent en terrain dégagé, pas entre les immeubles.

## L'idée

1. **Mesurer d'abord** le vent sur un toit de l'université, pendant au moins trois mois.
2. **Fabriquer** une petite éolienne verticale, d'un mètre sur un mètre, qui accepte le vent de tous les côtés.
3. **La rendre sûre :** par vent violent, elle se freine toute seule, même si son ordinateur est en panne.
4. **Dire la vérité** sur ce qu'elle produit, surtout la nuit.

## Une journée avec l'éolienne

| Moment | Ce qui se passe |
|---|---|
| Matin, vent faible | Elle tourne au ralenti, le panneau solaire travaille |
| Après-midi, 8 m/s | Environ 25 W, assez pour plusieurs lampes LED |
| Le soir | Le panneau s'arrête, l'éolienne continue de remplir la batterie |
| Rafale à plus de 20 m/s | Le frein se serre en moins de 5 secondes |
| Le vent se calme 10 minutes | Elle repart seule |
| Lever du soleil | Bilan : énergie du jour, énergie de la nuit |

*Puissances calculées, à confirmer par les essais.*

## Questions fréquentes

**Combien d'électricité donne-t-elle ?** Peu : de 0,05 à 0,4 kWh par jour selon le vent (estimation). De quoi éclairer et recharger des téléphones, pas une clim.

**Alors elle ne se rembourse pas ?** **Non, et nous le disons.** À 50 FDJ le kWh, elle rapporte au mieux quelques milliers de francs par an. Sa valeur est ailleurs :
des mesures de vent qui n'existent pas aujourd'hui, et une réponse claire à la question « faut-il mettre une éolienne sur mon toit ? ».

**Pourquoi verticale ?** Sur un toit, le vent tourbillonne et change sans cesse de direction. Une éolienne verticale n'a pas besoin de s'orienter.

**Est-ce dangereux ?** Oui, si l'on va trop vite. 45 kg tournent en hauteur. Elle ne monte sur le toit qu'après la campagne de vent, un essai au sol et le contrôle de la
fixation par une personne qualifiée.

**Combien ça coûte ?** Environ 1 830 $ avec les imprévus (≈ 324 700 FDJ, estimation). La station de vent seule coûte beaucoup moins.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme serre le frein dans tous les cas prévus | **Vérifié** par des tests, dont une tempête simulée |
| Le vent moyen du toit | **Inconnu** : c'est la première chose à mesurer (essai E2) |
| 50 W à 10 m/s | **Calculé**, à mesurer (essai E10) |
| Le mât résiste à un vent de 40 m/s | **Calculé**, à faire vérifier avant la pose (essai E9) |

## Le projet en une phrase, pour le jury

> « Avant de vendre une éolienne à quelqu'un, il faut mesurer son vent. Nous l'avons fait, et voici les chiffres. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Savonius** | Rotor fait de deux demi-tonneaux décalés. Lent, robuste, démarre seul |
| **Anémomètre** | Il mesure la vitesse du vent |
| **Générateur** | Moteur utilisé à l'envers : on le fait tourner, il donne du courant |
| **Courbe de puissance** | Les watts obtenus pour chaque vitesse de vent : la carte d'identité d'une éolienne |
| **Sécurité positive** | En cas de panne, le système tombe tout seul du côté sûr |
| **Délestage** | Résistance qui absorbe l'énergie en trop quand la batterie est pleine |
