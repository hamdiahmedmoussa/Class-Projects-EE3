from setuptools import setup

setup(
    name="robot_p00",
    version="0.1.0",
    packages=["robot_p00"],
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/robot_p00"]),
        ("share/robot_p00", ["package.xml"]),
        ("share/robot_p00/launch", ["launch/robot.launch.py"]),
        ("share/robot_p00/config", ["config/positions.json"]),
    ],
    install_requires=["setuptools"],
    entry_points={"console_scripts": ["pont = robot_p00.pont:main", "chef = robot_p00.chef:main", "camera = robot_p00.camera:main"]},
)
