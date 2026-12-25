"""
ENREGISTREMENT GUIDÉ DES GESTES (essai E9 du projet E-03)

Le PC est branché sur la MAIN, jamais sur le brassard. Le brassard est en mode apprentissage (bouton 3 s).
L'écran annonce chaque geste ; les données sont étiquetées et rangées dans un fichier CSV.

    pip install pyserial
    python logiciel/enregistrer.py V01 --port COM5

V01 est un CODE de volontaire : jamais de nom. Les fichiers de signaux sont des données personnelles :
le dossier donnees/ n'est PAS publié (voir .gitignore).
"""
import argparse
import csv
import os
import random
import re
import sys
import time

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")

CONSIGNES = {"repos": "NE BOUGE PAS, bras détendu", "ouvrir": "OUVRE grand la main", "fermer": "FERME le poing", "pince": "PINCE pouce et index",
             "pointer": "POINTE avec l'index"}
TENUE_S, PAUSE_S = 3.0, 3.0
REACTION_S = 0.6          # début ignoré : le temps de réagir à la consigne


def decoder(ligne):
    """« APP;numero;qualite;v1…v12;rms1…rms3 » → (qualite, 12 valeurs), ou None si la ligne est autre chose ou coupée."""
    champs = ligne.strip().split(";")
    if len(champs) != 18 or champs[0] != "APP":
        return None
    try:
        return int(champs[2]), [float(x) for x in champs[3:15]]
    except ValueError:
        return None


def programme(gestes, repetitions, hasard):
    """Chaque répétition contient chaque geste une fois, dans un ordre tiré au hasard."""
    return [(r, g) for r in range(1, repetitions + 1) for g in hasard.sample(gestes, len(gestes))]


def main():
    a = argparse.ArgumentParser(description="Enregistrement guidé des gestes")
    a.add_argument("code", help="code du volontaire, par exemple V01 (jamais un nom)")
    a.add_argument("--port", required=True, help="port série de la MAIN, par exemple COM5")
    a.add_argument("--repetitions", type=int, default=10)
    a.add_argument("--gestes", nargs="+", choices=list(CONSIGNES), default=list(CONSIGNES))
    o = a.parse_args()
    if not re.fullmatch(r"V\d{2,3}", o.code):
        sys.exit("Le code doit être V suivi de 2 ou 3 chiffres (V01). Jamais de nom.")
    try:
        import serial
    except ImportError:
        sys.exit("Il manque pyserial : pip install pyserial")

    print("Le brassard est-il sur sa BATTERIE, sans aucun câble ? L'essai E1 est-il réussi ? Entrée pour confirmer, Ctrl+C pour arrêter.")
    input()
    dossier = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "donnees")
    os.makedirs(dossier, exist_ok=True)
    chemin = os.path.join(dossier, f"{o.code}_{time.strftime('%Y-%m-%d_%H%M')}.csv")
    with serial.Serial(o.port, 115200, timeout=0.1) as port, open(chemin, "w", encoding="utf-8", newline="") as f:
        sortie = csv.writer(f, delimiter=";")
        sortie.writerow(["geste", "repetition", "qualite"] + [f"v{j}" for j in range(1, 13)])

        def ecouter(duree, geste=None, repetition=None):
            """Lit le port pendant « duree » secondes ; enregistre si un geste est donné."""
            fin, n, douteux = time.monotonic() + duree, 0, 0
            while time.monotonic() < fin:
                d = decoder(port.readline().decode("utf-8", errors="replace"))
                if d and geste:
                    n += 1
                    douteux += bool(d[0] & 15)
                    sortie.writerow([geste, repetition, d[0]] + d[1])
            return n, douteux

        port.reset_input_buffer()
        etapes = programme(o.gestes, o.repetitions, random.Random())
        for i, (r, g) in enumerate(etapes, 1):
            print(f"\n[{i}/{len(etapes)}]  prépare-toi : {CONSIGNES[g]}")
            ecouter(PAUSE_S)
            print(f"        >>>  {CONSIGNES[g]}  <<<", flush=True)
            ecouter(REACTION_S)
            n, douteux = ecouter(TENUE_S - REACTION_S, g, r)
            print("        relâche.")
            if n == 0:
                print("        ⚠️ Aucune donnée : brassard en mode apprentissage ? bon port ?")
            elif douteux > n / 4:
                print(f"        ⚠️ Contact douteux sur {douteux} fenêtres sur {n} : vérifier les électrodes.")
    print(f"\nFichier : {os.path.normpath(chemin)}\nEnsuite : python logiciel/entrainer.py \"{os.path.normpath(chemin)}\"")


if __name__ == "__main__":
    main()
