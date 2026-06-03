from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg = get_package_share_directory("ros2_bt_navigation")
    tb3_gz = get_package_share_directory("turtlebot3_gazebo")
    world_file = os.path.join(pkg, "worlds", "patrol_world.world")
    return LaunchDescription([
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(tb3_gz, "launch", "empty_world.launch.py")),
            launch_arguments={
                "use_sim_time": "true",
                "world": world_file
            }.items()
        )
    ])
