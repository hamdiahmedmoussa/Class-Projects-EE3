import math
from planche import *


def creer():
    r = Lecture("e09.cpp")
    n, hauteur, periode = r(3)
    v = r(4)
    t = [i / 100 for i in range(501)]
    eau = [3.5 * math.sin(2 * math.pi * s) for s in t]
    watts = [(5 * abs(math.sin(2 * math.pi * s))) ** 2 / 42 for s in t]
    moyenne = sum(watts[:-1]) / 500
    return dict(
        code="E-09", titre="L'énergie des vagues", question="Quelle énergie peut-on tirer des vagues du golfe de Tadjourah ?",
        chaine=[("Flotter", "Un flotteur monte et descend avec la vague"), ("Produire", "Des aimants bougent dans une bobine"), ("Redresser", "Le courant alternatif devient continu"), ("Mesurer", "Hauteur des vagues et puissance, en même temps"),
                ("Tester en trois temps", "Banc, bassin, puis mer calme")],
        etat=ECRIT + " Aucun essai en mer sans encadrant.",
        graphiques=[
            graphique("Deux impulsions de puissance à chaque vague", f"Vagues de 7 cm toutes les secondes, générateur sur 42 Ω ; moyenne {nombre(moyenne, 2)} W (pointillé)", t, [("Puissance", BLEU, watts)], 0.8, 0.2, [(s, f"{s} s") for s in range(6)], "watts", decimales=1,
                      seuils=[(moyenne, "")]),
            barres_h("La mer contient beaucoup plus d'énergie que le bassin", "Puissance contenue dans un mètre de vague (le flotteur n'en capte qu'une petite partie)",
                     [("Bassin, 4 cm", v[0], "", BLEU), ("Bassin, 7 cm", v[1], "", BLEU), ("Bassin, 10 cm", v[2], "", BLEU), ("Mer calme, 30 cm", v[3], "", AQUA)], v[3], "W/m"),
        ],
        chiffres=[("Vagues mesurées", f"{nombre(n)}", f"en 90 s, malgré de faux échos du sonar"), ("Hauteur trouvée", f"{nombre(hauteur, 1)} cm", "vraie valeur simulée : 7,0 cm"), ("Puissance attendue en mer", "0,2 à 0,6 W", "prototype, mer calme (estimation)"),
                  ("Budget", "≈ 870 $", "avec imprévus, hors transport (estimation)")],
        source="Vagues analysées par la vraie logique (vagues.h) ; générateur du mode simulation. Aucune mesure en bassin ni en mer pour l'instant.")
