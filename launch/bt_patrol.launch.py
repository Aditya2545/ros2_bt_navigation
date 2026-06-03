from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg = get_package_share_directory("ros2_bt_navigation")
    return LaunchDescription([
        Node(
            package="ros2_bt_navigation",
            executable="bt_navigator",
            name="bt_navigator",
            output="screen",
            parameters=[
                os.path.join(pkg, "config", "waypoints.yaml"),
                {"use_sim_time": True,
                 "bt_xml_path": os.path.join(
                     pkg, "behavior_trees", "patrol_bt.xml")},
            ]
        ),
        Node(
            package="ros2_bt_navigation",
            executable="mission_logger.py",
            name="mission_logger",
            output="screen",
            parameters=[{"use_sim_time": True}]
        )
    ])
