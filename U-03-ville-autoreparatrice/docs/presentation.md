# U-03 en clair : la ville qui se répare seule

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Un câble est abîmé dans une rue. Le courant est coupé, non seulement dans cette rue, mais aussi chez les voisins branchés sur la même ligne. Il faut ensuite
qu'une équipe se déplace, cherche l'endroit et manœuvre à la main. Cela peut prendre des heures.

Deuxième problème, plus récent : les réseaux électriques sont commandés par ordinateur. En 2015, en Ukraine, des pirates ont ouvert des disjoncteurs à distance
et privé environ 225 000 clients de courant.

## L'idée

Construire une **petite ville en maquette**, en 12 V, qui montre deux choses :

1. **Elle se répare seule.** Elle trouve le quartier en panne, l'isole et rend le courant aux autres par un autre chemin, en moins de 5 secondes.
2. **Elle se défend.** Un gardien lit chaque ordre envoyé au réseau et bloque ceux qui sont dangereux.

## Une panne, seconde par seconde

La maquette a quatre quartiers en file : l'hôpital, un quartier résidentiel, la zone portuaire et le centre-ville. Le courant peut arriver par les deux bouts.

| Temps | Ce qui se passe |
|---|---|
| 0 s | Un câble est touché à l'hôpital. Le disjoncteur coupe en un centième de seconde. L'hôpital et le quartier résidentiel sont dans le noir |
| 0,5 s | Il réessaie une fois : beaucoup de pannes disparaissent seules, comme une branche qui touche une ligne |
| 0,6 s | La panne est toujours là. Les capteurs disent : « le courant est passé ici, mais pas là ». Le quartier est trouvé |
| Environ 1 s | L'hôpital est isolé. Le quartier résidentiel est rallumé **par l'autre bout** |
| Ensuite | Un seul quartier attend le technicien, au lieu de deux |

## Questions fréquentes

**L'hôpital reste donc sans courant ?** Oui, si c'est **son** câble qui est coupé : aucun programme ne répare un câble. Un vrai hôpital a un groupe de secours. On
peut aussi placer la panne ailleurs, et le voir se rallumer.

**Est-ce dangereux ?** Non pour l'électricité : 12 V. Une résistance devient brûlante pendant la panne simulée ; elle est protégée.

**Vous apprenez à pirater ?** Nous attaquons **notre propre maquette**, sur un réseau sans internet, avec un encadrant. Essayer sur un vrai réseau est un délit.

**Combien ça coûte ?** De 150 à 225 $ (≈ 26 700 à 40 000 FDJ) pour la version de base (estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme trouve le bon quartier et rend le courant aux autres | **Vérifié en simulation** : 20 fois sur 20, en 1,4 s au plus |
| Le gardien bloque nos 8 scénarios d'attaque | **Vérifié en simulation** : 8 sur 8, sans bloquer d'ordre normal |
| Le programme des automates compile | **Vérifié** le 28/12/2026 |
| La vraie maquette fait la même chose | À vérifier (essais T3 à T7) |

## Le projet en une phrase, pour le jury

> « Coupez un câble devant nous : la ville se rallume avant que vous ayez fini votre phrase. Puis essayez de la pirater. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Défaut** | Un câble abîmé ou un court-circuit |
| **Disjoncteur** | Interrupteur qui s'ouvre seul quand le courant est trop fort |
| **Boucle** | Réseau qu'on peut alimenter par les deux bouts |
| **Automate** | Petit ordinateur qui commande des interrupteurs. Ici, un ESP32 |
| **Modbus** | Langue des automates depuis 1979. Elle n'a **aucun mot de passe** |
| **Pare-feu** | Le gardien : il lit chaque message et décide s'il passe |
| **Supervision** | L'écran de contrôle du réseau |
