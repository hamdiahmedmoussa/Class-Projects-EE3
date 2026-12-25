"""
ANALYSE DES MESURES DE VENT ET DE PRODUCTION (projet U-06)

Lit les fichiers de la carte SD et affiche ce que demandent les fiches E2, E10 et E11 :
vent moyen, loi de Weibull, rose des vents, jour / nuit, turbulence, rafale, énergie estimée,
courbe de puissance, énergie des nuits (médiane et P80).

    python logiciel/analyse_vent.py CARTE_SD/2026-*.csv
    python logiciel/analyse_vent.py CARTE_SD/2026-*.csv --bilans CARTE_SD/bilans.csv

Python 3 seul suffit, aucune bibliothèque à installer.
"""
import argparse
import csv
import glob
import math
import statistics
import sys

# La console Windows n'affiche pas toujours les accents sans cela.
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")

POINTS = ["N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE", "S", "SSO", "SO", "OSO", "O", "ONO", "NO", "NNO"]


def nombre(texte):
    """« 3,5 » ou « 3.5 » → 3.5 ; case vide → None (jamais 0)."""
    texte = (texte or "").strip().replace(",", ".")
    return float(texte) if texte else None


def lire(chemins):
    lignes = []
    for chemin in chemins:
        with open(chemin, encoding="utf-8-sig", newline="") as f:
            lignes += list(csv.DictReader(f, delimiter=";"))
    return lignes


def minutes_valides(lignes):
    """Une minute compte si le vent a été mesuré pendant au moins 50 secondes."""
    return [l for l in lignes if nombre(l["vent"]) is not None and (nombre(l["secondes"]) or 0) >= 50]


def weibull(vents):
    """k et c par la méthode des moments : k = (σ / moyenne)^-1,086. None si ce n'est pas possible."""
    if len(vents) < 2:
        return None, None
    m, s = statistics.fmean(vents), statistics.pstdev(vents)
    if m <= 0 or s <= 0:
        return None, None
    k = (s / m) ** -1.086
    return k, m / math.gamma(1 + 1 / k)


def puissance_estimee(v):
    """Courbe estimée de docs/calculs.md : 0,049 v³, à partir de 3,5 m/s, plafond 85 W, frein au-delà de 15 m/s."""
    return 0.0 if v < 3.5 or v > 15 else min(85.0, 0.049 * v ** 3)


def rose(lignes):
    """Part du temps (%) dans chacune des 16 directions, pour un vent d'au moins 1 m/s."""
    compte = [0] * 16
    for l in lignes:
        d = nombre(l["direction"])
        if d is not None and nombre(l["vent"]) >= 1:
            compte[round(d / 22.5) % 16] += 1
    total = sum(compte)
    return [100 * n / total for n in compte] if total else None


def courbe_puissance(lignes):
    """Intervalles de 0,5 m/s : {vitesse au milieu: (minutes, puissance moyenne, λ moyen)}. Frein serré : minute exclue."""
    cases = {}
    for l in lignes:
        p = nombre(l.get("eolien_W"))
        if p is None or l.get("etat") != "MARCHE":
            continue
        cases.setdefault(math.floor(nombre(l["vent"]) * 2) / 2 + 0.25, []).append((p, nombre(l.get("lambda"))))
    resultat = {}
    for v in sorted(cases):
        lambdas = [x for _, x in cases[v] if x is not None]
        resultat[v] = (len(cases[v]), statistics.fmean(p for p, _ in cases[v]), statistics.fmean(lambdas) if lambdas else None)
    return resultat


def nuits(bilans):
    """Énergie éolienne des nuits complètes (au moins 10 h mesurées), triée."""
    return sorted(nombre(b["eolien_nuit_Wh"]) for b in bilans
                  if nombre(b["eolien_nuit_Wh"]) is not None and (nombre(b["heures_nuit"]) or 0) >= 10)


def p80(valeurs_triees):
    """Énergie atteinte ou dépassée 80 % des nuits : c'est elle qui compte pour réduire la batterie, pas la moyenne."""
    return valeurs_triees[math.floor(0.2 * len(valeurs_triees))]


def ecrire(x, decimales=2, unite=""):
    return "pas mesuré" if x is None else f"{x:.{decimales}f}{unite}".replace(".", ",")


def moyenne(valeurs):
    valeurs = [v for v in valeurs if v is not None]
    return statistics.fmean(valeurs) if valeurs else None


def rapport(lignes, bilans):
    bonnes = minutes_valides(lignes)
    if not bonnes:
        return "Aucune minute valide dans ces fichiers."
    vents = [nombre(l["vent"]) for l in bonnes]
    k, c = weibull(vents)
    # Disponibilité : par rapport à toutes les minutes des jours présents dans les fichiers.
    jours = {l["date"] for l in lignes if l["date"]}
    attendues = 1440 * len(jours)
    sortie = [
        f"Jours : {len(jours)}   minutes valides : {len(bonnes)}" + (f" ({100 * len(bonnes) / attendues:.0f} %)" if attendues else ""),
        f"Vent moyen : {ecrire(moyenne(vents), 2, ' m/s')}",
        f"   le jour : {ecrire(moyenne([nombre(l['vent']) for l in bonnes if l['nuit'] == '0']), 2, ' m/s')}"
        f"   la nuit : {ecrire(moyenne([nombre(l['vent']) for l in bonnes if l['nuit'] == '1']), 2, ' m/s')}",
        f"Weibull : k = {ecrire(k)}   c = {ecrire(c, 2, ' m/s')}",
        f"Rafale maximale (3 s) : {ecrire(max((nombre(l['rafale']) or 0) for l in bonnes), 1, ' m/s')}",
        f"Turbulence moyenne : {ecrire(moyenne([nombre(l['turbulence']) for l in bonnes]))}",
        f"Énergie ESTIMÉE avec la courbe de calculs.md : {ecrire(24 * statistics.fmean(puissance_estimee(v) for v in vents), 0, ' Wh par jour')}",
    ]
    if len(jours) < 90:
        sortie.append("Attention : moins de 3 mois de mesures, la décision de l'essai E2 est prématurée.")
    elif moyenne(vents) < 3.5:
        sortie.append("Vent moyen sous 3,5 m/s : point de décision de l'essai E2, à discuter avec les encadrants.")

    r = rose(bonnes)
    if r:
        sortie.append("\nRose des vents (% du temps)")
        sortie += [f"  {POINTS[i]:<4}{r[i]:5.1f}  {'#' * round(r[i])}" for i in range(16)]

    courbe = courbe_puissance(bonnes)
    if courbe:
        sortie.append("\nCourbe de puissance (E10 : au moins 30 minutes par intervalle)\n   vent   minutes   mesurée   estimée   lambda")
        for v, (n, p, l) in courbe.items():
            sortie.append(f"  {v:5.2f}  {n:7d}  {p:7.1f} W {puissance_estimee(v):7.1f} W   {ecrire(l)}{'' if n >= 30 else '   (trop peu)'}")

    e = nuits(bilans)
    if e:
        sortie.append(f"\nÉnergie éolienne après le coucher du soleil : {len(e)} nuits complètes")
        sortie.append(f"  médiane {ecrire(statistics.median(e), 0, ' Wh')}   P80 {ecrire(p80(e), 0, ' Wh')}"
                      f"   nuits sans production {100 * sum(x < 1 for x in e) / len(e):.0f} %")
        if len(e) < 30:
            sortie.append("  Attention : l'essai E11 demande au moins 30 nuits.")
    return "\n".join(sortie)


if __name__ == "__main__":
    a = argparse.ArgumentParser(description="Analyse des mesures de l'éolienne de toit")
    a.add_argument("fichiers", nargs="+", help="fichiers AAAA-MM-JJ.csv de la carte SD")
    a.add_argument("--bilans", help="fichier bilans.csv")
    options = a.parse_args()
    # PowerShell ne remplace pas les « * » : on le fait ici.
    chemins = sorted(c for f in options.fichiers for c in glob.glob(f))
    if not chemins:
        sys.exit("Aucun fichier trouvé.")
    print(rapport(lire(chemins), lire([options.bilans]) if options.bilans else []))
