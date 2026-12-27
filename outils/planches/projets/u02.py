from planche import *


def creer():
    r = Lecture("u02.cpp")
    niveau, perdu = r(193), r(193)
    alerte, maxi, pompe, _ = r(4)
    x = [i / 4 for i in range(193)]
    reperes = [(h, f"{h % 24} h") for h in range(0, 49, 6)]
    delai = (alerte - 25) * 60
    return dict(
        code="U-02", titre="Le réservoir intelligent", question="Et si l'eau stockée en hauteur remplaçait la batterie d'un système solaire ?",
        chaine=[("Capter le soleil", "Le panneau alimente la pompe en direct"), ("Pomper", "15 L/min, sans batterie ni onduleur"), ("Stocker en hauteur", "200 L à 4 m : l'eau est la réserve"),
                ("Distribuer", "Par gravité, même la nuit"), ("Surveiller", "Niveau, fuites et pompe, sur téléphone")],
        etat=ECRIT,
        graphiques=[
            graphique("Le réservoir se remplit au soleil et sert jour et nuit", "Deux jours simulés, trois tirages d'eau par jour", x, [("Niveau", BLEU, niveau)], 125, 25, reperes,
                      "niveau en %", seuils=[(90, "la pompe s'arrête à 90 %")], zones=[(0, 6, "nuit"), (18, 30, "nuit"), (42, 48, "nuit")]),
            graphique("Une fuite de 10 L/h est repérée toute seule", "Eau disparue = pompée − distribuée − stockée, la 2e nuit", x[92:125], [("Eau disparue", ORANGE, perdu[92:125])], 60, 20, [(h, f"{h % 24} h") for h in range(23, 32)], "litres",
                      notes=[(alerte, perdu[round(alerte * 4)], f"alerte, {nombre(delai)} min après le début de la fuite", "haut-gauche")]),
        ],
        chiffres=[("Fuite détectée en", f"{nombre(delai)} min", "fuite simulée de 10 L/h"), ("Niveau maximal atteint", f"{nombre(maxi)} %", "aucun débordement"),
                  ("Eau pompée en 2 jours", f"{nombre(pompe)} L", "avec le soleil seulement"), ("Budget", "≈ 690 $", "avec imprévus (estimation)")],
        source="Courbes calculées par la logique du programme (pompe.h, fuite.h). Aucune mesure réelle pour l'instant.")
