"""Quand rentrer à la station (README 6.3, docs/calculs.md section 10). Énergies en Wh, distances en m."""
from __future__ import annotations

import math

E_PAR_METRE = 0.01      # Wh/m, ESTIMATION : à remplacer par la mesure de l'essai R1
MARGE_TRAJET = 1.5
P_FIXE = 13.0           # W
V_MOYENNE = 0.4         # m/s
RESERVE = 20.0          # Wh : ce qui doit rester à l'arrivée


def energie_retour(distance: float) -> float:
    return distance * E_PAR_METRE * MARGE_TRAJET + P_FIXE * distance / V_MOYENNE / 3600 + RESERVE


def doit_rentrer(reste: float, chemin: float | None, a_vol_d_oiseau: float) -> bool:
    """chemin : longueur calculée par la navigation ; None si inconnue, on compte alors deux fois la ligne droite."""
    distance = 2 * a_vol_d_oiseau if chemin is None or not math.isfinite(chemin) else max(chemin, a_vol_d_oiseau)
    return not reste > energie_retour(distance)         # une énergie inconnue (NaN) fait rentrer
