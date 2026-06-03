#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/bt_factory.h>
#include "bt_nodes/check_battery.hpp"
#include "bt_nodes/patrol_waypoint.hpp"
#include <thread>
#include <chrono>

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("bt_navigator");
  node->declare_parameter("bt_xml_path", "");
  std::string xml_path = node->get_parameter("bt_xml_path").as_string();

  BT::BehaviorTreeFactory factory;
  factory.registerNodeType<CheckBattery>("CheckBattery", node);
  factory.registerNodeType<PatrolWaypoint>("PatrolWaypoint", node);
  auto tree = factory.createTreeFromFile(xml_path);

  RCLCPP_INFO(node->get_logger(), "BT navigator started");
  while (rclcpp::ok()) {
    tree.tickWhileRunning();
    rclcpp::spin_some(node);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
  rclcpp::shutdown();
  return 0;
}
