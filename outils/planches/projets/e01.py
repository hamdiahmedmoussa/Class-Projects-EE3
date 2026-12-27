from planche import *


def creer():
    r = Lecture("e01.cpp")
    force, watts, tours, commande = r(61), r(61), r(151), r(151)
    x, t = [100 * i for i in range(61)], [i / 5 for i in range(151)]
    v6 = next(v for v, f in zip(x, force) if f >= 6)
    return dict(
        code="E-01", titre="L'hoverboard magnétique", question="Peut-on faire léviter un objet par le seul effet de l'induction ?",
        chaine=[("Faire tourner des aimants", "Des rotors à plusieurs milliers de tours par minute"), ("Créer des courants", "La plaque d'aluminium en dessous réagit"), ("Repousser", "Ces courants repoussent les aimants : la planche monte"),
                ("Mesurer", "Force, puissance et température sur un banc"), ("Couper", "Tout s'arrête au moindre problème")],
        etat=ECRIT + " Jamais de rotation sans carter ni encadrant.",
        graphiques=[
            graphique("Plus ça tourne vite, plus ça porte", "Un rotor, à 3 mm d'une plaque d'aluminium", x, [("Force", BLEU, force)], 18, 3, [(v, nombre(v)) for v in range(0, 6001, 1000)], "newtons",
                      x_titre="tours par minute", seuils=[(9, "objectif : 9 N"), (6, "minimum : 6 N")], notes=[(6000, force[-1], f"{nombre(force[-1], 1)} N", "haut")]),
            graphique("L'arrêt d'urgence coupe la commande aussitôt", "Montée douce à 4 000 tr/min, puis bouton appuyé", t, [("Commande", GRIS, commande), ("Vitesse du rotor", ORANGE, tours)], 5000, 1000,
                      [(s, f"{s} s") for s in range(0, 31, 5)], "tours par minute", notes=[(26, commande[129], "bouton", "haut")]),
        ],
        chiffres=[("Force à 6 000 tr/min", f"{nombre(force[-1], 1)} N", "un rotor ; objectif : 9 N"), ("6 N atteints à", f"{nombre(v6)} tr/min", "minimum demandé"),
                  ("Puissance d'un rotor", f"{nombre(watts[-1])} W", "à 6 000 tr/min, estimation"), ("Budget", "≈ 850 $", "avec imprévus, hors transport (estimation)")],
        source="Modèle du dossier (docs/calculs.md) piloté par la vraie logique (rotors.h). La vraie courbe se mesurera sur le banc.")
