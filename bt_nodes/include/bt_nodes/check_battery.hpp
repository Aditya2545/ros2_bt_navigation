#pragma once
#include <behaviortree_cpp/action_node.h>
#include <rclcpp/rclcpp.hpp>

class CheckBattery : public BT::SyncActionNode {
public:
  CheckBattery(const std::string& name,
               const BT::NodeConfig& config,
               rclcpp::Node::SharedPtr node);
  static BT::PortsList providedPorts();
  BT::NodeStatus tick() override;
private:
  rclcpp::Node::SharedPtr node_;
  double battery_level_{100.0};
};
