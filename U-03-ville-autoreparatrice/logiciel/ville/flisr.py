"""
LA LOGIQUE DE RÉTABLISSEMENT (pure : aucun réseau, aucune attente ; testée dans tests/test_flisr.py)
En anglais, on l'appelle FLISR : trouver le défaut, l'isoler, réalimenter les autres.

    localiser()        quel quartier est en défaut ?
    plan_retablir()    quelles manœuvres, et dans quel ordre ?
    plan_retour()      revenir au réseau normal, une fois la réparation faite
"""
from __future__ import annotations

from dataclasses import dataclass

from reseau import NOEUDS, NORMAL, ORGANES, QUARTIERS, en_parallele, relies


@dataclass(frozen=True)
class Manoeuvre:
    organe: str
    fermer: bool

    def __str__(self) -> str:
        return f"{'fermer' if self.fermer else 'ouvrir'} {self.organe}"


def voisins(quartier: str) -> tuple[str, str]:
    """Les deux organes qui encadrent un quartier."""
    i = NOEUDS.index(quartier)
    return ORGANES[i - 1], ORGANES[i]


def localiser(source: str, vus: set[str], fermes: dict[str, bool]) -> str | None:
    """
    Le défaut est entre le dernier organe qui l'a vu et le premier qui ne l'a pas vu, en partant du poste qui a déclenché.
    fermes : l'état AVANT le déclenchement. None si les indications se contredisent : alors, on ne touche à rien.
    """
    chaine = ORGANES if source == "A" else ORGANES[::-1]
    noeuds = NOEUDS if source == "A" else NOEUDS[::-1]
    if chaine[0] not in vus:
        return None
    dernier = 0
    while dernier + 1 < 5 and chaine[dernier + 1] in vus:
        if not fermes[chaine[dernier + 1]]:
            return None                                     # un organe ouvert ne peut pas avoir vu passer le courant
        dernier += 1
    if any(k in vus for k in chaine[dernier + 1:]):
        return None                                         # un trou dans la chaîne : un capteur se trompe
    quartier = noeuds[dernier + 1]
    return quartier if quartier in QUARTIERS else None


def plan_retablir(fermes: dict[str, bool], isoles: set[str]) -> list[Manoeuvre]:
    """fermes : l'état actuel (le disjoncteur a déjà ouvert). isoles : tous les quartiers en défaut."""
    etat, plan = dict(fermes), []
    interdits = {k for q in isoles for k in voisins(q)}
    for k in ORGANES:                                       # 1. isoler
        if k in interdits and etat[k]:
            etat[k] = False
            plan.append(Manoeuvre(k, False))
    while True:                                             # 2. réalimenter, sans toucher au défaut ni mettre les postes en parallèle
        deja = set(relies(etat, "A")) | set(relies(etat, "B"))
        for k in ("K1", "K5", "K2", "K4", "K3"):            # le poste habituel d'abord, le point d'ouverture en dernier
            if etat[k] or k in interdits:
                continue
            essai = {**etat, k: True}
            if not en_parallele(essai) and (set(relies(essai, "A")) | set(relies(essai, "B"))) > deja:
                etat = essai
                plan.append(Manoeuvre(k, True))
                break
        else:
            return plan


def plan_retour(fermes: dict[str, bool]) -> list[Manoeuvre]:
    """Le défaut est réparé : rouvrir K3 d'abord (jamais les deux postes en parallèle), puis tout refermer depuis les postes."""
    plan = [Manoeuvre("K3", False)] if fermes["K3"] else []
    return plan + [Manoeuvre(k, True) for k in ("K1", "K2", "K5", "K4") if not fermes[k]]


def quartiers_attendus(isoles: set[str]) -> list[str]:
    return [q for q in QUARTIERS if q not in isoles]


assert not NORMAL["K3"]
