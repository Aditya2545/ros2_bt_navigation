#pragma once
#include <behaviortree_cpp/action_node.h>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <nav2_msgs/action/navigate_to_pose.hpp>

class PatrolWaypoint : public BT::StatefulActionNode {
public:
  using NavToPose = nav2_msgs::action::NavigateToPose;
  PatrolWaypoint(const std::string& name,
                 const BT::NodeConfig& config,
                 rclcpp::Node::SharedPtr node);
  static BT::PortsList providedPorts();
  BT::NodeStatus onStart() override;
  BT::NodeStatus onRunning() override;
  void onHalted() override;
private:
  rclcpp::Node::SharedPtr node_;
  rclcpp_action::Client<NavToPose>::SharedPtr client_;
  rclcpp_action::ClientGoalHandle<NavToPose>::SharedPtr goal_handle_;
  bool goal_done_{false};
  bool goal_succeeded_{false};
};
