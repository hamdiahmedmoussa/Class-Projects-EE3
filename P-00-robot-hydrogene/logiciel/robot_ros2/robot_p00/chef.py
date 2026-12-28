"""NŒUD « chef » : la mission (mission.py), reliée à la navigation Nav2, à la caméra et au pont.

Ordres d'une personne, sur le sujet robot/ordre :
  ros2 topic pub --once robot/ordre std_msgs/String "data: 'mission 2,0,0; 2,3,1.57'"        (x, y, cap ; séparés par des ;)
  ros2 topic pub --once robot/ordre std_msgs/String "data: 'retour'"          ou 'reprendre' après une urgence, 'continuer', 'stop'
Avec le gant : pouce et auriculaire tendus pendant 1 s = « viens » ; main grande ouverte = « stop ».
"""
from __future__ import annotations

import json
import math
import time
from pathlib import Path

import rclpy
from action_msgs.msg import GoalStatus
from ament_index_python.packages import get_package_share_directory
from geometry_msgs.msg import PoseStamped
from nav2_msgs.action import ComputePathToPose, NavigateToPose
from rclpy.action import ActionClient
from rclpy.node import Node
from rclpy.time import Time
from std_msgs.msg import String
from tf2_ros import Buffer, TransformException, TransformListener

from .accostage import Vue
from .echange import Echange, charger_positions
from .gant import Localisateur
from .mission import Mission, Situation

PERIODE = 0.1


def lire_points(texte: str) -> list[tuple[float, float, float]]:
    points = [tuple(float(v) for v in p.split(",")) for p in texte.split(";") if p.strip()]
    if not points or any(len(p) != 3 or not all(map(math.isfinite, p)) for p in points):
        raise ValueError("format attendu : x,y,cap; x,y,cap")
    return points


class Chef(Node):
    def __init__(self):
        super().__init__("chef")
        station = tuple(self.declare_parameter("station", [0.0, 0.0, 0.0]).value)
        fichier = Path(self.declare_parameter("positions", str(Path(get_package_share_directory("robot_p00")) / "config" / "positions.json")).value)
        self.mission = Mission(station, lambda: Echange(charger_positions(fichier)))
        self.tf = Buffer()
        self.ecoute = TransformListener(self.tf, self)
        self.naviguer = ActionClient(self, NavigateToPose, "navigate_to_pose")
        self.calculer = ActionClient(self, ComputePathToPose, "compute_path_to_pose")
        self.action = self.create_publisher(String, "robot/action", 10)
        self.etat = self.create_publisher(String, "robot/etat", 10)
        self.create_subscription(String, "robot/situation", self.sur_situation, 10)
        self.create_subscription(String, "robot/marqueur", self.sur_marqueur, 10)
        self.create_subscription(String, "robot/ordre", self.sur_ordre, 10)
        self.donnees, self.donnees_a = {}, 0.0
        self.vue: Vue | None = None
        self.localisateur = Localisateur()
        self.navigation, self.but, self.numero = "libre", None, 0
        self.chemin, self.chemin_a = None, 0.0
        self.dernier = ("", "")
        self.avance_a = time.monotonic()
        self.create_timer(PERIODE, self.avancer)
        self.create_timer(5.0, self.demander_chemin)

    # ------------------------------------------------------------------ ce qui arrive
    def sur_situation(self, m: String) -> None:
        self.donnees, self.donnees_a = json.loads(m.data), time.monotonic()

    def sur_marqueur(self, m: String) -> None:
        self.vue = Vue(*json.loads(m.data))

    def sur_ordre(self, m: String) -> None:
        ordre, _, reste = m.data.strip().partition(" ")
        try:
            if ordre == "mission" and not self.mission.commencer(lire_points(reste)):
                self.get_logger().warning("Mission refusée : le robot n'est pas en attente.")
            elif ordre == "retour":
                self.mission.rentrer()
            elif ordre == "reprendre":
                self.mission.reprendre()
            elif ordre == "continuer":
                self.mission.continuer()
            elif ordre == "stop":
                self.mission.urgence("Arrêt demandé.")
            elif ordre != "mission":
                self.get_logger().warning(f"Ordre inconnu : {ordre}")
        except ValueError as e:
            self.get_logger().warning(f"Ordre refusé : {e}")

    # ------------------------------------------------------------------ navigation
    def pose(self, p) -> PoseStamped:
        m = PoseStamped()
        m.header.frame_id, m.header.stamp = "map", self.get_clock().now().to_msg()
        m.pose.position.x, m.pose.position.y = p[0], p[1]
        m.pose.orientation.z, m.pose.orientation.w = math.sin(p[2] / 2), math.cos(p[2] / 2)
        return m

    def partir(self, point) -> None:
        self.annuler()
        if not self.naviguer.server_is_ready():
            self.navigation = "echec"
            return
        self.navigation = "en_route"
        numero = self.numero

        def accepte(f):
            but = f.result()
            if numero != self.numero:                                    # annulé entre-temps
                if but.accepted:
                    but.cancel_goal_async()
                return
            if not but.accepted:
                self.navigation = "echec"
                return
            self.but = but
            but.get_result_async().add_done_callback(fini)

        def fini(f):
            if numero == self.numero:
                self.navigation = "arrive" if f.result().status == GoalStatus.STATUS_SUCCEEDED else "echec"

        self.naviguer.send_goal_async(NavigateToPose.Goal(pose=self.pose(point))).add_done_callback(accepte)

    def annuler(self) -> None:
        self.numero += 1
        if self.but and self.navigation == "en_route":
            self.but.cancel_goal_async()
        self.but, self.navigation = None, "libre"

    def demander_chemin(self) -> None:
        """Longueur du chemin vers la station, pour décider du retour."""
        if self.mission.etat != "mission" or not self.calculer.server_is_ready():
            return

        def recu(f):
            r = f.result()
            points = [p.pose.position for p in r.result.path.poses]
            if r.status == GoalStatus.STATUS_SUCCEEDED and len(points) > 1:
                self.chemin, self.chemin_a = sum(math.hypot(b.x - a.x, b.y - a.y) for a, b in zip(points, points[1:])), time.monotonic()

        self.calculer.send_goal_async(ComputePathToPose.Goal(goal=self.pose(self.mission.station), use_start=False)).add_done_callback(
            lambda f: f.result().accepted and f.result().get_result_async().add_done_callback(recu))

    # ------------------------------------------------------------------ 10 fois par seconde
    def avancer(self) -> None:
        ici = time.monotonic()
        if ici - self.avance_a > 0.5:                                   # pour comprendre une « liaison perdue » : l'ordinateur était-il en cause ?
            self.get_logger().warning(f"Ordinateur trop lent : {ici - self.avance_a:.1f} s sans calcul.")
        self.avance_a = ici
        d = dict(self.donnees)
        retard = ici - self.donnees_a
        bras = d.pop("bras", {}).get("D", {})
        s = Situation(PERIODE, vue=self.vue, navigation=self.navigation, bras_arrive=bras.get("arrive", False), bras_w=bras.get("w", 0.0),
                      chemin=self.chemin if ici - self.chemin_a < 15 else None, **d)
        s.distances = tuple(s.distances)
        s.age_gant += retard
        s.age_roues, s.age_energie = d.get("age_roues", math.inf) + retard, d.get("age_energie", math.inf) + retard
        self.vue = None
        try:
            t = self.tf.lookup_transform("map", "base_link", Time()).transform
            s.x, s.y = t.translation.x, t.translation.y
            if self.mission.etat == "venir":
                self.localisateur.mesurer(s.x, s.y, 2 * math.atan2(t.rotation.z, t.rotation.w), s.distances, PERIODE)
                s.gant = self.localisateur.position()
            else:
                self.localisateur.oublier()
        except TransformException:
            if self.mission.etat in ("mission", "retour", "venir"):
                self.mission.urgence("Position inconnue : la carte n'est pas prête.")
        a = self.mission.avancer(s)
        if a.arreter:
            self.annuler()
        if a.oublier_gant:
            self.localisateur.oublier()
        if a.aller:
            self.partir(a.aller)
        mode = "direct" if a.vitesse else "stop" if a.arreter or self.mission.etat in ("attente", "plein", "urgence", "accostage") else "navigation"
        nouvel_etat = (self.mission.etat, self.mission.message)
        self.action.publish(String(data=json.dumps({"mode": mode, "vitesse": a.vitesse, "pile": a.pile, "angles": a.bras.angles, "litres": a.bras.litres,
                                                    "figer": a.figer_bras and nouvel_etat != self.dernier, "vitesse_max": a.vitesse_max})))
        self.etat.publish(String(data=json.dumps({"etat": nouvel_etat[0], "message": nouvel_etat[1], "reste_wh": s.reste_wh, "litres": s.litres})))
        if nouvel_etat != self.dernier:
            self.dernier = nouvel_etat
            self.get_logger().info(f"{nouvel_etat[0].upper()} : {nouvel_etat[1]}")


def main() -> None:
    rclpy.init()
    noeud = Chef()
    try:
        rclpy.spin(noeud)
    except KeyboardInterrupt:
        pass
    finally:
        noeud.destroy_node()
        rclpy.try_shutdown()
