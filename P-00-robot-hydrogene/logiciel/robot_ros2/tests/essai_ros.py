"""Les vrais nœuds ROS 2, avec de faux ESP32 (ports série virtuels) et une fausse navigation.
À lancer sous Linux après « colcon build » et « source install/setup.bash » :  python3 tests/essai_ros.py
"""
import json
import math
import multiprocessing
import os
import pty
import signal
import subprocess
import threading
import time
import tty

import cv2
import numpy as np
import rclpy
from geometry_msgs.msg import TransformStamped, Twist
from nav2_msgs.action import NavigateToPose
from nav_msgs.msg import Odometry
from rclpy.action import ActionServer
from rclpy.executors import MultiThreadedExecutor
from rclpy.node import Node
from std_msgs.msg import String
from tf2_ros import StaticTransformBroadcaster

from robot_p00.camera import NUMERO, TAILLE, vue_du_marqueur
from robot_p00.trames import ouvrir, trame


def essai_camera():
    """Une image du marqueur calculée pour une position connue : la fonction doit retrouver cette position."""
    k = np.array([[900.0, 0, 640], [0, 900, 360], [0, 0, 1]])
    dessin = cv2.copyMakeBorder((getattr(cv2.aruco, "generateImageMarker", None) or cv2.aruco.drawMarker)(cv2.aruco.getPredefinedDictionary(cv2.aruco.DICT_4X4_50), NUMERO, 400), 100, 100, 100, 100, cv2.BORDER_CONSTANT, value=255)
    for devant, gauche, theta in ((1.2, 0.1, 0.2), (0.6, -0.05, -0.15), (1.5, 0.0, 0.0)):
        m = TAILLE / 2 * 1.5                                                 # le dessin a une marge blanche
        # Dans le repère de la caméra (x à droite, z devant), le mur est tourné de theta vers la droite.
        droite, haut = np.array([math.cos(theta), 0, -math.sin(theta)]), np.array([0, -1.0, 0])
        centre = np.array([-gauche, 0, devant])
        coins = [centre + a * m * droite + b * m * haut for a, b in ((-1, 1), (1, 1), (1, -1), (-1, -1))]
        pixels = np.array([(k @ (c / c[2]))[:2] for c in coins], np.float32)
        h = cv2.getPerspectiveTransform(np.array([[0, 0], [600, 0], [600, 600], [0, 600]], np.float32), pixels)
        image = cv2.warpPerspective(dessin, h, (1280, 720), borderValue=200)
        vu = vue_du_marqueur(image, k, np.zeros(5), 0.0)
        assert vu and abs(vu[0] - devant) < 0.03 and abs(vu[1] - gauche) < 0.01 and abs(vu[2] - theta) < 0.08, (vu, (devant, gauche, theta))
    print("Caméra : position du marqueur retrouvée.")


class FausseCarte:
    """Un faux ESP32 : un port série virtuel."""

    def __init__(self):
        self.maitre, esclave = pty.openpty()
        tty.setraw(esclave)
        self.chemin = os.ttyname(esclave)
        os.set_blocking(self.maitre, False)
        self.tampon, self.recus = b"", []

    def lire(self):
        try:
            self.tampon += os.read(self.maitre, 65536)
        except BlockingIOError:
            pass
        *lignes, self.tampon = self.tampon.split(b"\n")
        return [c for c in (ouvrir(x.decode()) for x in lignes) if c]

    def envoyer(self, contenu):
        os.write(self.maitre, trame(contenu))


def vivre(cartes, reglages, recus):
    """Les faux ESP32, dans un PROCESSUS à part, comme de vraies cartes : ROS occupé ne doit pas les faire taire."""
    cap, rotation, avant = 0.0, 0.0, time.monotonic()
    while True:
        ici = time.monotonic()
        if ici - avant > 0.5:
            print(f"BANC : les fausses cartes se sont tues {ici - avant:.1f} s", flush=True)
        cap, avant = cap + rotation * (ici - avant), ici
        for nom, c in cartes.items():
            lues = c.lire()
            if lues:
                recus.put((nom, lues))
            for x in lues:
                if nom == "roues" and x[0] == "V":
                    rotation = float(x[2])
        # Une personne à 3 m devant, un peu à gauche ; le robot tourne quand on le lui demande.
        geste, numero, cause = reglages
        d = [math.hypot(3 + s * 0.2 * math.sin(cap), 0.5 - s * 0.2 * math.cos(cap)) for s in (1, -1)]
        cartes["balises"].envoyer(f"G,{geste},{numero},0.02,{d[0]:.2f},{d[1]:.2f}")
        cartes["roues"].envoyer(f"O,0.000,0.000,{cap:.4f},0.000,0.000,3.00,3.00,{cause},0")
        cartes["energie"].envoyer("E,3,0,0,1,60.00,80.0,1,177.4,13.20,0.40,28.0,6.0,2.5,2.5,48.0")
        time.sleep(0.05)


class Banc(Node):
    def __init__(self, cartes, reglages, recus):
        super().__init__("banc")
        self.cartes, self.reglages, self.recus = cartes, reglages, recus
        self.etat, self.odom, self.buts = {}, 0, 0
        self.create_subscription(String, "robot/etat", lambda m: setattr(self, "etat", json.loads(m.data)), 10)
        self.create_subscription(Odometry, "odom", lambda m: setattr(self, "odom", self.odom + 1), 10)
        self.ordre = self.create_publisher(String, "robot/ordre", 10)
        self.vitesse = self.create_publisher(Twist, "cmd_vel", 10)
        self.tf = StaticTransformBroadcaster(self)
        t = TransformStamped()
        t.header.frame_id, t.child_frame_id = "map", "odom"
        t.transform.rotation.w = 1.0
        self.tf.sendTransform(t)
        self.navigation = ActionServer(self, NavigateToPose, "navigate_to_pose", self.naviguer)

    def ranger(self):
        """Ce que les cartes ont reçu du robot."""
        while not self.recus.empty():
            nom, lues = self.recus.get()
            self.cartes[nom].recus += lues

    def naviguer(self, but):
        self.buts += 1
        for _ in range(20):
            m = Twist()
            m.linear.x = 0.45
            self.vitesse.publish(m)
            time.sleep(0.05)
        but.succeed()
        return NavigateToPose.Result()


def main():
    essai_camera()
    cartes = {n: FausseCarte() for n in ("roues", "energie", "bras_g", "bras_d", "balises")}
    ctx = multiprocessing.get_context("fork")
    reglages, recus = ctx.Array("i", [0, 0, 0]), ctx.Queue()        # geste, numéro du geste, cause d'arrêt des roues
    ctx.Process(target=vivre, args=(cartes, reglages, recus), daemon=True).start()
    rclpy.init()
    banc = Banc(cartes, reglages, recus)
    ex = MultiThreadedExecutor(4)
    ex.add_node(banc)
    threading.Thread(target=ex.spin, daemon=True).start()
    parametres = [a for n, c in banc.cartes.items() for a in ("-p", f"port_{n}:={c.chemin}")]
    noeuds = [subprocess.Popen(["ros2", "run", "robot_p00", "pont", "--ros-args", *parametres], start_new_session=True), subprocess.Popen(["ros2", "run", "robot_p00", "chef"], start_new_session=True)]

    def attendre(condition, quoi, duree=20):
        fin = time.time() + duree
        while time.time() < fin:
            time.sleep(0.05)
            banc.ranger()
            if condition():
                print("OK :", quoi)
                return
        raise SystemExit(f"ECHEC : {quoi} (état {banc.etat})")

    def vitesses():
        return [float(c[1]) for c in banc.cartes["roues"].recus if c[0] == "V"]

    try:
        attendre(lambda: banc.etat.get("etat") == "attente" and banc.odom > 5, "les nœuds démarrent, la position est publiée")
        attendre(lambda: len(vitesses()) > 5 and not any(vitesses()), "au repos, vitesse nulle demandée")
        reglages[:2] = [1, 1]
        attendre(lambda: banc.etat.get("etat") == "venir", "le geste « viens » est compris")
        attendre(lambda: banc.buts >= 1, "le robot a trouvé le gant et part vers lui", 40)
        attendre(lambda: 0.3 in vitesses(), "vers une personne, il ne dépasse pas 0,3 m/s")
        assert 0.45 not in vitesses()
        reglages[:2] = [2, 2]
        attendre(lambda: banc.etat.get("etat") == "attente", "main grande ouverte : il s'arrête")
        banc.buts = 0
        time.sleep(1)
        banc.ordre.publish(String(data="mission 2,0,0; n'importe quoi"))
        banc.ordre.publish(String(data="mission 2,0,0; 3,0,0"))
        attendre(lambda: banc.etat.get("etat") == "mission" and banc.buts >= 1, "la mission part")
        attendre(lambda: 0.45 in vitesses(), "la vitesse de la navigation arrive aux roues")
        attendre(lambda: any(c == ["P", "1"] for c in banc.cartes["energie"].recus), "la pile est demandée")
        attendre(lambda: banc.etat.get("etat") == "accostage", "points visités, retour, accostage")
        attendre(lambda: any(c[0] == "V" and abs(float(c[2])) > 0.3 for c in banc.cartes["roues"].recus), "le robot cherche le marqueur")
        reglages[2] = 2
        attendre(lambda: banc.etat.get("etat") == "urgence", "l'arrêt d'urgence des roues arrête la mission")
        banc.ranger()
        for c in banc.cartes.values():
            c.recus.clear()
        attendre(lambda: len(vitesses()) > 10, "les roues reçoivent encore des ordres")
        assert not any(vitesses()[2:]), "le robot devait rester immobile"
        attendre(lambda: any(c == ["P", "0"] for c in banc.cartes["energie"].recus), "la pile est arrêtée")
        print("ROS 2 : tous les essais passent.")
    finally:
        for n in noeuds:
            os.killpg(n.pid, signal.SIGTERM)                 # « ros2 run » ET le nœud qu'il a lancé
        for n in noeuds:
            n.wait(10)
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()
