"""Lance le robot : ros2 launch robot_p00 robot.launch.py etalonnage:=/home/robot/camera.yaml

Le LiDAR (sujet /scan) et sa position sur le robot se lancent avec le paquet de son fabricant, À COMPLÉTER quand le modèle sera choisi.
"""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    def inclure(paquet, fichier, **arguments):
        return IncludeLaunchDescription(PythonLaunchDescriptionSource(PathJoinSubstitution([FindPackageShare(paquet), "launch", fichier])),
                                        launch_arguments={"use_sim_time": "false", **arguments}.items())

    return LaunchDescription([
        DeclareLaunchArgument("etalonnage", default_value="", description="Étalonnage de la caméra"),
        Node(package="robot_p00", executable="pont", output="screen"),
        Node(package="robot_p00", executable="chef", output="screen"),
        Node(package="robot_p00", executable="camera", output="screen", parameters=[{"etalonnage": LaunchConfiguration("etalonnage")}]),
        inclure("slam_toolbox", "online_async_launch.py"),
        inclure("nav2_bringup", "navigation_launch.py"),        # réglages par défaut de Nav2 : rayon et vitesses à régler à l'essai N1
    ])
