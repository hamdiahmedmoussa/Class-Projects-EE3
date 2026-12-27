from planche import *


def creer():
    r = Lecture("e10.cpp")
    sable, sortie, stock = r(241), r(241), r(241)
    charge, rendu_h, rendu, apres, n = r(5)
    n = min(int(n), 181)
    x = [8 + i / 10 for i in range(n)]
    reperes = [(h, f"{h % 24} h") for h in range(8, int(x[-1]) + 1, 2)]
    actif = [x[i] for i in range(n) if sortie[i] > 0]
    zones = [(8, 8 + charge, "charge"), (actif[0], actif[-1], "restitution")] if actif else [(8, 8 + charge, "charge")]
    return dict(
        code="E-10", titre="La batterie de sable", question="Le sable peut-il garder la chaleur du jour pour la rendre la nuit ?",
        chaine=[("Chauffer", "Un fil électrique chauffe le sable le jour"), ("Isoler", "Une épaisse laine garde la chaleur"), ("Attendre", "La chaleur reste jusqu'au soir"), ("Souffler", "L'air traverse le sable et ressort chaud"),
                ("Mesurer", "Pertes, énergie rendue et rendement")],
        etat=ECRIT + " Au-dessus de 150 °C : encadrant présent.",
        graphiques=[
            graphique("Le sable monte à 300 °C, puis rend un air chaud", "Une journée simulée, chauffe lancée à 8 h", x, [("Sable", ORANGE, sable[:n]), ("Air de sortie", BLEU, [v or None for v in sortie[:n]])], 400, 100, reperes, "degrés Celsius", zones=zones),
            graphique("L'énergie gardée dans le sable", "La même journée", x, [("Énergie", ORANGE, stock[:n])], 1.6, 0.4, reperes, "kilowattheures", decimales=1, zones=zones,
                      notes=[(8 + charge, max(stock), f"{nombre(max(stock), 2)} kWh", "haut")]),
        ],
        chiffres=[("Durée de charge", f"{nombre(charge, 1)} h", "de 35 à 300 °C ; objectif : 8 h au plus"), ("Air à 150 °C environ pendant", f"{nombre(rendu_h, 1)} h", "objectif : 1 h au moins"), ("Sable après 12 h de repos", f"{nombre(apres)} °C", "objectif : 120 °C au moins"),
                  ("Budget", "690 à 870 $", "selon le matériel prêté (estimation)")],
        source="Sable simulé selon docs/calculs.md, chauffe pilotée par la vraie logique (sable.h). Les pertes réelles restent à mesurer.")
