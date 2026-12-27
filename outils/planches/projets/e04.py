import math
from planche import *

L, C, Q = 0.019, 14e-12, 190                              # docs/calculs.md


def creer():
    r = Lecture("e04.cpp")
    debut, voulu, joue = r(32), r(32), r(32)
    n, duree, ton, cycle = r(4)
    n = int(n)
    f0 = 1 / (2 * math.pi * math.sqrt(L * C))
    res = 2 * math.pi * f0 * L / Q
    f = [f0 * (0.95 + i / 6000) for i in range(601)]
    amp = [100 * res / math.hypot(res, 2 * math.pi * v * L - 1 / (2 * math.pi * v * C)) for v in f]
    x, y = [], []
    for i in range(n):
        fin = debut[i + 1] if i + 1 < n else duree
        x += [debut[i], fin - 0.03, fin - 0.02]
        y += [joue[i], joue[i], None]
    ecart = max(abs(a / b - 1) for a, b in zip(joue[:n], voulu[:n])) * 100
    k = [v / 1000 for v in f]
    return dict(
        code="E-04", titre="La bobine Tesla musicale", question="Peut-on moduler des arcs électriques au rythme d'une musique ?",
        chaine=[("Choisir la musique", "Mélodie en mémoire ou téléphone"), ("Limiter", "Rafales de 150 µs au plus, 10 % du temps"), ("Isoler", "La commande passe par une fibre optique"),
                ("Résonner", "La bobine amplifie à sa fréquence propre"), ("Chanter", "Chaque arc fait un clic ; les clics font la note")],
        etat="Programme de l'interrupteur écrit et testé par simulation, rien d'acheté. Haute tension : aucun essai de la bobine sans encadrant.",
        graphiques=[
            graphique("La bobine ne réagit qu'à sa fréquence propre", "Résonance calculée du circuit LC (L = 19 mH, C = 14 pF)", k, [("Amplitude", BLEU, amp)], 100, 25,
                      [(v, f"{v} kHz") for v in range(295, 326, 5) if k[0] <= v <= k[-1]], "% du maximum", notes=[(f0 / 1000, 100, f"{nombre(f0 / 1000)} kHz", "droite")]),
            graphique("« Frère Jacques », note par note", "Fréquence des rafales envoyées par le programme", x, [("Note", ORANGE, y)], 500, 100, [(s, f"{s} s") for s in range(0, int(duree) + 1, 2)], "hertz"),
        ],
        chiffres=[("Justesse des notes", "< 0,01 %" if ecart < 0.01 else f"{nombre(ecart, 2)} %", "d'écart au plus ; objectif : 2 %"), ("Rafale la plus longue", f"{nombre(ton)} µs", "limite : 150 µs"), ("Temps allumé", f"{nombre(cycle, 1)} %", "au plus ; limite : 10 %"),
                  ("Budget", "≈ 350 $", "si le labo prête ses appareils (estimation)")],
        source="Notes calculées par la vraie logique (musique.h, limites.h) ; résonance selon docs/calculs.md. Aucun arc réel pour l'instant.")
