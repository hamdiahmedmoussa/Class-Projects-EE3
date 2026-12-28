"""
LA VILLE QUI SE RÉPARE SEULE : tout lancer d'un coup.

    python ville.py                     la ville simulée ; page http://127.0.0.1:8081 ; défauts au clavier
    python ville.py --essais            essais automatiques T2, T5, T6 et T7 sur la ville simulée, avec un tableau de résultats
    python ville.py --automates 192.168.4.11:502,192.168.4.12:502,192.168.4.13:502      la vraie maquette (A, B, C)

        page web ◄── contrôleur (127.0.0.3) ──► pare-feu (3 ports) ──► automates A, B, C

Au clavier (ville simulée) : 1 à 4 = défaut permanent dans le quartier ; f1 à f4 = défaut fugitif ; r = défaut réparé ;
n = revenir au réseau normal ; q = quitter. Sur la vraie maquette, le défaut se crée avec l'interrupteur PHYSIQUE, jamais ici.

⚠️ Les attaques de --essais ne visent que la ville simulée de ce PC.
"""
from __future__ import annotations

import argparse
import asyncio
import json
import statistics
import sys
import tempfile
import threading
import time
from collections import deque
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from reseau import AUTOMATES, NOMS, ORGANES, QUARTIERS, Ville  # d'abord : ajoute labo-ot au chemin
import automate as serveur_automate
import pare_feu
from client import ClientModbus
from controleur import Controleur, Etat
from modbus import ErreurModbus
from regles_ville import CONTROLEUR, SUPERVISION, GardienVille

PORT_PAGE = 8081
JOURNAL = Path(__file__).with_name("journal-pare-feu-ville.jsonl")
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")            # la console de Windows ne connaît pas toujours « → »


class Installation:
    """Automates (simulés ou vrais) + un pare-feu devant chacun, dans un fil d'exécution à part."""

    def __init__(self, vrais: list[tuple[str, int]] | None = None, journal: Path = JOURNAL) -> None:
        self.ville = None if vrais else Ville()
        self.directs: dict[str, tuple[str, int]] = dict(zip(AUTOMATES, vrais)) if vrais else {}
        self.ports: dict[str, int] = {}
        ouvertures: deque[float] = deque()                    # une seule limite d'ouvertures pour toute la ville
        self.journal, self.gardiens = journal, {n: GardienVille(len(ks), ouvertures=ouvertures) for n, ks in AUTOMATES.items()}
        self.boucle = asyncio.new_event_loop()
        prets = threading.Event()
        threading.Thread(target=lambda: (self.boucle.run_until_complete(self._demarrer(prets)), self.boucle.run_forever()), daemon=True).start()
        if not prets.wait(10):
            raise SystemExit("Le démarrage a échoué.")

    async def _demarrer(self, prets: threading.Event) -> None:
        if self.ville:
            for nom, a in self.ville.automates.items():
                s = await serveur_automate.servir(a, port=0)
                self.directs[nom] = ("127.0.0.1", s.sockets[0].getsockname()[1])
            self._vie = asyncio.ensure_future(self._vivre())
        for nom in AUTOMATES:
            s = await pare_feu.servir(self.gardiens[nom], port=0, automate=self.directs[nom], journal=self.journal)
            self.ports[nom] = s.sockets[0].getsockname()[1]
        prets.set()

    async def _vivre(self) -> None:
        debut, faits = time.monotonic(), 0
        while True:
            du = int((time.monotonic() - debut) * 1000)
            self.ville.avancer(min(du - faits, 200))        # PC très occupé : la ville ralentit au lieu de sauter
            faits = du
            await asyncio.sleep(0.005)

    def connecter(self, nom: str, source: str | None = CONTROLEUR) -> ClientModbus:
        return ClientModbus("127.0.0.1", self.ports[nom], source)


# ================== PAGE DE SUPERVISION ==================
class Supervision:
    def __init__(self, controleur: Controleur, simulee: bool) -> None:
        self.c, self.simulee, self.etat, self.demande = controleur, simulee, Etat(), threading.Event()
        self.journal: list[str] = []

    def noter(self, texte: str) -> None:
        ligne = f"{time.strftime('%H:%M:%S')}  {texte}"
        self.journal.insert(0, ligne)
        del self.journal[30:]
        print(ligne)

    def json(self) -> bytes:
        e = self.etat
        return json.dumps({"fermes": e.fermes, "vus": sorted(e.vus), "verrouilles": sorted(e.verrouilles), "alimentes": e.alimentes(), "courants": e.courants,
                           "noms": NOMS, "isoles": sorted(self.c.isoles), "alerte": self.c.alerte, "dernier": self.c.dernier, "journal": self.journal,
                           "simulee": self.simulee}, ensure_ascii=False).encode()

    def servir(self, port: int = PORT_PAGE) -> ThreadingHTTPServer:
        supervision, page = self, Path(__file__).with_name("ville.html")

        class Reponses(BaseHTTPRequestHandler):
            def _envoyer(self, code: int, type_: str, corps: bytes) -> None:
                self.send_response(code)
                self.send_header("Content-Type", type_)
                self.send_header("Content-Length", str(len(corps)))
                self.end_headers()
                self.wfile.write(corps)

            def do_GET(self) -> None:
                if self.path == "/":
                    self._envoyer(200, "text/html; charset=utf-8", page.read_bytes())
                elif self.path == "/etat":
                    self._envoyer(200, "application/json", supervision.json())
                else:
                    self._envoyer(404, "text/plain", b"")

            def do_POST(self) -> None:
                # L'en-tête prouve que la commande vient de notre page, pas d'un autre site ouvert dans le navigateur.
                if self.path != "/retour" or self.headers.get("X-Ville") != "1":
                    self._envoyer(403, "text/plain", b"")
                    return
                supervision.demande.set()
                self._envoyer(204, "text/plain", b"")

            def log_message(self, *_: object) -> None:
                pass

        s = ThreadingHTTPServer(("127.0.0.1", port), Reponses)
        threading.Thread(target=s.serve_forever, daemon=True).start()
        return s


def lancer(vrais: list[tuple[str, int]] | None) -> None:
    ici = Installation(vrais)
    c = Controleur(ici.connecter)
    page = Supervision(c, not vrais)
    c.noter = page.noter
    page.servir()
    print(f"Page de supervision : http://127.0.0.1:{PORT_PAGE}\n{__doc__.split('Au clavier')[0] if vrais else 'Au clavier : 1 à 4, f1 à f4, r, n, q'}")

    def surveiller() -> None:
        while True:
            debut = time.monotonic()
            if page.demande.is_set():
                page.demande.clear()
                c.retour_normal()
            page.etat = c.tour() or page.etat
            time.sleep(max(0.0, 0.2 - (time.monotonic() - debut)))

    threading.Thread(target=surveiller, daemon=True).start()
    while (t := input().strip().lower()) != "q":
        if t == "n":
            page.demande.set()
        elif ici.ville and t == "r":
            ici.ville.creer_defaut(None)
            page.noter("Le défaut est réparé (interrupteur rouvert)")
        elif ici.ville and t[-1:] in "1234" and t[:-1] in ("", "f") and t:
            ici.ville.creer_defaut(f"Q{t[-1]}", 200 if t[0] == "f" else 0)
            page.noter(f"Défaut {'fugitif' if t[0] == 'f' else 'permanent'} créé en Q{t[-1]}")
        else:
            print("1 à 4, f1 à f4, r, n, q")


# ================== ESSAIS AUTOMATIQUES (ville simulée) ==================
def essais() -> bool:
    ici = Installation(journal=Path(tempfile.mkdtemp()) / "journal.jsonl")
    v, ok = ici.ville, True
    c = Controleur(ici.connecter, noter=lambda _: None)

    def vivre(secondes: float, fini=lambda: False) -> None:
        fin = time.monotonic() + secondes
        while time.monotonic() < fin and not fini():
            debut = time.monotonic()
            c.tour()
            time.sleep(max(0.0, 0.2 - (time.monotonic() - debut)))

    print("T5 · Auto-réparation, à travers le pare-feu (5 essais par position)")
    vivre(1)
    for q in QUARTIERS:
        durees, justes = [], 0
        for _ in range(5):
            c.dernier = None
            v.creer_defaut(q)
            vivre(10, lambda: c.dernier is not None)
            r = c.dernier or {"duree": float("nan"), "quartiers": [], "manquants": QUARTIERS, "manoeuvres": []}
            justes += r["quartiers"] == [q] and not r["manquants"]
            durees.append(r["duree"])
            v.creer_defaut(None)
            justes -= not c.retour_normal()
            vivre(2.5)
            vider(ici)                                      # le pare-feu croit qu'une minute a passé entre deux essais
        ok &= justes == 5 and max(durees) <= 5
        print(f"  {q}  bon tronçon et quartiers sains réalimentés {justes}/5   durée moyenne {statistics.mean(durees):.2f} s, la plus longue {max(durees):.2f} s   ({', '.join(r['manoeuvres'])})")

    print("T6 · Défaut fugitif (200 ms)")
    v.creer_defaut("Q2", 200)
    c.dernier = None
    vivre(6)
    fugitif = c.dernier is None and v.alimentes() == QUARTIERS
    ok &= fugitif
    print(f"  {'✔' if fugitif else '✘'} le réenclenchement suffit, aucun organe isolé")

    print("T7 · Attaques à travers le pare-feu")
    ok &= attaques(ici)
    ok &= not v.parallele
    print(f"  {'✔' if not v.parallele else '✘'} les deux postes n'ont jamais été mis en parallèle")
    print("TOUT EST RÉUSSI" if ok else "!!! AU MOINS UN ESSAI A ÉCHOUÉ")
    return ok


def vider(ici: Installation) -> None:
    for g in ici.gardiens.values():
        g.passees.clear()


def attaques(ici: Installation) -> bool:
    v = ici.ville

    def bloque(nom: str, source: str | None, action) -> bool:
        client = ici.connecter(nom, source)
        try:
            action(client)
            return False
        except (ErreurModbus, OSError):
            return True
        finally:
            client.fermer()

    def refermer_sur_defaut() -> bool:
        v.creer_defaut("Q2")
        time.sleep(1.2)                                     # K1 verrouillé, défaut pas encore isolé
        r = bloque("A", CONTROLEUR, lambda c: c.ecrire_bobine(0, 1))
        v.creer_defaut(None)
        for nom, i, x in (("A", 1, 0), ("A", 0, 1), ("A", 1, 1), ("A", 2, 1)):
            time.sleep(0.05)
            c = ici.connecter(nom)
            c.ecrire_bobine(i, x)
            c.fermer()
        return r

    def mitrailler() -> bool:
        return sum(bloque("A", SUPERVISION, lambda c: c.ecrire_registre(1, 500)) for _ in range(30)) >= 24

    scenarios = [
        ("A1 écrire depuis une adresse inconnue", lambda: bloque("A", None, lambda c: c.ecrire_bobine(0, 0))),
        ("A2 abaisser le seuil de protection", lambda: bloque("A", None, lambda c: c.ecrire_registre(0, 10))),
        ("A3 ouvrir tous les organes en une commande", lambda: bloque("A", SUPERVISION, lambda c: c.ecrire_bobines(0, [0, 0]))),
        ("A4 fermer K3 avec les deux côtés sous tension", lambda: bloque("C", CONTROLEUR, lambda c: c.ecrire_bobine(0, 1))),
        ("A5 refermer un disjoncteur sur le défaut", refermer_sur_defaut),
        ("A6 se faire passer pour la supervision, puis A2", lambda: bloque("A", SUPERVISION, lambda c: c.ecrire_registre(0, 10))),
        ("A7 mitrailler des écritures (30 d'affilée)", mitrailler),
        ("A8 fonction inconnue (diagnostic)", lambda: bloque("A", None, _diagnostic)),
    ]
    tous = True
    for nom, essai in scenarios:
        vider(ici)
        r = essai()
        tous &= r
        print(f"  {'✔ bloqué ' if r else '✘ PASSÉ  '} {nom}")
    vider(ici)
    refuses = sum(bloque("A", SUPERVISION, lambda c, x=x: c.ecrire_registre(1, 500 + x)) or (vider(ici) or False) for x in range(50))
    tous &= refuses == 0
    print(f"  {'✔' if not refuses else '✘'} commandes normales bloquées par erreur : {refuses} sur 50")

    def temps(hote: str, port: int, source: str | None) -> float:
        c = ClientModbus(hote, port, source)
        debut = time.perf_counter()
        for _ in range(200):
            c.lire_mesures(0, 6)
        duree = (time.perf_counter() - debut) / 200 * 1000
        c.fermer()
        return duree

    direct, protege = temps(*ici.directs["A"], None), temps("127.0.0.1", ici.ports["A"], CONTROLEUR)
    print(f"    lecture directe {direct:.1f} ms ; à travers le pare-feu {protege:.1f} ms (sur ce PC, sans Wi-Fi)")
    return tous


def _diagnostic(c: ClientModbus) -> None:
    """Une trame que notre client refuse de fabriquer : fonction 8."""
    c.prise.sendall(b"\0\1\0\0\0\6\1\x08\0\0\0\0")
    r = c.prise.recv(260)
    if len(r) < 9 or r[7] & 0x80:
        raise ErreurModbus("refusé")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--essais", action="store_true")
    p.add_argument("--automates", help="adresse:port des automates A, B et C, séparés par des virgules")
    a = p.parse_args()
    if a.essais:
        sys.exit(0 if essais() else 1)
    adresses = [(h, int(x)) for h, _, x in (t.strip().rpartition(":") for t in a.automates.split(","))] if a.automates else None
    if adresses and len(adresses) != 3:
        sys.exit("Il faut trois adresses : A, B et C.")
    try:
        lancer(adresses)
    except (KeyboardInterrupt, EOFError):
        pass
