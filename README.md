# ros2_bt_navigation

Autonomous multi-waypoint patrol robot using ROS 2 Humble, Nav2, and custom
C++ Behavior Tree nodes (BehaviorTree.CPP v4). Simulated on TurtleBot3 in Gazebo.


## Demo


> Robot navigating waypoints autonomously using Nav2 and custom Behavior Tree nodes.
> Left: Gazebo simulation | Right: RViz2 showing map and planned path

## Features
- Custom C++ BT nodes: PatrolWaypoint, CheckBattery (BehaviorTree.CPP v4)
- Nav2 NavigateToPose action client with Fallback recovery
- Mission event logging to CSV via Python subscriber node
- SLAM-built map with AMCL localization
- GitHub Actions CI

## Requirements
- Ubuntu 22.04 + ROS 2 Humble
- ros-humble-navigation2, ros-humble-turtlebot3, ros-humble-slam-toolbox
- BehaviorTree.CPP v4 (built from source)

## License
MIT
