"""
TRACÉ DU DIAGRAMME p-V (essai E10 du projet E-08)
Lit un fichier pvNNN.csv de la carte SD, recalcule le travail par tour et dessine la boucle en SVG.

    python logiciel/trace_pv.py pv000.csv            → écrit pv000.svg (à ouvrir dans un navigateur)

Python 3 seul suffit.
"""
import math
import sys

CASES = 72


def lire(lignes):
    """[(angle en degrés, pression kPa, volume cm³)]"""
    points = []
    for ligne in lignes:
        try:
            a, p, v = (float(x.replace(",", ".")) for x in ligne.strip().split(";"))
        except ValueError:
            continue
        points.append((a % 360, p, v))
    return points


def moyenner(points):
    """Moyenne par case de 5° : [(pression, volume)] ; ValueError si une case est vide."""
    cases = [[] for _ in range(CASES)]
    for a, p, v in points:
        cases[min(CASES - 1, int(a / 360 * CASES))].append((p, v))
    if not all(cases):
        raise ValueError("Tour incomplet : il manque des angles. Refaire la capture, moteur plus rapide.")
    return [(sum(p for p, _ in c) / len(c), sum(v for _, v in c) / len(c)) for c in cases]


def travail(boucle):
    """∮ p dV en joules (kPa × cm³ = mJ), angles croissants."""
    return sum((p1 + p2) / 2 * (v2 - v1) for (p1, v1), (p2, v2) in zip(boucle, boucle[1:] + boucle[:1])) / 1000


def svg(boucle, titre):
    ps, vs = [p for p, _ in boucle], [v for _, v in boucle]
    p0, p1 = math.floor(min(ps) / 10) * 10, math.ceil(max(ps) / 10) * 10
    v1 = math.ceil(max(vs) / 10) * 10
    x = lambda v: 70 + 500 * v / v1
    y = lambda p: 380 - 330 * (p - p0) / (p1 - p0)
    s = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 600 440" font-family="sans-serif" font-size="13">',
         '<rect width="600" height="440" fill="white"/>', f'<text x="70" y="28" font-size="15">{titre}</text>']
    for p in range(p0, p1 + 1, 10):
        s.append(f'<path d="M70 {y(p):.1f}H570" stroke="#ddd"/><text x="62" y="{y(p) + 4:.1f}" text-anchor="end">{p}</text>')
    for v in range(0, v1 + 1, 10):
        s.append(f'<path d="M{x(v):.1f} 50V380" stroke="#ddd"/><text x="{x(v):.1f}" y="398" text-anchor="middle">{v}</text>')
    s.append('<path d="M' + "L".join(f"{x(v):.1f} {y(p):.1f}" for p, v in boucle) + 'Z" fill="#f2b8a0" fill-opacity="0.4" stroke="#b03a10" stroke-width="2"/>')
    s.append('<text x="320" y="425" text-anchor="middle">Volume balayé (cm³)</text><text transform="translate(18 215) rotate(-90)" text-anchor="middle">Pression absolue (kPa)</text></svg>')
    return "\n".join(s)


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    try:
        with open(sys.argv[1], encoding="utf-8-sig") as f:
            boucle = moyenner(lire(f))
    except (OSError, ValueError) as e:
        sys.exit(str(e))
    w = travail(boucle)
    print(f"Travail indiqué : {w:.3f} J par tour (négatif si le moteur tourne à l'envers du codeur)")
    sortie = sys.argv[1].rsplit(".", 1)[0] + ".svg"
    with open(sortie, "w", encoding="utf-8") as f:
        f.write(svg(boucle, f"Diagramme p-V : {w:.3f} J par tour"))
    print(f"Dessin : {sortie}")
