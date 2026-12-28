"""
LES RÈGLES DU PARE-FEU DE LA VILLE (logique pure, testée dans tests/test_ville.py)

Le pare-feu du laboratoire limite tout le monde à 6 écritures par minute : il bloquerait l'auto-réparation.
Ici, chaque source a ses propres droits. Dernière barrière : l'automate refuse lui-même les manœuvres dangereuses.
"""
from __future__ import annotations

from collections import deque

import reseau  # noqa: F401  (ajoute le dossier labo-ot au chemin)
from modbus import ECRIRE_BOBINE, ECRIRE_REGISTRE, LIRE_BOBINES, LIRE_ENTREES, LIRE_REGISTRES, Requete
from regles import Decision

SUPERVISION, CONTROLEUR = "127.0.0.2", "127.0.0.3"
LECTURES = {LIRE_BOBINES, LIRE_REGISTRES, LIRE_ENTREES}
SEUILS = {0: (1000, 1500, "mA"), 1: (300, 2000, "ms")}      # seuil de protection, attente avant réenclenchement


class GardienVille:
    """Un gardien par automate. organes : combien d'organes cet automate commande (1 ou 2).
    ouvertures : liste partagée par les gardiens de toute la ville, pour que la limite vaille pour la ville entière."""

    def __init__(self, organes: int, controleur: str = CONTROLEUR, supervision: str = SUPERVISION, ouvertures: deque[float] | None = None) -> None:
        self.organes, self.controleur, self.supervision = organes, controleur, supervision
        self.passees: dict[str, deque[float]] = {"ouverture": ouvertures if ouvertures is not None else deque()}

    def _trop(self, cle: str, maintenant: float, maximum: int, duree: float) -> bool:
        d = self.passees.setdefault(cle, deque())
        while d and maintenant - d[0] > duree:
            d.popleft()
        if len(d) >= maximum:
            return True
        d.append(maintenant)
        return False

    def examiner(self, req: Requete, ip: str, maintenant: float) -> Decision:
        if req.fonction in LECTURES:
            return Decision(True, "lecture")
        if req.fonction not in (ECRIRE_BOBINE, ECRIRE_REGISTRE):
            return Decision(False, f"fonction {req.fonction} interdite : une seule manœuvre par commande")
        if ip not in (self.controleur, self.supervision):
            return Decision(False, f"écriture depuis {ip}, source inconnue")

        if req.fonction == ECRIRE_REGISTRE:
            if ip != self.supervision:
                return Decision(False, "le contrôleur ne change jamais un réglage de protection")
            if req.adresse not in SEUILS:
                return Decision(False, f"registre {req.adresse} non modifiable")
            mini, maxi, unite = SEUILS[req.adresse]
            if not mini <= req.valeurs[0] <= maxi:
                return Decision(False, f"réglage {req.valeurs[0]} {unite} hors de la plage {mini}-{maxi}")
        elif req.adresse != 2 and req.adresse >= self.organes:
            return Decision(False, f"organe {req.adresse} inexistant")

        if ip == self.controleur:
            if self._trop("controleur", maintenant, 8, 10):
                return Decision(False, "plus de 8 manœuvres en 10 s : ce n'est pas un rétablissement")
            return Decision(True, "manœuvre du contrôleur")
        if req.fonction == ECRIRE_BOBINE and req.adresse != 2 and not req.valeurs[0] and self._trop("ouverture", maintenant, 1, 60):
            return Decision(False, "deuxième ouverture en une minute dans la ville")
        if self._trop("supervision", maintenant, 6, 60):
            return Decision(False, "trop d'écritures en une minute")
        return Decision(True, "écriture conforme")
