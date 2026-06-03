#include "bt_nodes/patrol_waypoint.hpp"
#include <geometry_msgs/msg/pose_stamped.hpp>

PatrolWaypoint::PatrolWaypoint(const std::string& name,
                               const BT::NodeConfig& config,
                               rclcpp::Node::SharedPtr node)
  : BT::StatefulActionNode(name, config), node_(node) {
  client_ = rclcpp_action::create_client<NavToPose>(node_, "navigate_to_pose");
}

BT::PortsList PatrolWaypoint::providedPorts() {
  return {
    BT::InputPort<double>("goal_x"),
    BT::InputPort<double>("goal_y"),
    BT::InputPort<std::string>("waypoint_name", "waypoint")
  };
}

BT::NodeStatus PatrolWaypoint::onStart() {
  double x, y; std::string name;
  getInput("goal_x", x); getInput("goal_y", y); getInput("waypoint_name", name);
  RCLCPP_INFO(node_->get_logger(), "Navigating to %s (%.2f, %.2f)", name.c_str(), x, y);
  if (client_->wait_for_action_server(std::chrono::seconds(5)) == false) {
    RCLCPP_ERROR(node_->get_logger(), "Nav2 action server not available");
    return BT::NodeStatus::FAILURE;
  }
  auto goal = NavToPose::Goal{};
  goal.pose.header.frame_id = "map";
  goal.pose.header.stamp = node_->now();
  goal.pose.pose.position.x = x;
  goal.pose.pose.position.y = y;
  goal.pose.pose.orientation.w = 1.0;
  goal_done_ = false; goal_succeeded_ = false;
  auto opts = rclcpp_action::Client<NavToPose>::SendGoalOptions{};
  opts.result_callback = [this](const auto& result) {
    goal_done_ = true;
    goal_succeeded_ = result.code == rclcpp_action::ResultCode::SUCCEEDED;
  };
  client_->async_send_goal(goal, opts);
  return BT::NodeStatus::RUNNING;
}

BT::NodeStatus PatrolWaypoint::onRunning() {
  rclcpp::spin_some(node_);
  if (goal_done_ == false) return BT::NodeStatus::RUNNING;
  return goal_succeeded_ ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

void PatrolWaypoint::onHalted() { client_->async_cancel_all_goals(); }
