from planche import *


def creer():
    r = Lecture("u06.cpp")
    soleil, vent = r(97), r(97)
    nuit, jour, _ = r(3)
    v, tours = r(181), r(181)
    arret, reprise, tmax = r(3)
    x, t = [i / 4 for i in range(97)], [i / 2 for i in range(181)]
    return dict(
        code="U-06", titre="L'éolienne de toit", question="Que produit une maison solaire lorsque le soleil se couche ?",
        chaine=[("Mesurer le vent", "D'abord trois mois de mesures sur le toit"), ("Tourner", "Axe vertical : toutes les directions de vent"), ("Produire", "Le vent complète le panneau, surtout la nuit"),
                ("Stocker", "Une seule batterie 12 V pour les deux"), ("Freiner", "Frein automatique, serré aussi en cas de panne")],
        etat=ECRIT + " Le mât doit être vérifié par une personne qualifiée.",
        graphiques=[
            graphique("Le vent produit aussi la nuit", "Une journée simulée, vent moyen de 6 m/s", x, [("Panneau solaire", JAUNE, soleil), ("Éolienne", BLEU, vent)], 80, 20,
                      [(h, f"{h} h") for h in range(0, 25, 3)], "watts, moyenne sur 15 min", zones=[(0, 6, "nuit"), (18, 24, "nuit")]),
            graphique("Dans la tempête, le frein se serre tout seul", "Vent de 7 m/s, puis 18 m/s pendant 30 min", t, [("Vitesse du rotor", ORANGE, tours)], 300, 100,
                      [(m, f"{m} min") for m in range(0, 91, 15)], "tours par minute", zones=[(30, 60, "tempête : 18 m/s")], seuils=[(250, "limite : 250 tr/min")],
                      notes=[(reprise, 0 if tours[round(reprise * 2)] < 20 else tours[round(reprise * 2)], f"reprise seule à {nombre(reprise)} min", "haut-gauche")] if reprise > 0 else []),
        ],
        chiffres=[("Énergie du vent la nuit", f"{nombre(nuit)} Wh", "quand le panneau donne 0"), ("Énergie du vent le jour", f"{nombre(jour)} Wh", "en plus du solaire"),
                  ("Rotor freiné après", f"{nombre((arret - 30) * 60)} s", "de tempête, dans la simulation"), ("Budget", "≈ 1 830 $", "avec imprévus (estimation)")],
        source="Vent tiré au hasard, puissance estimée ; frein piloté par la vraie logique (frein.h). Ce n'est pas une prévision de production.")
