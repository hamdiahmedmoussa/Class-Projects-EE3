"""LA PASSERELLE : relie la page « Drone piloté par les gestes » à un vrai DJI Tello.

    python passerelle.py                  # faux drone, pour s'entraîner : aucun danger
    python passerelle.py --voler          # vrai Tello : connecter d'abord le PC au Wi-Fi du drone (TELLO-XXXXXX)

Dans cette fenêtre :  A = autoriser UN décollage    Échap = atterrir    Échap une 2e fois = couper les moteurs (il TOMBE)
Python 3.10 ou plus, aucune bibliothèque à installer. Toutes les règles de sécurité sont dans regles.py.
"""
from __future__ import annotations

import argparse
import asyncio
import csv
import json
import sys
import threading
import time
from collections import deque
from datetime import datetime
from pathlib import Path

import faux_tello
from lien_web import Refus, accueillir, lire_message, trame
from regles import VITESSE_INTERDITE, VITESSE_MAX, Pilote, lire_commande, lire_etat

TELLO = "192.168.10.1"
PORT_ORDRES, PORT_ETAT, PORT_WEB = 8889, 8890, 8765
ENTETE = ["heure", "numero", "geste_navigateur_ms", "recu_ms", "envoye_ms", "phase", "lateral", "vertical", "ordre", "batterie", "hauteur_cm", "message"]


class Passerelle:
    def __init__(self, pilote: Pilote, drone=(TELLO, PORT_ORDRES), port_etat=PORT_ETAT, port_web=PORT_WEB, dossier: Path | None = None):
        self.pilote, self.drone, self.port_etat, self.port_web = pilote, drone, port_etat, port_web
        self.connecte = False
        self.navigateur: asyncio.StreamWriter | None = None
        self.numero = -1
        self.recu_mur = 0.0                                          # heure d'arrivée du dernier message (horloge du PC)
        self.jetes = 0
        self.attentes: deque[str] = deque()
        self.dossier = dossier
        self.fichier = self.table = None
        self._dernier_message = ""
        self._dernier_affiche = ""

    # ------------------------------------------------------------------ drone (UDP)
    def ordre(self, texte: str) -> None:
        if not texte.startswith("rc ") and texte != "emergency":
            self.attentes.append(texte)
        self.udp.sendto(texte.encode(), self.drone)

    def reponse_drone(self, texte: str) -> None:
        ordre = self.attentes.popleft() if self.attentes else ""
        ok = texte.strip().lower() == "ok"
        if ordre == "command" and ok:
            self.connecte = True
        self.pilote.reponse(ordre, ok, time.monotonic())

    def etat_drone(self, texte: str) -> None:
        etat = lire_etat(texte, time.monotonic())
        if etat:
            self.pilote.etat = etat

    # ------------------------------------------------------------------ navigateur (WebSocket)
    async def client(self, lecteur, ecrivain) -> None:
        try:
            await accueillir(lecteur, ecrivain)
            if self.navigateur:                                      # une seule page aux commandes
                ecrivain.write(trame(b"\x03\xf0", 8))
                return
            self.navigateur, self.numero = ecrivain, -1
            print("Page connectée.")
            while (texte := await lire_message(lecteur, ecrivain)) is not None:
                maintenant = time.time()
                try:
                    commande = lire_commande(texte, maintenant, self.numero)
                except ValueError:
                    self.jetes += 1
                    continue
                self.numero = commande.numero
                self.recu_mur = maintenant
                self.pilote.recevoir(commande, time.monotonic())
        except Refus as e:
            print(f"Connexion refusée : {e}")
        except (asyncio.IncompleteReadError, asyncio.LimitOverrunError, asyncio.TimeoutError, ConnectionError, ValueError, UnicodeDecodeError):
            pass                                                     # page fermée ou message anormal : le silence fera atterrir
        finally:
            if self.navigateur is ecrivain:
                self.navigateur = None
                print("Page déconnectée.")
            ecrivain.close()

    def informer(self) -> None:
        p = self.pilote
        if not self.navigateur or self.navigateur.is_closing() or self.navigateur.transport.get_write_buffer_size() > 20000:
            return
        frais = time.monotonic() - p.etat.recu < 3
        self.navigateur.write(trame(json.dumps({"phase": p.phase, "batterie": p.etat.batterie if frais else None, "hauteur": p.etat.hauteur if frais else None,
                                                "message": p.message, "autorise": p.autorise, "simulation": p.permanente}).encode()))

    # ------------------------------------------------------------------ boucle : 20 fois par seconde
    def journaliser(self, ordre: str, maintenant: float) -> None:
        p, c = self.pilote, self.pilote.commande
        if not self.table or (p.phase == "pose" and p.message == self._dernier_message and not ordre):
            return
        self._dernier_message = p.message
        self.table.writerow([datetime.fromtimestamp(maintenant).isoformat(timespec="milliseconds"), c.numero if c else "", round(c.heure * 1000) if c else "",
                             round(self.recu_mur * 1000) if c else "", round(maintenant * 1000), p.phase, c.lateral if c else "", c.vertical if c else "", ordre,
                             p.etat.batterie, p.etat.hauteur, p.message])

    async def boucle(self) -> None:
        n = 0
        while True:
            if not self.connecte:
                if n % 20 == 0:
                    self.attentes.clear()
                    self.ordre("command")                            # met le Tello en mode « commandes »
            else:
                ordres = self.pilote.avancer(time.monotonic())
                for o in ordres:
                    self.ordre(o)
                self.journaliser(" + ".join(ordres), time.time())
            if n % 2 == 0:
                self.informer()
            if self.pilote.message != self._dernier_affiche:
                self._dernier_affiche = self.pilote.message
                print(self._dernier_affiche)
            n += 1
            await asyncio.sleep(0.05)

    async def demarrer(self) -> None:
        passerelle = self

        class Ordres(asyncio.DatagramProtocol):
            def datagram_received(self, donnees, adresse):
                if adresse[0] == passerelle.drone[0]:
                    passerelle.reponse_drone(donnees.decode(errors="replace"))

        class Etat(asyncio.DatagramProtocol):
            def datagram_received(self, donnees, adresse):
                if adresse[0] == passerelle.drone[0]:
                    passerelle.etat_drone(donnees.decode(errors="replace"))

        b = asyncio.get_running_loop()
        local = "127.0.0.1" if self.drone[0].startswith("127.") else "0.0.0.0"
        self.udp, _ = await b.create_datagram_endpoint(Ordres, local_addr=(local, 0 if local.startswith("127.") else PORT_ORDRES))
        self.udp_etat, _ = await b.create_datagram_endpoint(Etat, local_addr=(local, self.port_etat))
        self.web = await asyncio.start_server(self.client, "127.0.0.1", self.port_web, limit=8192)
        if self.dossier:
            self.dossier.mkdir(exist_ok=True)
            self.fichier = open(self.dossier / f"vol-{datetime.now():%Y%m%d-%H%M%S}.csv", "w", newline="", encoding="utf-8")
            self.table = csv.writer(self.fichier, delimiter=";")
            self.table.writerow(ENTETE)
        self.tache = b.create_task(self.boucle())

    async def arreter(self) -> None:
        """Jamais quitter en laissant le drone en l'air."""
        if self.pilote.phase != "pose" and not self.tache.done():
            print("Atterrissage avant de quitter…")
            self.pilote._echap = True
            fin = time.time() + 12
            while self.pilote.phase != "pose" and time.time() < fin:
                await asyncio.sleep(0.05)
        self.tache.cancel()
        if self.pilote.phase != "pose":
            for _ in range(3):
                self.udp.sendto(b"land", self.drone)
                await asyncio.sleep(0.1)
        self.web.close()
        if self.navigateur:
            self.navigateur.close()
        self.udp.close()
        self.udp_etat.close()
        if self.fichier:
            self.fichier.close()


def ecouter_clavier(boucle: asyncio.AbstractEventLoop, pilote: Pilote) -> None:
    """Dans son propre fil : une touche est prise tout de suite, même si le reste est occupé."""
    def touche(t: str) -> None:
        if t in ("a", "A"):
            boucle.call_soon_threadsafe(lambda: pilote.autoriser(time.monotonic()))
        elif t == "\x1b":
            boucle.call_soon_threadsafe(pilote.echap)

    if sys.platform == "win32":
        import msvcrt
        while True:
            touche(msvcrt.getwch())
    import termios
    import tty
    avant = termios.tcgetattr(sys.stdin)
    try:
        tty.setcbreak(sys.stdin)
        while t := sys.stdin.read(1):
            touche(t)
    finally:
        termios.tcsetattr(sys.stdin, termios.TCSADRAIN, avant)


async def principal(a) -> None:
    pilote = Pilote(a.vitesse, autorisation_permanente=not a.voler)
    faux = None
    if a.voler:
        p = Passerelle(pilote, dossier=Path(__file__).parent / "journaux")
        print(f"VRAI DRONE, vitesse limitée à {pilote.vitesse} %. Protège-hélices, lunettes, 2 m de distance, encadrant présent.")
        print("A = autoriser un décollage    Échap = atterrir    Échap 2 fois = couper les moteurs")
    else:
        faux = await faux_tello.demarrer(18889, 18890)
        p = Passerelle(pilote, ("127.0.0.1", 18889), 18890, dossier=Path(__file__).parent / "journaux")
        print("FAUX DRONE : rien ne vole. Pour le vrai Tello : python passerelle.py --voler")
    await p.demarrer()
    print("Dans la page du simulateur, cliquer sur « Relier la passerelle ». Ctrl+C pour quitter.")
    if sys.stdin and sys.stdin.isatty():
        threading.Thread(target=ecouter_clavier, args=(asyncio.get_running_loop(), pilote), daemon=True).start()
    try:
        await asyncio.shield(p.tache)
    finally:
        await asyncio.shield(p.arreter())
        if faux:
            faux.fermer()


if __name__ == "__main__":
    analyse = argparse.ArgumentParser(description="Relie les gestes au drone Tello.")
    analyse.add_argument("--voler", action="store_true", help="vrai Tello (sinon : faux drone)")
    analyse.add_argument("--vitesse", type=int, default=VITESSE_MAX, help=f"en %%, {VITESSE_MAX} au début, {VITESSE_INTERDITE} au plus")
    try:
        asyncio.run(principal(analyse.parse_args()))
    except KeyboardInterrupt:
        print("Terminé.")
