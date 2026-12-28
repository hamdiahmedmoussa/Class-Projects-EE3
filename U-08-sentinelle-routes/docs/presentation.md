# U-08 en clair : la sentinelle des routes isolées

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Un accident sur une route du désert, la nuit. Aucun réseau téléphonique. Le conducteur est blessé, son téléphone ne sert à rien. Il faut attendre qu'un autre véhicule
passe, puis qu'il roule jusqu'à une zone couverte. Des minutes, parfois des heures.

## L'idée

1. **Un boîtier dans le véhicule** sent le choc tout seul, comme un airbag, et connaît sa position par GPS.
2. **Des bornes solaires** au bord de la route se passent le message, de l'une à l'autre, comme des coureurs de relais.
3. **La dernière borne**, là où le téléphone passe, envoie un SMS aux secours avec la position.

Le tout sans abonnement sur la route, et en moins d'une minute.

## Un accident, seconde par seconde

| Temps | Ce qui se passe |
|---|---|
| 0 s | Choc. Le boîtier mesure que le véhicule a perdu sa vitesse d'un coup |
| 0,15 s | Il conclut : ce n'est pas un nid-de-poule |
| 0 à 15 s | Il sonne. **Si tout va bien, on appuie sur « annuler »** |
| 15 s | Personne n'a annulé : l'alerte part, avec la position |
| Environ 20 s | Les bornes ont relayé le message |
| Environ 30 s | Le SMS arrive |
| Ensuite | Une lumière verte s'allume dans le véhicule : « alerte reçue » |

*Durées calculées, à confirmer par les essais.*

## Questions fréquentes

**Et les nids-de-poule, les dos d'âne ?** Ils secouent de **bas en haut**. Un accident arrête le véhicule **vers l'avant ou le côté**. Le boîtier fait la différence. Notre but :
aucune fausse alerte sur 300 km de vraie route.

**Et si l'accident coupe la batterie de la voiture ?** Une réserve d'énergie dans le boîtier le fait vivre encore plus de deux minutes, le temps d'envoyer l'alerte trois fois.

**Suis-je suivi en permanence ?** Non. La position ne part **qu'en cas d'alerte**.

**Quelqu'un peut-il envoyer de fausses alertes ?** Chaque message porte une signature secrète. Sans la clé, il est refusé.

**Les secours recevront-ils nos essais ?** **Jamais.** Les essais vont seulement vers les téléphones de l'équipe, et chaque message commence par « ESSAI ».

**Combien ça coûte ?** De 450 à 520 $ pour un boîtier, deux bornes et une passerelle (≈ 80 000 à 92 000 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Un choc à 30 km/h est reconnu, un nid-de-poule est ignoré | **Vérifié en simulation**, à vérifier sur un chariot (T7) puis sur route (T9) |
| 100 alertes sur 100 arrivent une seule fois à travers les bornes | **Vérifié en simulation** |
| 5 km entre deux bornes | **Calculé**. C'est la grande inconnue du projet (essai T3) |
| SMS reçu en moins d'une minute | **Calculé** à 29 s environ (essai T11) |

## Le projet en une phrase, pour le jury

> « Là où aucun téléphone ne passe, c'est la route elle-même qui appelle les secours. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **LoRa** | Radio lente, qui porte à plusieurs kilomètres avec très peu d'énergie |
| **Accéléromètre** | Capteur qui sent les chocs et le sens de la gravité |
| **Relais** | Une borne reçoit un message et le répète plus loin |
| **Passerelle** | La borne qui parle à la fois la radio LoRa et le téléphone |
| **ΔV** (« delta V ») | La vitesse perdue pendant le choc |
| **g** | Unité d'accélération. 1 g, c'est la gravité ; un freinage très fort fait 1 g |
