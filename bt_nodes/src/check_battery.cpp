#include "bt_nodes/check_battery.hpp"

CheckBattery::CheckBattery(const std::string& name,
                           const BT::NodeConfig& config,
                           rclcpp::Node::SharedPtr node)
  : BT::SyncActionNode(name, config), node_(node) {}

BT::PortsList CheckBattery::providedPorts() {
  return { BT::InputPort<double>("battery_threshold", 20.0, "Min battery %") };
}

BT::NodeStatus CheckBattery::tick() {
  double threshold = 20.0;
  getInput("battery_threshold", threshold);
  RCLCPP_INFO(node_->get_logger(), "Battery: %.1f%%", battery_level_);
  return battery_level_ >= threshold
    ? BT::NodeStatus::SUCCESS
    : BT::NodeStatus::FAILURE;
}
