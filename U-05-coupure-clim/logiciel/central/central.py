"""
TOUTES LES SALLES SUR UNE PAGE (projet U-05, étape 10)

Ce programme interroge chaque boîtier toutes les 10 s (sa page /etat, avec son mot de passe) et affiche toutes les salles.
Les boîtiers ne changent pas : aucune nouvelle porte à protéger de leur côté.

    1. copier salles.exemple.json en salles.json (jamais publié : il contient les mots de passe), et le remplir ;
    2. python central.py          puis ouvrir http://127.0.0.1:8090

La page n'est visible que depuis ce PC. Python 3 seul suffit. Chaque jour, une ligne par salle est ajoutée à historique.csv.
"""
from __future__ import annotations

import csv
import datetime
import json
import sys
import threading
import time
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ICI = Path(__file__).resolve().parent
PORT, PERIODE_S, MUETTE_S = 8090, 10, 60
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def lire_boitier(salle: dict, delai: float = 5) -> dict:
    """Digest : le mot de passe ne circule pas en clair."""
    mots = urllib.request.HTTPPasswordMgrWithDefaultRealm()
    mots.add_password(None, salle["adresse"], salle["utilisateur"], salle["mot_de_passe"])
    ouvreur = urllib.request.build_opener(urllib.request.ProxyHandler({}), urllib.request.HTTPDigestAuthHandler(mots))
    with ouvreur.open(salle["adresse"].rstrip("/") + "/etat", timeout=delai) as r:
        return json.loads(r.read(20000))


def kwh(secondes: float, m: dict) -> float:
    return secondes / 3600 * m["puissanceClim"] * m["taux"] / 1000


def resumer(nom: str, m: dict | None, vue_il_y_a: float | None) -> dict:
    """Ce que la page affiche pour une salle. m : dernier état reçu, None si jamais vue."""
    if m is None or vue_il_y_a is None:
        return {"nom": nom, "etat": "muette", "texte": "Le boîtier n'a jamais répondu", "kwh": 0.0, "fdj": 0.0, "vide_h": 0.0}
    mois = m["mois"][0]
    e = kwh(mois["evite"], m)
    r = {"nom": m.get("salle") or nom, "kwh": e, "fdj": e * m["prix"], "vide_h": mois["vide"] / 3600, "temperature": m["temperature"], "observation": m["observation"]}
    if vue_il_y_a > MUETTE_S:
        return {**r, "etat": "muette", "texte": f"Ne répond plus depuis {round(vue_il_y_a / 60)} min"}
    if m["alerte"]:
        return {**r, "etat": "alerte", "texte": "La clim tourne, mais la salle reste très chaude"}
    if not m["allumee"]:
        return {**r, "etat": "eteinte", "texte": "Clim éteinte" + (", quelqu'un est là" if m["presence"] else ", salle vide")}
    if not m["presence"]:
        return {**r, "etat": "vide", "texte": f"Clim allumée, personne depuis {m['sansPresence']} min"}
    return {**r, "etat": "occupee", "texte": f"Clim à {m['consigne']} °C, salle occupée"}


class Central:
    def __init__(self, salles: list[dict], lire=lire_boitier, horloge=time.monotonic, historique: Path = ICI / "historique.csv") -> None:
        self.salles, self.lire, self.horloge, self.historique = salles, lire, horloge, historique
        self.etats: dict[str, tuple[dict, float]] = {}
        self.jour_ecrit: str | None = None

    def relever(self) -> None:
        def une(s: dict) -> None:
            try:
                m = self.lire(s)
                resumer(s["nom"], m, 0)                     # un état incomplet est refusé ici, pas pendant l'affichage
                self.etats[s["nom"]] = (m, self.horloge())
            except Exception as e:                          # une salle en panne ne doit jamais arrêter les autres
                print(f"{s['nom']} : {type(e).__name__}")
        with ThreadPoolExecutor(8) as p:
            list(p.map(une, self.salles))

    def resume(self) -> dict:
        lignes = []
        for s in self.salles:
            m, quand = self.etats.get(s["nom"], (None, None))
            lignes.append(resumer(s["nom"], m, None if quand is None else self.horloge() - quand))
        ordre = {"alerte": 0, "vide": 1, "muette": 2, "occupee": 3, "eteinte": 4}
        lignes.sort(key=lambda x: (ordre[x["etat"]], x["nom"]))
        return {"salles": lignes, "kwh": sum(x["kwh"] for x in lignes), "fdj": sum(x["fdj"] for x in lignes)}

    def ecrire_jour(self, jour: str) -> bool:
        """Une fois par jour : le cumul du mois de chaque salle."""
        if self.jour_ecrit == jour or not self.etats:
            return False
        nouveau = not self.historique.exists()
        with self.historique.open("a", encoding="utf-8-sig" if nouveau else "utf-8", newline="") as f:
            w = csv.writer(f, delimiter=";")
            if nouveau:
                w.writerow(["date", "salle", "h_allumee_mois", "h_salle_vide_mois", "h_evitees_mois", "kWh_evites_mois", "FDJ_evites_mois"])
            for nom, (m, _) in sorted(self.etats.items()):
                x = m["mois"][0]
                e = kwh(x["evite"], m)
                w.writerow([jour, m.get("salle") or nom, *(f"{v:.1f}".replace(".", ",") for v in (x["allumee"] / 3600, x["vide"] / 3600, x["evite"] / 3600, e, e * m["prix"]))])
        self.jour_ecrit = jour
        return True


def servir(c: Central, port: int = PORT) -> ThreadingHTTPServer:
    class Reponses(BaseHTTPRequestHandler):
        def do_GET(self) -> None:
            if self.path == "/":
                corps, type_ = (ICI / "central.html").read_bytes(), "text/html; charset=utf-8"
            elif self.path == "/etat":
                corps, type_ = json.dumps(c.resume(), ensure_ascii=False).encode(), "application/json"
            else:
                self.send_error(404)
                return
            self.send_response(200)
            self.send_header("Content-Type", type_)
            self.send_header("Content-Length", str(len(corps)))
            self.end_headers()
            self.wfile.write(corps)

        def log_message(self, *_: object) -> None:
            pass

    s = ThreadingHTTPServer(("127.0.0.1", port), Reponses)
    threading.Thread(target=s.serve_forever, daemon=True).start()
    return s


if __name__ == "__main__":
    fichier = ICI / "salles.json"
    if not fichier.exists():
        sys.exit("Copie d'abord salles.exemple.json en salles.json, puis remplis-le.")
    central = Central(json.loads(fichier.read_text(encoding="utf-8")))
    servir(central)
    print(f"{len(central.salles)} salles. Ouvre http://127.0.0.1:{PORT} (Ctrl+C pour arrêter)")
    try:
        while True:
            central.relever()
            maintenant = datetime.datetime.now()
            if maintenant.hour >= 20:                       # le soir, après les cours
                central.ecrire_jour(maintenant.strftime("%Y-%m-%d"))
            time.sleep(PERIODE_S)
    except KeyboardInterrupt:
        pass
