// =============================================================================
// Node:          state_machine
// Runs on:       Pi
// Mode:          Always alive
// See header for full topic/frequency spec.
//
// States: IDLE, MANUAL, AUTO, ESTOP
// Transitions:
//   IDLE   -> MANUAL : operator command
//   IDLE   -> AUTO   : operator command + valid /odometry/filtered + valid /map
//   MANUAL -> ESTOP  : operator command OR wheel stall on /wheel_odom
//   AUTO   -> ESTOP  : obstacle on /obstacles OR nav2 FAILED
//   ESTOP  -> IDLE   : operator reset command
// =============================================================================
#include "state_machine/state_machine.hpp"

namespace state_machine
{

StateMachine::StateMachine()
: rclcpp::Node("state_machine")
{
  wheel_odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
    "/wheel_odom", 10,
    std::bind(&StateMachine::wheelOdomCallback, this, std::placeholders::_1));

  nav2_status_sub_ = this->create_subscription<std_msgs::msg::String>(
    "/nav2/status", 10,
    std::bind(&StateMachine::nav2StatusCallback, this, std::placeholders::_1));

  obstacles_sub_ = this->create_subscription<vision_msgs::msg::Detection3DArray>(
    "/obstacles", 10,
    std::bind(&StateMachine::obstaclesCallback, this, std::placeholders::_1));

  odom_filtered_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
    "/odometry/filtered", 10,
    std::bind(&StateMachine::odomFilteredCallback, this, std::placeholders::_1));

  active_mode_pub_ = this->create_publisher<std_msgs::msg::String>("/active_mode", 10);
  estop_pub_ = this->create_publisher<std_msgs::msg::Bool>("/estop", 10);
  goal_pose_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose", 10);

  RCLCPP_INFO(this->get_logger(), "state_machine started in IDLE.");
}

void StateMachine::wheelOdomCallback(const nav_msgs::msg::Odometry::SharedPtr msg)
{
  (void)msg;
  // TODO: detect stall: commanded motion but encoder velocity ~0. In MANUAL
  // this is a trigger to ESTOP.
}

void StateMachine::nav2StatusCallback(const std_msgs::msg::String::SharedPtr msg)
{
  (void)msg;
  // TODO: react to NAVIGATING / GOAL_REACHED / FAILED / IDLE. FAILED in AUTO
  // mode triggers ESTOP.
}

void StateMachine::obstaclesCallback(const vision_msgs::msg::Detection3DArray::SharedPtr msg)
{
  (void)msg;
  // TODO: evaluate obstacle hypothesis.score and class_id; decide whether to
  // trigger ESTOP from AUTO.
}

void StateMachine::odomFilteredCallback(const nav_msgs::msg::Odometry::SharedPtr msg)
{
  (void)msg;
  // TODO: track fused-pose freshness; gate IDLE -> AUTO transition on it.
}

}  // namespace state_machine

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<state_machine::StateMachine>());
  rclcpp::shutdown();
  return 0;
}
