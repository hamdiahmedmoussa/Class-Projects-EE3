"""LE LIEN AVEC LE NAVIGATEUR : un tout petit serveur WebSocket (norme RFC 6455), sans rien à installer.

Deux protections :
  - il n'écoute que sur ce PC (127.0.0.1) ;
  - il vérifie l'ORIGINE : un autre site ouvert dans le navigateur ne peut pas commander le drone.
"""
from __future__ import annotations

import asyncio
import base64
import hashlib

ORIGINES = {f"http://{h}:{p}" for h in ("localhost", "127.0.0.1") for p in (5173, 4173)}      # npm run dev, npm run preview
CLE = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
TAILLE_MAX = 4096


class Refus(Exception):
    pass


async def accueillir(lecteur: asyncio.StreamReader, ecrivain: asyncio.StreamWriter) -> None:
    """Poignée de main. Lève Refus si ce n'est pas notre page."""
    brut = await asyncio.wait_for(lecteur.readuntil(b"\r\n\r\n"), 5)
    lignes = brut.decode("latin-1").split("\r\n")
    entetes = {n.strip().lower(): v.strip() for n, _, v in (ligne.partition(":") for ligne in lignes[1:] if ligne)}
    cle = entetes.get("sec-websocket-key")
    if entetes.get("origin") not in ORIGINES or entetes.get("upgrade", "").lower() != "websocket" or not cle:
        ecrivain.write(b"HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n")
        await ecrivain.drain()
        raise Refus(entetes.get("origin", "origine inconnue"))
    accord = base64.b64encode(hashlib.sha1((cle + CLE).encode()).digest()).decode()
    ecrivain.write(f"HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: {accord}\r\n\r\n".encode())
    await ecrivain.drain()


def trame(contenu: bytes, code: int = 1) -> bytes:
    n = len(contenu)
    return bytes([0x80 | code]) + (bytes([n]) if n < 126 else bytes([126]) + n.to_bytes(2, "big")) + contenu


async def lire_message(lecteur: asyncio.StreamReader, ecrivain: asyncio.StreamWriter) -> str | None:
    """Le prochain texte, ou None quand la page se ferme."""
    while True:
        a, b = await lecteur.readexactly(2)
        code, n = a & 0x0F, b & 0x7F
        if n == 126:
            n = int.from_bytes(await lecteur.readexactly(2), "big")
        if not a & 0x80 or not b & 0x80 or n > TAILLE_MAX:           # coupé en morceaux, non masqué ou trop long
            raise ValueError("trame WebSocket refusée")
        masque = await lecteur.readexactly(4)
        contenu = bytes(o ^ masque[i % 4] for i, o in enumerate(await lecteur.readexactly(n)))
        if code == 1:
            return contenu.decode("utf-8")
        if code == 8:
            ecrivain.write(trame(contenu[:2], 8))
            return None
        if code == 9:
            ecrivain.write(trame(contenu, 10))
