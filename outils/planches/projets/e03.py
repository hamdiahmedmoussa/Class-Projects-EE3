from planche import *


def creer():
    r = Lecture("e03.cpp")
    flech, ext = r(801), r(801)
    f1, f2, geste = r(161), r(161), r(161)
    t, u = [i / 100 for i in range(801)], [i / 20 for i in range(161)]
    noms, zones, debut = {1: "la main s'ouvre", 2: "la main se ferme"}, [], None
    for i, g in enumerate(geste + [0]):
        if debut is not None and (i == len(geste) or g != geste[debut]):
            zones.append((u[debut], u[min(i, 160)], noms[int(geste[debut])]))
            debut = None
        if debut is None and i < len(geste) and g:
            debut = i
    delai = (zones[0][0] - 1) * 1000
    return dict(
        code="E-03", titre="La main bionique", question="Peut-on commander une main artificielle avec l'activité électrique des muscles ?",
        chaine=[("Capter", "Des électrodes sur la peau lisent les muscles"), ("Nettoyer", "On enlève le bruit du secteur (50 Hz)"), ("Comprendre", "Le programme reconnaît le geste, 20 fois par seconde"),
                ("Transmettre", "Sans fil, du brassard à la main"), ("Serrer", "La force suit l'effort du muscle")],
        etat=ECRIT + " Le brassard sera toujours sur batterie.",
        graphiques=[
            graphique("Deux muscles, deux signaux très faibles", "Signal inventé, amplifié ≈ 1 000 fois", t, [("Muscle qui ferme", BLEU, flech), ("Muscle qui ouvre", ORANGE, ext)], 400, 200, [(s, f"{s} s") for s in range(9)], "millivolts", y_min=-400),
            graphique("Le programme en déduit le geste et la force", "Force de la contraction, geste retenu en gris", u, [("Muscle qui ferme", BLEU, f1), ("Muscle qui ouvre", ORANGE, f2)], 125, 25, [(s, f"{s} s") for s in range(9)], "% du maximum", zones=zones),
        ],
        chiffres=[("Geste reconnu en", f"{nombre(delai)} ms", "objectif : mouvement en 300 ms au plus"), ("Gestes prévus", "5", "repos, ouvrir, fermer, pince, pointer"), ("Force visée", "15 N", "tenir une bouteille de 0,5 L"),
                  ("Budget", "≈ 435 $", "avec imprévus, hors transport (estimation)")],
        source="Signal musculaire inventé, traité par la vraie logique du programme (emg.h). Les essais sur de vraies personnes restent à faire.")
