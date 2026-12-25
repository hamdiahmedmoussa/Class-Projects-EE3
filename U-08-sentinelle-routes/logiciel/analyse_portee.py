"""
TABLEAU DE PORTÉE (essais T1 à T4 du projet U-08)

Lit la copie du Moniteur série de la carte qui écoute (lignes « PING;… ») et affiche, pour chaque
distance et chaque facteur d'étalement : taux de réception, RSSI et SNR moyens.

    python logiciel/analyse_portee.py mesures.txt

Python 3 seul suffit, aucune bibliothèque à installer.
"""
import math
import statistics
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def lire(lignes):
    """{(distance, sf): [(série, total, numéro, rssi, snr), …]}. Les autres lignes du Moniteur série sont ignorées."""
    groupes = {}
    for ligne in lignes:
        # Le Moniteur série peut ajouter une heure devant : on part du mot PING.
        debut = ligne.find("PING;")
        champs = ligne[debut:].strip().split(";") if debut >= 0 else []
        if len(champs) != 8:
            continue
        try:
            distance, sf, serie, total, numero = map(int, champs[1:6])
            rssi, snr = float(champs[6]), float(champs[7])
        except ValueError:
            continue
        groupes.setdefault((distance, sf), []).append((serie, total, numero, rssi, snr))
    return groupes


def intervalle(recus, envoyes):
    """Intervalle de confiance à 95 % sur le taux (Wilson) : 50 messages ne prouvent pas grand-chose de précis."""
    z = 1.96
    p = recus / envoyes
    centre = (p + z * z / (2 * envoyes)) / (1 + z * z / envoyes)
    demi = z / (1 + z * z / envoyes) * math.sqrt(p * (1 - p) / envoyes + z * z / (4 * envoyes * envoyes))
    return max(0.0, centre - demi), min(1.0, centre + demi)


def resumer(mesures):
    # Un message reçu deux fois ne compte qu'une fois ; « total » est annoncé par l'émetteur.
    recus = len({(serie, numero) for serie, _, numero, _, _ in mesures})
    envoyes = sum({serie: total for serie, total, *_ in mesures}.values())
    return recus, envoyes, statistics.fmean(m[3] for m in mesures), statistics.fmean(m[4] for m in mesures)


def tableau(groupes):
    if not groupes:
        return "Aucune ligne PING dans ce fichier."
    sortie = ["distance    SF   reçus/envoyés    taux   (95 %)          RSSI      SNR"]
    portee = {}
    for (distance, sf), mesures in sorted(groupes.items(), key=lambda x: (x[0][1], x[0][0])):
        recus, envoyes, rssi, snr = resumer(mesures)
        bas, haut = intervalle(recus, envoyes)
        sortie.append(f"{distance:6d} m  SF{sf:<2d}  {recus:5d} / {envoyes:<5d}  {100 * recus / envoyes:5.1f} %  "
                      f"({100 * bas:.0f} à {100 * haut:.0f} %)  {rssi:6.0f} dBm  {snr:5.1f} dB")
        if recus / envoyes >= 0.95:
            portee[sf] = max(portee.get(sf, 0), distance)
    sortie.append("")
    sortie += [f"SF{sf} : plus grande distance avec au moins 95 % de messages reçus : {d} m" for sf, d in sorted(portee.items())]
    sortie.append("Une distance où RIEN n'est reçu n'apparaît pas ici : la noter à la main.")
    return "\n".join(sortie)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("Usage : python analyse_portee.py mesures.txt")
    with open(sys.argv[1], encoding="utf-8", errors="replace") as fichier:
        print(tableau(lire(fichier)))
