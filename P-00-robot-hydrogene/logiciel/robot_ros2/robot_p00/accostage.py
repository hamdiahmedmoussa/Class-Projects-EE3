"""L'ACCOSTAGE : les 1,5 derniers mètres, guidés par le marqueur ArUco de la station.

Repère de la station : d = distance entre l'avant du robot et la station, y = décalage vers la gauche,
theta = angle du robot (0 = bien en face, positif = tourné vers la gauche).
Entre deux images, et tout près quand le marqueur sort du champ, la position est tenue par l'odométrie des roues.
"""
from __future__ import annotations

import math
from dataclasses import dataclass

DEPART_MIN = 1.0            # m : plus près, il n'y a plus la place de se recentrer
V_APPROCHE, V_FINALE = 0.15, 0.05
W_MAX = 0.5                 # rad/s
MARQUEUR_PROCHE = 0.45      # m : en dessous, perdre le marqueur est normal
PERDU_MAX = 1.5             # s
TOLERANCE_Y, TOLERANCE_THETA = 0.02, math.radians(3)     # exigence de l'essai N3
CONTACT = 0.04              # m, mesuré par le laser avant
ESSAIS_MAX = 3


@dataclass
class Vue:
    """Le marqueur vu par la caméra, ramené à l'avant du robot : devant (m), à gauche (m), angle du robot (rad)."""
    devant: float
    gauche: float
    theta: float


def vers_station(v: Vue) -> tuple[float, float, float]:
    c, s = math.cos(v.theta), math.sin(v.theta)
    return v.devant * c - v.gauche * s, -(v.devant * s + v.gauche * c), v.theta


def borner(x: float, m: float) -> float:
    return max(-m, min(m, x))


class Accostage:
    """avancer() rend (vitesse, rotation, mode accostage). etat : cherche, approche, recule, fini, echec."""

    def __init__(self):
        self.essai = 1
        self._debut("cherche")
        self.pose: tuple[float, float, float] | None = None
        self.sans_vue = 0.0

    def _debut(self, etat: str) -> None:
        self.etat, self.duree = etat, 0.0

    def _rate(self) -> tuple[float, float, bool]:
        if self.essai >= ESSAIS_MAX:
            self._debut("echec")
        else:
            self.essai += 1
            self._debut("recule")
        return 0.0, 0.0, False

    def avancer(self, dt: float, vue: Vue | None, v_roues: float, w_roues: float, laser: float, arriere: float) -> tuple[float, float, bool]:
        self.duree += dt
        if self.pose:
            d, y, t = self.pose
            t += w_roues * dt
            self.pose = (d - v_roues * math.cos(t) * dt, y + v_roues * math.sin(t) * dt, t)
        if vue:
            mesure = vers_station(vue)
            gain = 0.25 if self.pose and self.sans_vue < 1 else 1.0
            self.pose = tuple(p + gain * (m - p) for p, m in zip(self.pose or mesure, mesure))
            self.sans_vue = 0.0
        else:
            self.sans_vue += dt

        if self.etat in ("fini", "echec"):
            return 0.0, 0.0, False
        if self.etat == "cherche":
            if vue and self.duree > 0.5:
                self._debut("approche" if self.pose[0] >= DEPART_MIN else "recule")
                return 0.0, 0.0, False
            if self.duree > 30:                                  # deux tours sur place sans rien voir
                return self._rate()
            return 0.0, 0.0 if self.duree < 1 else 0.4, False
        if self.etat == "recule":
            assez = self.pose is not None and self.pose[0] >= DEPART_MIN + 0.3
            if assez or self.duree > 15 or arriere < 0.35:
                self._debut("cherche")
                return 0.0, 0.0, False
            return -0.1, borner(1.5 * -self.pose[2], 0.3) if self.pose else 0.0, False

        d, y, t = self.pose
        if self.sans_vue > PERDU_MAX and d > MARQUEUR_PROCHE or self.duree > 60:
            return self._rate()
        if d < 0.20 and (abs(y) > TOLERANCE_Y or abs(t) > TOLERANCE_THETA):
            return self._rate()                                  # mal placé : reculer vaut mieux que forcer
        if laser <= CONTACT:
            self._debut("fini" if d < 0.15 else "echec")         # contact loin de la station : c'est un obstacle
            return 0.0, 0.0, False
        if d < -0.05:
            return self._rate()
        proche = d < 0.40
        v = V_FINALE if proche else V_APPROCHE
        cap_voulu = -borner(3.0 * y, 0.6)
        return v, borner(2.0 * (cap_voulu - t), W_MAX), proche
