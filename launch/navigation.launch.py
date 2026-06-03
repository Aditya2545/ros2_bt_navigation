from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg = get_package_share_directory("ros2_bt_navigation")
    nav2_pkg = get_package_share_directory("nav2_bringup")
    map_arg = DeclareLaunchArgument("map",
        default_value=os.path.join(pkg, "maps", "patrol_world.yaml"))
    nav2 = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(nav2_pkg, "launch", "bringup_launch.py")),
        launch_arguments={
            "map": LaunchConfiguration("map"),
            "params_file": os.path.join(pkg, "config", "nav2_params.yaml"),
            "use_sim_time": "true",
        }.items()
    )
    return LaunchDescription([map_arg, nav2])
