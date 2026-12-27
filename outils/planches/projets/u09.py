import math
from planche import *

COEF, NOMINAL, SALETE, SEUIL = -0.40, 20.0, 0.3, 3.0       # docs/calculs.md, sections 0, 2, 5 et 12


def creer():
    x = [6 + i / 6 for i in range(73)]
    froid, chaud, temp = [], [], []
    for h in x:
        g = 1000 * max(0, math.sin(math.pi * (h - 6) / 12)) ** 1.2
        air = 41 - 8 * min(1, ((h - 14) / 10) ** 2)
        t = air + 25 / 800 * g
        temp.append(t)
        froid.append(NOMINAL * g / 1000)
        chaud.append(NOMINAL * g / 1000 * (1 + COEF / 100 * (t - 25)))
    perte = 100 * (1 - sum(chaud) / sum(froid))
    jours = list(range(0, 91))
    jamais = [100 - SALETE * j for j in jours]
    nettoye, p, passages = [], 0, 0
    for _ in jours:
        nettoye.append(100 - p)
        p += SALETE
        if p > SEUIL:
            p, passages = 0, passages + 1
    gain = 100 * (sum(nettoye) / sum(jamais) - 1)
    return dict(
        code="U-09", titre="Le solaire à l'épreuve du climat", question="Que perd un panneau solaire sous la chaleur et la poussière de Djibouti ?",
        chaine=[("Comparer", "4 panneaux côte à côte, sous le même soleil"), ("Mesurer", "Tension, courant et température, chaque seconde"), ("Séparer", "Ce qui vient de la chaleur, ce qui vient de la poussière"),
                ("Nettoyer", "Une brosse passe à sec, sans eau"), ("Conclure", "Quand vaut-il la peine de nettoyer ?")],
        etat="Programme pour un panneau écrit. Le banc complet (4 panneaux, brosse, carte SD) reste à programmer et à construire.",
        graphiques=[
            graphique("La chaleur coûte cher aux heures les plus ensoleillées", "Panneau de 20 W, journée de juillet", x, [("S'il restait à 25 °C", GRIS, froid), ("Panneau chaud", ORANGE, chaud)], 25, 5,
                      [(h, f"{h} h") for h in range(6, 19, 2)], "watts"),
            graphique("La poussière s'accumule, la brosse remet à neuf", "Hypothèse : 0,3 % de perte par jour", jours, [("Jamais nettoyé", ORANGE, jamais), ("Nettoyé à 3 % de perte", BLEU, nettoye)], 100, 10,
                      [(j, f"jour {j}") for j in range(0, 91, 15)], "production en % d'un panneau propre", y_min=60,
                      notes=[(90, jamais[-1], f"− {nombre(100 - jamais[-1])} % après 3 mois", "bas")]),
        ],
        chiffres=[("Température du panneau", f"{nombre(max(temp))} °C", "maximum calculé, juillet"), ("Perte due à la chaleur", f"{nombre(perte)} %", "sur la journée, calcul"),
                  ("Gain du nettoyage", f"+ {nombre(gain)} %", f"d'énergie sur 3 mois, {passages} passages"), ("Budget", "≈ 590 $", "avec 15 % de marge (estimation)")],
        source="Courbes calculées avec les formules du dossier (docs/calculs.md). La poussière à Djibouti n'est pas connue : c'est ce que le banc doit mesurer.")
