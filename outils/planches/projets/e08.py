import math
from planche import *


def boucle(c, t_c, t_f, n=180):
    """Même calcul que schmidt() de logiciel/calculs_e08.py, en gardant la courbe (volume en cm³, pression en kPa)."""
    vp, vd, reg, mort, p_moy = 37.7e-6, 71.3e-6, 24e-6, 16.1e-6, 101325.0
    t_r = (t_c - t_f) / math.log(t_c / t_f)
    v, p = [], []
    for i in range(n + 1):
        a = 2 * math.pi * i / n
        xp, xd = (1 - math.cos(a)) / 2, (1 + math.cos(a + math.pi / 2)) / 2
        p.append(1 / (vd * xd / t_c + reg / t_r + (vd * (1 - xd) + vp * xp + mort) / t_f))
        v.append(vp * xp * 1e6)
    k = p_moy / (sum(p[:-1]) / n) / 1000
    return v, [k * q for q in p]


def creer():
    sys.path.insert(0, str(next(DEPOT.glob("E-08-*")) / "logiciel"))
    import calculs_e08 as c
    o, h, s = c.optique(), c.tete_chaude(), c.schmidt(623.15, 333.15)
    v, p = boucle(c, 623.15, 333.15)
    gaz, elec, carnot = sum(h["gaz"]) / 2, 0.65, 100 * (1 - 333.15 / 623.15)
    return dict(
        code="E-08", titre="Le moteur Stirling solaire", question="Peut-on produire de l'électricité solaire sans aucun panneau photovoltaïque ?",
        chaine=[("Concentrer", "Une parabole envoie le soleil sur un point"), ("Chauffer l'air", "La tête du moteur monte vers 350 à 450 °C"), ("Pousser le piston", "L'air chaud se dilate, l'air froid se contracte"),
                ("Tourner", "Un générateur fait de l'électricité"), ("Mesurer", "Pression, volume, températures, à chaque tour")],
        etat=ECRIT + " Danger de brûlure et pour les yeux : encadrant obligatoire.",
        graphiques=[
            graphique("À chaque tour, l'air fait un travail : la surface de la boucle", f"Cycle idéal, 350 °C côté chaud et 60 °C côté froid ; {nombre(s['W'], 2)} J par tour", v, [("Cycle", BLEU, p)], 140, 20, [(i, f"{i} cm³") for i in range(0, 38, 5)],
                      "pression en kilopascals", y_min=60),
            barres_h("Où passe la puissance du soleil ?", "Estimations du dossier pour 800 W/m² de soleil direct et 0,45 m² de parabole",
                     [("Soleil reçu", o["p_sol"], "", JAUNE), ("Au foyer", o["p_foyer"], "après la parabole", ORANGE), ("Absorbé par la tête", o["p_abs"], "", ORANGE), ("Transmis à l'air", gaz, "après les pertes de chaleur", ORANGE), ("Électricité", elec, "estimation centrale", BLEU)],
                     o["p_sol"], "W", decimales=None),
        ],
        chiffres=[("Électricité attendue", "≈ 0,65 W", "entre 0,15 et 1,3 W ; minimum visé : 0,3 W"), ("Rendement maximal (Carnot)", f"{nombre(carnot)} %", "limite de la physique, jamais atteinte"), ("Alarme de la tête chaude", "500 °C", "il faut alors détourner la parabole"),
                  ("Budget", "≈ 1 110 $", "avec imprévus, hors usinage (estimation)")],
        source="Calculs du dossier (logiciel/calculs_e08.py). Le cycle réel sera plus petit que le cycle idéal : c'est ce que les capteurs mesureront.")
