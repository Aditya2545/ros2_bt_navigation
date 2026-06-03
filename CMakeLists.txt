cmake_minimum_required(VERSION 3.8)
project(ros2_bt_navigation)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(behaviortree_cpp REQUIRED)

include_directories(bt_nodes/include)

add_executable(bt_navigator
  bt_nodes/src/bt_navigator_node.cpp
  bt_nodes/src/patrol_waypoint.cpp
  bt_nodes/src/check_battery.cpp
)
ament_target_dependencies(bt_navigator rclcpp rclcpp_action nav2_msgs geometry_msgs)
target_link_libraries(bt_navigator behaviortree_cpp::behaviortree_cpp)

install(TARGETS bt_navigator DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY launch config behavior_trees maps worlds
  DESTINATION share/${PROJECT_NAME})
install(PROGRAMS scripts/mission_logger.py
  DESTINATION lib/${PROJECT_NAME})

ament_package()
