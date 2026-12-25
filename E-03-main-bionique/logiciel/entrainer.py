"""
APPRENDRE LES GESTES (essai E9 du projet E-03)

Lit les fichiers écrits par enregistrer.py, mesure le taux de reconnaissance par validation croisée
PAR RÉPÉTITION (on ne teste jamais sur une répétition vue à l'apprentissage), affiche la matrice de
confusion, puis écrit firmware/brassard_emg/modele_lda.h.

    python logiciel/entrainer.py donnees/V01_*.csv
    python logiciel/entrainer.py donnees/V01_*.csv --gestes repos ouvrir fermer --canaux 2
    python logiciel/entrainer.py donnees/V01_*.csv --exporter

Python 3 seul suffit : l'analyse discriminante linéaire est écrite ici, sans numpy ni scikit-learn.
"""
import argparse
import csv
import glob
import math
import os
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")

GESTES = ["repos", "ouvrir", "fermer", "pince", "pointer"]          # même ordre que emg.h
NB_CARAC = 12
SORTIE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "firmware", "brassard_emg", "modele_lda.h")


def lire(chemins, gestes, canaux):
    """[(geste, clé de la répétition, caractéristiques), …]. Les fenêtres au contact douteux sont écartées."""
    exemples, ecartes = [], 0
    for chemin in chemins:
        with open(chemin, encoding="utf-8-sig", newline="") as f:
            for ligne in csv.DictReader(f, delimiter=";"):
                if ligne["geste"] not in gestes:
                    continue
                if int(ligne["qualite"]) & 15:                      # 16 = pas calibré : sans importance ici
                    ecartes += 1
                    continue
                v = [float(ligne[f"v{j}"]) for j in range(1, 4 * canaux + 1)]
                exemples.append((ligne["geste"], (os.path.basename(chemin), ligne["repetition"]), v))
    return exemples, ecartes


def resoudre(a, b):
    """Résout a·x = b par élimination de Gauss avec pivot. a et b ne sont pas modifiés."""
    n = len(b)
    m = [ligne[:] + [b[i]] for i, ligne in enumerate(a)]
    for c in range(n):
        p = max(range(c, n), key=lambda i: abs(m[i][c]))
        m[c], m[p] = m[p], m[c]
        for i in range(c + 1, n):
            k = m[i][c] / m[c][c]
            for j in range(c, n + 1):
                m[i][j] -= k * m[c][j]
    x = [0.0] * n
    for i in reversed(range(n)):
        x[i] = (m[i][n] - sum(m[i][j] * x[j] for j in range(i + 1, n))) / m[i][i]
    return x


def entrainer(exemples):
    """Analyse discriminante linéaire : une moyenne par geste, une covariance commune, gestes équiprobables."""
    n, d = len(exemples), len(exemples[0][2])
    moyenne = [sum(v[j] for _, _, v in exemples) / n for j in range(d)]
    ecart = [math.sqrt(sum((v[j] - moyenne[j]) ** 2 for _, _, v in exemples) / n) or 1.0 for j in range(d)]
    par_geste = {}
    for g, _, v in exemples:
        par_geste.setdefault(g, []).append([(v[j] - moyenne[j]) / ecart[j] for j in range(d)])
    centres = {g: [sum(z[j] for z in zs) / len(zs) for j in range(d)] for g, zs in par_geste.items()}
    cov = [[0.0] * d for _ in range(d)]
    for g, zs in par_geste.items():
        for z in zs:
            e = [z[j] - centres[g][j] for j in range(d)]
            for i in range(d):
                for j in range(i, d):
                    cov[i][j] += e[i] * e[j]
    libertes = max(1, n - len(par_geste))
    for i in range(d):
        for j in range(i, d):
            cov[i][j] = cov[j][i] = cov[i][j] / libertes
    for i in range(d):
        cov[i][i] += 0.01                                           # stabilise le calcul quand deux caractéristiques se ressemblent
    poids = {g: resoudre(cov, c) for g, c in centres.items()}
    biais = {g: -0.5 * sum(w * c for w, c in zip(poids[g], centres[g])) for g in centres}
    return {"moyenne": moyenne, "ecart": ecart, "poids": poids, "biais": biais}


def classer(modele, v):
    z = [(x - m) / e for x, m, e in zip(v, modele["moyenne"], modele["ecart"])]
    return max(modele["poids"], key=lambda g: modele["biais"][g] + sum(w * x for w, x in zip(modele["poids"][g], z)))


def valider(exemples):
    """{(vrai, reconnu): nombre}, en gardant chaque répétition de côté à tour de rôle."""
    confusion = {}
    for cle in sorted({r for _, r, _ in exemples}):
        apprentissage = [e for e in exemples if e[1] != cle]
        if len({g for g, _, _ in apprentissage}) < 2:
            continue
        modele = entrainer(apprentissage)
        for g, r, v in exemples:
            if r == cle:
                paire = (g, classer(modele, v))
                confusion[paire] = confusion.get(paire, 0) + 1
    return confusion


def taux(confusion, geste=None):
    lignes = [(k, n) for k, n in confusion.items() if geste in (None, k[0])]
    total = sum(n for _, n in lignes)
    return sum(n for (v, r), n in lignes if v == r) / total if total else 0.0


def tableau(confusion, gestes):
    sortie = ["demandé \\ reconnu " + "".join(f"{g:>9}" for g in gestes) + "     taux"]
    for v in gestes:
        sortie.append(f"{v:<18} " + "".join(f"{confusion.get((v, r), 0):>9}" for r in gestes) + f"{100 * taux(confusion, v):8.0f} %")
    return "\n".join(sortie)


def exporter(modele, canaux):
    def liste(x):
        return "{" + ", ".join(f"{v:.6g}f" if any(c in f"{v:.6g}" for c in ".en") else f"{v:.6g}.0f" for v in x) + "}"

    zeros = [0.0] * (NB_CARAC - 4 * canaux)
    vide = [0.0] * NB_CARAC
    poids = ",\n   ".join(liste(modele["poids"][g] + zeros) if g in modele["poids"] else liste(vide) for g in GESTES)
    return f"""/*
  MODÈLE DE RECONNAISSANCE DES GESTES, écrit par logiciel/entrainer.py. Ne pas modifier à la main.
  Il ne vaut que pour la personne et la position d'électrodes de l'enregistrement.
*/
#pragma once
#include "emg.h"

constexpr Modele MODELE = {{
  true, {canaux},
  {liste(modele["moyenne"] + zeros)},
  {liste(modele["ecart"] + [1.0] * len(zeros))},
  {{{poids}}},
  {liste([modele["biais"].get(g, 0.0) for g in GESTES])},
  {{{", ".join("true" if g in modele["poids"] else "false" for g in GESTES)}}}}};
"""


if __name__ == "__main__":
    a = argparse.ArgumentParser(description="Apprentissage des gestes EMG")
    a.add_argument("fichiers", nargs="+", help="fichiers CSV de enregistrer.py (d'une seule personne)")
    a.add_argument("--gestes", nargs="+", choices=GESTES, default=GESTES)
    a.add_argument("--canaux", type=int, choices=[2, 3], default=3)
    a.add_argument("--exporter", action="store_true", help="écrit modele_lda.h pour le brassard")
    o = a.parse_args()
    # PowerShell ne remplace pas les « * » : on le fait ici.
    chemins = sorted(c for f in o.fichiers for c in glob.glob(f))
    exemples, ecartes = lire(chemins, o.gestes, o.canaux)
    presents = [g for g in GESTES if any(e[0] == g for e in exemples)]
    if len(presents) < 2 or len({e[1] for e in exemples}) < 3:
        sys.exit("Il faut au moins 2 gestes et 3 répétitions.")
    print(f"{len(chemins)} fichier(s), {len(exemples)} fenêtres, {ecartes} écartées (contact douteux), {4 * o.canaux} caractéristiques\n")
    c = valider(exemples)
    print(tableau(c, presents))
    print(f"\nTaux hors ligne : {100 * taux(c):.1f} %   (critère E9 : {'90' if len(presents) <= 3 else '85'} %)")
    print("Ce taux compte des FENÊTRES de 200 ms. Le taux qui compte pour l'utilisateur est celui de l'essai E10, en direct.")
    if o.exporter:
        with open(SORTIE, "w", encoding="utf-8", newline="\n") as f:
            f.write(exporter(entrainer(exemples), o.canaux))
        print(f"\nModèle écrit dans {os.path.normpath(SORTIE)} : téléverser de nouveau le brassard (SANS personne branchée).")
