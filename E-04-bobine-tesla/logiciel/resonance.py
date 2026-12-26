"""
RÉSONANCE DE LA BOBINE (essais S0 et E2 du projet E-04)

Sans fichier : calcule la courbe du circuit LC série de docs/calculs.md (essai S0).
Avec un fichier : trouve f0, la largeur à -3 dB et Q dans les mesures de l'essai E2.

    python logiciel/resonance.py
    python logiciel/resonance.py mesures.csv --L 0.019

Le fichier a deux colonnes, fréquence en kHz ; amplitude (n'importe quelle unité), une mesure par ligne.
Prendre des points SERRÉS autour du pic : à Q = 190, la largeur n'est que de 1,6 kHz.
Python 3 seul suffit.
"""
import argparse
import math
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def courant(f, L, C, R):
    """Courant du circuit série pour 1 V : c'est lui qui fait le champ capté par la sonde."""
    x = 2 * math.pi * f * L - 1 / (2 * math.pi * f * C)
    return 1 / math.hypot(R, x)


def lire(lignes):
    """[(Hz, amplitude)] triés. Virgule ou point décimal ; les lignes de titre sont ignorées."""
    points = []
    for ligne in lignes:
        champs = ligne.strip().replace(",", ".").split(";")
        try:
            points.append((float(champs[0]) * 1e3, float(champs[1])))
        except (ValueError, IndexError):
            continue
    return sorted(points)


def croisement(a, b, seuil):
    """Fréquence où la droite entre deux points voisins passe par le seuil."""
    return a[0] + (seuil - a[1]) / (b[1] - a[1]) * (b[0] - a[0])


def analyser(points):
    """(f0, f_bas, f_haut, Q). ValueError si le pic n'est pas encadré par les mesures."""
    if len(points) < 5:
        raise ValueError("Il faut au moins 5 mesures.")
    i = max(range(len(points)), key=lambda k: points[k][1])
    if i in (0, len(points) - 1):
        raise ValueError("Le maximum est au bord : élargir le balayage.")
    # Sommet de la parabole qui passe par le pic et ses deux voisins.
    (x0, y0), (x1, y1), (x2, y2) = points[i - 1 : i + 2]
    d1, d2 = (y1 - y0) / (x1 - x0), (y2 - y1) / (x2 - x1)
    a = (d2 - d1) / (x2 - x0)
    f0 = (x0 + x1) / 2 - d1 / (2 * a) if a < 0 else x1
    sommet = y1 - a * (x1 - f0) ** 2 if a < 0 else y1
    seuil = sommet / math.sqrt(2)
    bas = next((croisement(points[k], points[k + 1], seuil) for k in range(i - 1, -1, -1) if points[k][1] <= seuil), None)
    haut = next((croisement(points[k - 1], points[k], seuil) for k in range(i + 1, len(points)) if points[k][1] <= seuil), None)
    if bas is None or haut is None:
        raise ValueError("L'amplitude ne descend pas à 0,707 fois le maximum des deux côtés : élargir le balayage.")
    return f0, bas, haut, f0 / (haut - bas)


def rapport(points, L):
    f0, bas, haut, q = analyser(points)
    dedans = sum(bas <= f <= haut for f, _ in points)
    sortie = [f"f0 = {f0 / 1e3:.2f} kHz   f_bas = {bas / 1e3:.2f} kHz   f_haut = {haut / 1e3:.2f} kHz   Q = {q:.0f}",
              f"Capacité effective avec L = {L * 1e3:.1f} mH : {1 / (4 * math.pi ** 2 * f0 ** 2 * L) * 1e12:.1f} pF",
              f"Temps de montée tau = Q / (pi f0) = {q / (math.pi * f0) * 1e6:.0f} µs"]
    if dedans < 5:
        sortie.append(f"Attention : seulement {dedans} mesure(s) dans la largeur du pic. Q est peu sûr : resserrer les points.")
    return "\n".join(sortie)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description="Résonance de la bobine Tesla")
    p.add_argument("mesures", nargs="?", help="fichier « kHz;amplitude » de l'essai E2")
    p.add_argument("--L", type=float, default=0.019, help="inductance mesurée en E1 (H)")
    p.add_argument("--C", type=float, default=14e-12, help="capacité (F), pour la simulation")
    p.add_argument("--R", type=float, default=200, help="résistance à haute fréquence (ohms), pour la simulation")
    o = p.parse_args()
    try:
        if o.mesures:
            with open(o.mesures, encoding="utf-8-sig") as f:
                print(rapport(lire(f), o.L))
        else:
            print(f"SIMULATION d'un circuit série L = {o.L * 1e3:.1f} mH, C = {o.C * 1e12:.1f} pF, R = {o.R:.0f} ohms")
            centre = 1 / (2 * math.pi * math.sqrt(o.L * o.C))
            print(rapport([(f, courant(f, o.L, o.C, o.R)) for f in (centre * (0.95 + 0.0002 * k) for k in range(501))], o.L))
    except ValueError as e:
        sys.exit(str(e))
