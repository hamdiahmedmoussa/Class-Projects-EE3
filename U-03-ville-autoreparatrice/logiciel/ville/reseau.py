"""
LE RÉSEAU DE LA VILLE, SIMULÉ (aucun matériel nécessaire)

    Poste A ─[K1]─ Q1 ─[K2]─ Q2 ─[K3]─ Q3 ─[K4]─ Q4 ─[K5]─ Poste B        K3 est ouvert en temps normal.

Trois automates, comme sur la maquette : A (K1, K2), B (K5, K4), C (K3). Chacun mesure ses courants et ses tensions,
et répond en Modbus. Les disjoncteurs K1 et K5 se protègent SEULS, sans le réseau informatique.
Les mêmes règles sont écrites en C++ pour l'ESP32 : firmware/automate-poste/poste_ville.h.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "labo-ot"))
from modbus import (ADRESSE_ILLEGALE, ECRIRE_BOBINE, ECRIRE_REGISTRE, FONCTION_ILLEGALE, LIRE_BOBINES, LIRE_ENTREES,  # noqa: E402
                    LIRE_REGISTRES, VALEUR_ILLEGALE, ErreurModbus, Requete, encoder_reponse, reponse_exception)

ORGANES = ["K1", "K2", "K3", "K4", "K5"]
QUARTIERS = ["Q1", "Q2", "Q3", "Q4"]
NOMS = {"Q1": "Hôpital", "Q2": "Quartier résidentiel", "Q3": "Zone portuaire", "Q4": "Centre-ville"}
NOEUDS = ["A", *QUARTIERS, "B"]                 # l'organe numéro i relie NOEUDS[i] et NOEUDS[i + 1]
AUTOMATES = {"A": ["K1", "K2"], "B": ["K5", "K4"], "C": ["K3"]}
NORMAL = {"K1": True, "K2": True, "K3": False, "K4": True, "K5": True}

CHARGE_MA, DEFAUT_MA, TENSION_MV = 200, 2300, 12000        # docs/calculs.md
SEUIL_MA, TEMPO_MS = 1200, 500
SOUS_TENSION_MV = 6000


def relies(fermes: dict[str, bool], source: str) -> list[str]:
    """Les quartiers reliés à un poste, du plus proche au plus loin."""
    ordre = range(5) if source == "A" else range(4, -1, -1)
    trouves = []
    for i in ordre:
        if not fermes[ORGANES[i]]:
            break
        n = NOEUDS[i + 1] if source == "A" else NOEUDS[i]
        if n in ("A", "B"):
            break
        trouves.append(n)
    return trouves


def en_parallele(fermes: dict[str, bool]) -> bool:
    return all(fermes.values())


class Automate:
    """Un poste : deux organes au plus. organe 0 de A et de B = disjoncteur, avec sa protection."""

    def __init__(self, nom: str) -> None:
        self.nom, self.organes = nom, AUTOMATES[nom]
        self.disjoncteur = nom != "C"
        self.fermes = [NORMAL[k] for k in self.organes]
        self.registres = [SEUIL_MA, TEMPO_MS]
        self.courants, self.tensions = [0, 0], [0, 0]
        self.vus, self.suite = [False, False], [0, 0]       # défaut vu ; mesures de suite au-dessus du seuil
        self.verrouille, self.declenchements = False, 0
        self.attente_ms = -1                                # avant le réenclenchement ; -1 = aucun prévu
        self.surveillance_ms = 0                            # juste après une fermeture : le prochain défaut verrouille
        self.en_panne = False                               # pour les essais : ne répond plus

    # ---------- Toutes les millisecondes ----------
    def etape(self) -> None:
        for i in range(len(self.organes)):
            self.suite[i] = self.suite[i] + 1 if abs(self.courants[i]) > self.registres[0] else 0
            if self.suite[i] >= 3:
                self.vus[i] = True
        if not self.disjoncteur:
            return
        if self.fermes[0] and self.suite[0] >= 3:
            self.fermes[0] = False
            self.suite[0] = 0
            self.declenchements = (self.declenchements + 1) & 0xFFFF
            if self.surveillance_ms > 0:                    # déjà refermé une fois : le défaut est permanent
                self.verrouille, self.surveillance_ms = True, 0
            else:
                self.attente_ms = self.registres[1]
            return
        if self.attente_ms > 0:
            self.attente_ms -= 1
            if self.attente_ms == 0:
                self.attente_ms, self.fermes[0], self.surveillance_ms = -1, True, 2000
        elif self.surveillance_ms > 0:
            self.surveillance_ms -= 1
            if self.surveillance_ms == 0:                   # le défaut était fugitif : on oublie
                self.vus = [False, False]

    # ---------- Les manœuvres : la SEULE fonction qui commande un organe ----------
    def manoeuvrer(self, i: int, fermer: bool) -> str | None:
        """None si la manœuvre est faite, sinon la raison du refus."""
        if fermer == self.fermes[i] and not (i == 0 and self.disjoncteur):
            return None
        breaker = i == 0 and self.disjoncteur
        if not fermer:
            if not breaker and abs(self.courants[i]) > 1000:
                return "un interrupteur ne coupe pas un courant de défaut"
            self.fermes[i] = False
            if breaker:
                self.attente_ms, self.surveillance_ms = -1, 0
            return None
        if self.fermes[i]:
            return None
        if breaker:
            if self.tensions[0] > SOUS_TENSION_MV:
                return "le quartier est déjà alimenté par l'autre poste"
            if self.verrouille and self.fermes[1]:
                return "disjoncteur verrouillé : isoler d'abord le défaut"
            self.verrouille, self.attente_ms, self.surveillance_ms = False, -1, 2000
        elif min(self.tensions) > SOUS_TENSION_MV:
            return "les deux côtés sont sous tension"
        self.fermes[i] = True
        self.suite[i] = 0
        return None

    # ---------- Modbus (même interface que labo-ot/automate.py) ----------
    def entrees(self) -> list[int]:
        bits = self.vus[0] | self.vus[1] << 1 | self.verrouille << 4
        return [c & 0xFFFF for c in self.courants] + self.tensions + [bits, self.declenchements]

    def traiter(self, req: Requete) -> bytes:
        if self.en_panne:
            raise ConnectionError
        try:
            return encoder_reponse(req, self._executer(req))
        except ErreurModbus as e:
            return reponse_exception(req.transaction, req.unite, req.fonction, e.code)

    def _executer(self, req: Requete) -> bytes:
        f, a, q = req.fonction, req.adresse, req.quantite
        if f == LIRE_BOBINES:
            bits = [*self.fermes, *([False] * (2 - len(self.fermes))), False]
            if a + q > 3:
                raise ErreurModbus("adresse inexistante", ADRESSE_ILLEGALE)
            return bytes([1, sum(b << i for i, b in enumerate(bits[a:a + q]))])
        if f in (LIRE_REGISTRES, LIRE_ENTREES):
            liste = self.registres if f == LIRE_REGISTRES else self.entrees()
            if a + q > len(liste):
                raise ErreurModbus("adresse inexistante", ADRESSE_ILLEGALE)
            return bytes([2 * q]) + struct.pack(f">{q}H", *liste[a:a + q])
        if f == ECRIRE_BOBINE:
            if a == 2:
                self.vus = [False, False]
            elif a < len(self.organes):
                if self.manoeuvrer(a, bool(req.valeurs[0])):
                    raise ErreurModbus("manœuvre refusée", VALEUR_ILLEGALE)
            else:
                raise ErreurModbus("adresse inexistante", ADRESSE_ILLEGALE)
            return struct.pack(">HH", a, 0xFF00 if req.valeurs[0] else 0)
        if f == ECRIRE_REGISTRE:
            if a > 1:
                raise ErreurModbus("adresse inexistante", ADRESSE_ILLEGALE)
            mini, maxi = ((1000, 1500), (300, 2000))[a]
            if not mini <= req.valeurs[0] <= maxi:
                raise ErreurModbus("réglage dangereux", VALEUR_ILLEGALE)
            self.registres[a] = req.valeurs[0]
            return struct.pack(">HH", a, req.valeurs[0])
        raise ErreurModbus("fonction non prise en charge", FONCTION_ILLEGALE)   # pas d'écriture multiple, et pas de bobine « défaut »


class Ville:
    """Les trois automates et le réseau électrique qui les relie."""

    def __init__(self) -> None:
        self.automates = {n: Automate(n) for n in AUTOMATES}
        self.defaut: str | None = None                      # quartier en défaut (interrupteur PHYSIQUE de la maquette)
        self.fugitif_ms = 0
        self.t_ms = 0
        self.parallele = False                              # ne doit JAMAIS devenir vrai
        self.calculer()

    def fermes(self) -> dict[str, bool]:
        return {k: self.automates[n].fermes[i] for n, ks in AUTOMATES.items() for i, k in enumerate(ks)}

    def alimentes(self) -> list[str]:
        f = self.fermes()
        return sorted(set(relies(f, "A")) | set(relies(f, "B")))

    def creer_defaut(self, quartier: str, duree_ms: int = 0) -> None:
        """duree_ms = 0 : permanent."""
        self.defaut, self.fugitif_ms = quartier, duree_ms

    def calculer(self) -> None:
        """Courants (positifs de A vers B) et tensions de chaque nœud."""
        f = self.fermes()
        if en_parallele(f):
            self.parallele = True
        courants = dict.fromkeys(ORGANES, 0)
        tensions = {n: 0 for n in NOEUDS}
        for source, signe in (("A", 1), ("B", -1)):
            quartiers = relies(f, source)
            premier = 0 if source == "A" else 4
            for rang, q in enumerate(quartiers):
                aval = quartiers[rang:]
                organe = ORGANES[premier + rang if source == "A" else premier - rang]
                courants[organe] += signe * (CHARGE_MA * len(aval) + (DEFAUT_MA if self.defaut in aval else 0))
                tensions[q] = TENSION_MV - 150 * (rang + 1) - (1000 if self.defaut in quartiers else 0)
        for a in self.automates.values():
            a.courants = [courants[k] for k in a.organes] + [0] * (2 - len(a.organes))
        self.automates["A"].tensions = [tensions["Q1"], tensions["Q2"]]
        self.automates["B"].tensions = [tensions["Q4"], tensions["Q3"]]
        self.automates["C"].tensions = [tensions["Q2"], tensions["Q3"]]

    def avancer(self, ms: int) -> None:
        for _ in range(ms):
            self.t_ms += 1
            if self.fugitif_ms > 0:
                self.fugitif_ms -= 1
                if self.fugitif_ms == 0:
                    self.defaut = None
            self.calculer()
            for a in self.automates.values():
                a.etape()
        self.calculer()
