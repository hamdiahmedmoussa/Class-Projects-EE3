"""NŒUD « pont » : relie ROS 2 aux quatre ESP32 (roues, énergie, bras gauche, bras droit) par USB.

Il ne décide rien. Sans ordre récent du chef de mission, il demande une vitesse nulle ; les ESP32 ont en plus leurs propres sécurités.
"""
from __future__ import annotations

import json
import math
import time

import rclpy
import serial
from geometry_msgs.msg import TransformStamped, Twist
from nav_msgs.msg import Odometry
from rclpy.node import Node
from std_msgs.msg import String
from tf2_ros import TransformBroadcaster

from . import trames

VITESSE_MAX, ROTATION_MAX = 0.5, 1.0
ORDRE_PERIME, ACTION_PERIMEE = 0.3, 1.0


class Port:
    """Un ESP32. Débranché, il est rouvert toutes les 2 secondes."""

    def __init__(self, nom: str, chemin: str):
        self.nom, self.chemin, self.s, self.tampon, self.essai = nom, chemin, None, b"", 0.0

    def ecrire(self, donnees: bytes) -> None:
        if self.s:
            try:
                self.s.write(donnees)
            except (serial.SerialException, OSError):
                self.fermer()

    def fermer(self) -> None:
        if self.s:
            self.s.close()
        self.s, self.tampon = None, b""

    def lignes(self) -> list[str]:
        if not self.s:
            if time.monotonic() - self.essai < 2:
                return []
            self.essai = time.monotonic()
            try:
                self.s = serial.Serial(self.chemin, 115200, timeout=0, write_timeout=0.1)
            except (serial.SerialException, OSError):
                return []
        try:
            self.tampon = (self.tampon + self.s.read(4096))[-8192:]
        except (serial.SerialException, OSError):
            self.fermer()
            return []
        *lignes, self.tampon = self.tampon.split(b"\n")
        return [x.decode("ascii", "replace") for x in lignes]


class Pont(Node):
    def __init__(self):
        super().__init__("pont")
        self.ports = {n: Port(n, self.declare_parameter(f"port_{n}", f"/dev/robot_{n}").value) for n in ("roues", "energie", "bras_g", "bras_d", "balises")}
        self.odom = self.create_publisher(Odometry, "odom", 10)
        self.situation = self.create_publisher(String, "robot/situation", 10)
        self.tf = TransformBroadcaster(self)
        self.create_subscription(Twist, "cmd_vel", self.sur_vitesse, 10)
        self.create_subscription(String, "robot/action", self.sur_action, 10)
        self.roues = self.energie = self.gant = None
        self.gant_a = 0.0
        self.bras = {"G": None, "D": None}
        self.recu = {"roues": 0.0, "energie": 0.0}
        self.vitesse, self.vitesse_a = (0.0, 0.0), 0.0
        self.action, self.action_a = {"mode": "stop"}, 0.0
        self.pile_a = 0.0
        self.lu_a = time.monotonic()
        self.attente = {"G": 0.0, "D": 0.0}                     # un bras n'est « arrivé » qu'après avoir reçu l'ordre
        self.create_timer(0.02, self.lire)
        self.create_timer(0.05, self.commander)
        self.create_timer(0.1, self.publier)

    def sur_vitesse(self, m: Twist) -> None:
        self.vitesse, self.vitesse_a = (m.linear.x, m.angular.z), time.monotonic()

    def sur_action(self, m: String) -> None:
        a = json.loads(m.data)
        self.action, self.action_a = a, time.monotonic()
        if a.get("figer"):
            for n in ("bras_g", "bras_d"):
                self.ports[n].ecrire(trames.trame("S"))
        if a.get("angles"):
            cote, angles = a["angles"]
            port = self.ports["bras_" + cote.lower()]
            port.ecrire(trames.trame("L"))                      # toujours lentement près d'une cartouche
            port.ecrire(trames.ordre_bras(angles))
            self.attente[cote] = time.monotonic()
        if a.get("litres") is not None:
            self.ports["energie"].ecrire(trames.ordre_litres(a["litres"]))

    def lire(self) -> None:
        ici = time.monotonic()
        if ici - self.lu_a > 0.5:
            self.get_logger().warning(f"Ordinateur trop lent : {ici - self.lu_a:.1f} s sans lire les cartes.")
        self.lu_a = ici
        for port in self.ports.values():
            for ligne in port.lignes():
                m = trames.lire(ligne)
                if isinstance(m, trames.Roues):
                    self.roues, self.recu["roues"] = m, time.monotonic()
                    self.publier_position(m)
                elif isinstance(m, trames.Energie):
                    self.energie, self.recu["energie"] = m, time.monotonic()
                elif isinstance(m, trames.Gant):
                    self.gant, self.gant_a = m, time.monotonic()
                elif isinstance(m, trames.Bras) and m.cote in self.bras:
                    self.bras[m.cote] = m

    def publier_position(self, r: trames.Roues) -> None:
        if not all(map(math.isfinite, (r.x, r.y, r.cap, r.vitesse, r.rotation))):
            return
        o = Odometry()
        o.header.stamp = self.get_clock().now().to_msg()
        o.header.frame_id, o.child_frame_id = "odom", "base_link"
        o.pose.pose.position.x, o.pose.pose.position.y = r.x, r.y
        o.pose.pose.orientation.z, o.pose.pose.orientation.w = math.sin(r.cap / 2), math.cos(r.cap / 2)
        o.twist.twist.linear.x, o.twist.twist.angular.z = r.vitesse, r.rotation
        self.odom.publish(o)
        t = TransformStamped()
        t.header, t.child_frame_id = o.header, "base_link"
        t.transform.translation.x, t.transform.translation.y = r.x, r.y
        t.transform.rotation = o.pose.pose.orientation
        self.tf.sendTransform(t)

    def commander(self) -> None:
        ici = time.monotonic()
        a = self.action if ici - self.action_a < ACTION_PERIMEE else {"mode": "stop"}
        v, w, accostage = 0.0, 0.0, False
        if a["mode"] == "direct":
            v, w, accostage = a["vitesse"]
        elif a["mode"] == "navigation" and ici - self.vitesse_a < ORDRE_PERIME:
            v, w = self.vitesse
        if not (math.isfinite(v) and math.isfinite(w)):
            v = w = 0.0
        limite = min(VITESSE_MAX, a.get("vitesse_max") or VITESSE_MAX)
        self.ports["roues"].ecrire(trames.ordre_vitesse(max(-limite, min(limite, v)), max(-ROTATION_MAX, min(ROTATION_MAX, w)), accostage))
        if ici - self.pile_a >= 1:
            self.pile_a = ici
            self.ports["energie"].ecrire(trames.ordre_pile(bool(a.get("pile", False))))

    def publier(self) -> None:
        ici = time.monotonic()
        d = {"age_roues": ici - self.recu["roues"], "age_energie": ici - self.recu["energie"]}
        if self.roues:
            d.update(cause_roues=self.roues.cause, v=self.roues.vitesse, w=self.roues.rotation, avant=self.roues.avant, arriere=self.roues.arriere)
        if self.energie:
            d.update(pile_etat=self.energie.etat, pile_cause=self.energie.cause, litres=self.energie.litres, reste_wh=self.energie.wh)
        if self.gant:
            g = self.gant
            d.update(geste=g.geste, numero_geste=g.numero, age_gant=g.age + ici - self.gant_a, distances=(g.gauche, g.droite))
        d["bras"] = {c: {"arrive": bool(b and b.arrive and ici - self.attente[c] > 0.5), "w": getattr(self.energie, f"bras_{c.lower()}_w", 0.0)} for c, b in self.bras.items()}
        self.situation.publish(String(data=json.dumps(d)))


def main() -> None:
    rclpy.init()
    noeud = Pont()
    try:
        rclpy.spin(noeud)
    except KeyboardInterrupt:
        pass
    finally:
        noeud.ports["roues"].ecrire(trames.ordre_vitesse(0, 0, False))
        noeud.destroy_node()
        rclpy.try_shutdown()
