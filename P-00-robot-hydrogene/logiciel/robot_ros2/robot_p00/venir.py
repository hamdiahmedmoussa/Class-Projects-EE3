"""LE MODE « VIENS » : le robot rejoint la personne qui porte le gant, et s'arrête devant elle.

    CHERCHE (tourne sur place) ──► AVANCE (navigation, qui contourne les obstacles) ──► ARRIVÉ, à 1 m
    Main grande ouverte, signal perdu, trop de temps, pas de chemin : ARRÊT.

La navigation et les lasers évitent les obstacles. Ici, on décide seulement où aller et quand s'arrêter.
"""
from __future__ import annotations

import math

A_DISTANCE = 1.0                # m : où s'arrêter
ARRIVE = 1.25                   # m : assez près, on ne bouge plus
TROP_PRES = 0.8                 # m : arrêt immédiat, quoi que dise le calcul
ROTATION = 0.8                  # rad/s, pour chercher
TOUR = 2 * math.pi / ROTATION   # s : un tour complet, sinon l'avant et l'arrière se ressemblent
VITESSE = 0.3                   # m/s au plus vers une personne
SIGNAL_PERDU = 1.0              # s sans nouvelles du gant
DISTANCE_PERDUE = 2.0           # s sans mesure de distance
DUREE_MAX = 120.0
S_ELOIGNE = 1.0                 # m : la distance augmente au lieu de diminuer, le robot s'est trompé de côté
NOUVEAU_BUT = 0.5               # m : la personne s'est déplacée, on corrige le but
ESSAIS = 3


class Venir:
    """avancer() rend (but, vitesse directe). etat : cherche, avance, arrive, arret."""

    def __init__(self):
        self.etat, self.message = "cherche", "Je te cherche."
        self.duree = self.recherche = self.depuis_but = self.sans_distance = 0.0
        self.mini = math.inf                                         # plus petite distance vue depuis le départ
        self.oublier = False                                         # vrai un instant : le calcul de position doit repartir de zéro
        self.vise: tuple[float, float] | None = None
        self.essais = 0
        self.recentes: list[float] = []

    def _finir(self, etat: str, message: str):
        self.etat, self.message = etat, message
        return None, None

    def avancer(self, dt, x, y, position, distances, age_gant, stop, navigation):
        """position : (x, y, incertitude) du gant. Rend (but ou None, (v, w) ou None)."""
        self.duree += dt
        self.recherche += dt
        self.depuis_but += dt
        self.oublier = False
        if self.etat in ("arrive", "arret"):
            return None, None
        if stop:
            return self._finir("arret", "Arrêt demandé par le gant.")
        if age_gant > SIGNAL_PERDU:
            return self._finir("arret", "Signal du gant perdu.")
        lues = [d for d in distances if math.isfinite(d)]
        self.sans_distance = 0.0 if lues else self.sans_distance + dt
        if self.sans_distance > DISTANCE_PERDUE:
            return self._finir("arret", "Distance du gant perdue.")
        if self.duree > DUREE_MAX:
            return self._finir("arret", "Trop long : j'abandonne.")
        if lues:
            self.recentes = (self.recentes + [min(lues)])[-5:]
            mediane = sorted(self.recentes)[len(self.recentes) // 2]
            if min(lues) < TROP_PRES or len(self.recentes) == 5 and mediane <= ARRIVE:
                return self._finir("arrive", "Me voici.")
            if self.etat == "avance" and len(self.recentes) == 5:
                self.mini = min(self.mini, mediane)
                if mediane > self.mini + S_ELOIGNE:
                    self.etat, self.message, self.oublier = "cherche", "Je me suis trompé, je te cherche.", True
                    self.recherche, self.mini, self.vise, self.essais = 0.0, math.inf, None, 0
                    return None, (0.0, 0.0)

        if self.etat == "cherche":
            if position and self.recherche > TOUR and position[2] < 0.35 + 0.10 * math.hypot(position[0] - x, position[1] - y):
                self.etat, self.message = "avance", "J'arrive."
            else:
                return None, (0.0, ROTATION)
        dx, dy = position[0] - x, position[1] - y
        distance = math.hypot(dx, dy)
        deplace = self.vise is None or math.hypot(position[0] - self.vise[0], position[1] - self.vise[1]) > NOUVEAU_BUT
        if self.vise and navigation == "echec":
            self.essais += 1
            if self.essais >= ESSAIS:
                return self._finir("arret", "Je ne trouve pas de chemin jusqu'à toi.")
            deplace = True
        elif navigation == "arrive":                                  # au but, mais encore loin de la personne : position corrigée
            deplace = True
        if (deplace and self.depuis_but > 1.0) or self.vise is None:
            self.vise, self.depuis_but = (position[0], position[1]), 0.0
            k = max(0.0, distance - A_DISTANCE) / max(distance, 0.01)
            return (x + dx * k, y + dy * k, math.atan2(dy, dx)), None
        return None, None
