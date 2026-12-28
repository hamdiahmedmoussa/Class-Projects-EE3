# E-02 en clair : le bras et la main robotiques

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Une machine peut-elle reproduire les gestes de la main, doigt par doigt ?** Notre main a 27 os et plus de 30 muscles. Attraper une bouteille nous paraît facile ; pour un robot, c'est
l'un des gestes les plus difficiles.

## L'idée

Regardez votre avant-bras en pliant les doigts : ça bouge. Les muscles des doigts sont **dans l'avant-bras**, et tirent sur des cordes, les tendons.

Notre main fait pareil : cinq moteurs dans l'avant-bras tirent sur cinq fils de pêche, qui plient cinq doigts imprimés en 3D.

## Trois façons de la commander

| Moyen | Comment | Ce qu'il faut |
|---|---|---|
| **Des boutons à tourner** | Un par doigt | Le plus simple, pour débuter |
| **Un gant** | On plie ses doigts, la main robotique les copie, sans fil | Des capteurs cousus sur un gant |
| **Une caméra** | On bouge la main devant un ordinateur, le robot suit | Une simple webcam |

Elle connaît aussi des gestes tout prêts : ouverte, poing, pointer, paix, rock.

## Ce qu'elle doit savoir faire

- Se fermer en une seconde, sans trembler.
- Tenir une bouteille d'un demi-litre.
- S'enrouler toute seule autour d'un objet, quelle que soit sa forme.
- S'arrêter immédiatement quand on appuie sur le bouton rouge.

## Questions fréquentes

**Pourquoi un seul moteur par doigt, alors qu'un doigt a trois articulations ?** C'est une astuce. Quand une phalange touche l'objet, les autres continuent de se fermer. Le doigt épouse la forme
**sans aucun calcul**.

**Peut-elle porter lourd ?** 300 à 500 g en l'entourant, 100 à 200 g entre le pouce et l'index (estimations).

**La caméra m'enregistre-t-elle ?** Non. L'image reste dans l'ordinateur, elle n'est ni gardée ni envoyée.

**Et le bras ?** Il viendra ensuite : poignet, coude, épaule. Le programme sait déjà commander les 9 moteurs, mais il faudra des moteurs plus forts pour porter la main.

**Combien ça coûte ?** De 150 à 275 $ (≈ 27 000 à 49 000 FDJ, estimation).

**À quoi cela sert-il ici ?** Cette main servira aussi à deux autres projets de la classe : la [main bionique](../../E-03-main-bionique/README.md) et le
[robot à hydrogène](../../P-00-robot-hydrogene/README.md), qui changera ses cartouches tout seul.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme de la main et celui du gant marchent | **Essayés en simulation** (Wokwi), compilés pour la vraie carte |
| Un ordre dangereux ou abîmé est refusé | **Vérifié** par des tests |
| La main tient 500 g | **Estimé**, à mesurer (essai E5) |
| Le robot suit la caméra en moins de 0,2 s | **Estimé**, à filmer (essai C5) |

## Le projet en une phrase, pour le jury

> « Cinq moteurs, cinq fils, et une main qui comprend toute seule la forme de ce qu'elle attrape. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Servo** | Moteur à qui l'on demande un angle précis, et qui y reste |
| **Tendon** | Le fil qui plie le doigt |
| **Phalange** | Un segment du doigt |
| **Calibration** | Apprendre au programme où chaque doigt est ouvert et fermé |
| **PETG** | Plastique d'impression qui résiste à la chaleur de Djibouti |
| **InMoov** | Robot libre dont on utilise les modèles 3D |
