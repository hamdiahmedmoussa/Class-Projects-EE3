"""NŒUD « camera » : trouve le marqueur ArUco de la station et donne sa position par rapport à l'avant du robot.

La caméra doit être étalonnée (damier, outil camera_calibration) : sans fichier d'étalonnage, le nœud refuse de démarrer.
"""
from __future__ import annotations

import json
import math

import cv2
import numpy as np

TAILLE = 0.15               # m, côté du carré noir imprimé
NUMERO = 0                  # marqueur n° 0 du dictionnaire 4×4


def vue_du_marqueur(image, matrice, distorsion, recul: float, taille: float = TAILLE) -> tuple[float, float, float] | None:
    """(devant, gauche, angle du robot). recul : distance entre la caméra et l'avant du robot."""
    dictionnaire = cv2.aruco.getPredefinedDictionary(cv2.aruco.DICT_4X4_50)
    if hasattr(cv2.aruco, "ArucoDetector"):                    # OpenCV 4.7 et plus
        coins, numeros, _ = cv2.aruco.ArucoDetector(dictionnaire, cv2.aruco.DetectorParameters()).detectMarkers(image)
    else:                                                      # OpenCV 4.6, celui d'Ubuntu 24.04
        coins, numeros, _ = cv2.aruco.detectMarkers(image, dictionnaire, parameters=cv2.aruco.DetectorParameters_create())
    for c, n in zip(coins, numeros if numeros is not None else []):
        if int(np.ravel(n)[0]) != NUMERO:
            continue
        m = taille / 2
        objet = np.array([[-m, m, 0], [m, m, 0], [m, -m, 0], [-m, -m, 0]], np.float32)
        ok, r, t = cv2.solvePnP(objet, c.reshape(4, 2), matrice, distorsion, flags=cv2.SOLVEPNP_IPPE_SQUARE)
        if ok:
            vers_mur = -cv2.Rodrigues(r)[0][:, 2]              # l'axe z du marqueur sort du mur
            return float(t[2, 0]) - recul, -float(t[0, 0]), math.atan2(vers_mur[0], vers_mur[2])
    return None


def main() -> None:
    import rclpy
    from rclpy.node import Node
    from std_msgs.msg import String

    rclpy.init()
    noeud = Node("camera")
    etalonnage = noeud.declare_parameter("etalonnage", "").value
    recul = noeud.declare_parameter("recul", 0.05).value
    f = cv2.FileStorage(etalonnage, cv2.FILE_STORAGE_READ) if etalonnage else None
    if f is None or not f.isOpened():
        noeud.get_logger().fatal("Caméra non étalonnée : donner le paramètre « etalonnage » (fichier YAML de camera_calibration).")
        raise SystemExit(1)
    matrice, distorsion = f.getNode("camera_matrix").mat(), f.getNode("distortion_coefficients").mat()
    source = cv2.VideoCapture(noeud.declare_parameter("source", 0).value)
    source.set(cv2.CAP_PROP_BUFFERSIZE, 1)                     # toujours l'image la plus récente
    sortie = noeud.create_publisher(String, "robot/marqueur", 10)
    try:
        while rclpy.ok():
            ok, image = source.read()
            vue = vue_du_marqueur(image, matrice, distorsion, recul) if ok else None
            if vue:
                sortie.publish(String(data=json.dumps(vue)))
            rclpy.spin_once(noeud, timeout_sec=0 if ok else 0.5)
    except KeyboardInterrupt:
        pass
    finally:
        source.release()
        noeud.destroy_node()
        rclpy.try_shutdown()
