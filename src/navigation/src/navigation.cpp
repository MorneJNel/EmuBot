// =============================================================================
// Node:          navigation
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "navigation/navigation.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace navigation
{

Navigation::Navigation()
: rclcpp::Node("navigation")
{
  odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
    "/odometry/filtered", 10,
    std::bind(&Navigation::odomCallback, this, std::placeholders::_1));
  map_sub_ = this->create_subscription<nav_msgs::msg::OccupancyGrid>(
    "/map", 10,
    std::bind(&Navigation::mapCallback, this, std::placeholders::_1));
  goal_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
    "/goal_pose", 10,
    std::bind(&Navigation::goalCallback, this, std::placeholders::_1));
  active_mode_sub_ = this->create_subscription<std_msgs::msg::String>(
    "/active_mode", 10,
    std::bind(&Navigation::activeModeCallback, this, std::placeholders::_1));

  cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
  status_pub_ = this->create_publisher<std_msgs::msg::String>("/nav2/status", 10);

  // 20 Hz /cmd_vel — gated on active_mode_ == "AUTO"
  cmd_vel_timer_ = this->create_wall_timer(
    50ms, std::bind(&Navigation::publishCmdVel, this));
  // 10 Hz /nav2/status
  status_timer_ = this->create_wall_timer(
    100ms, std::bind(&Navigation::publishStatus, this));

  RCLCPP_INFO(this->get_logger(), "navigation stub started.");
}

void Navigation::odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg)
{
  (void)msg;
  // TODO: forward into nav2 controller server.
}

void Navigation::mapCallback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
{
  (void)msg;
  // TODO: forward into nav2 global costmap.
}

void Navigation::goalCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg)
{
  (void)msg;
  // TODO: submit as nav2 NavigateToPose goal; publish /nav2/status transitions
  // as the goal progresses.
}

void Navigation::activeModeCallback(const std_msgs::msg::String::SharedPtr msg)
{
  active_mode_ = msg->data;
}

void Navigation::publishCmdVel()
{
  // CRITICAL: /cmd_vel gate. Only publish in AUTO so teleop (MANUAL) is not
  // fought by the planner.
  if (active_mode_ != "AUTO") {
    return;
  }

  geometry_msgs::msg::Twist msg;
  // TODO: populate linear.x and angular.z from nav2 controller output.
  msg.linear.x = 0.0;
  msg.angular.z = 0.0;
  cmd_vel_pub_->publish(msg);
}

void Navigation::publishStatus()
{
  std_msgs::msg::String msg;
  // TODO: emit NAVIGATING / GOAL_REACHED / FAILED / IDLE based on nav2 state.
  msg.data = "IDLE";
  status_pub_->publish(msg);
}

}  // namespace navigation

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<navigation::Navigation>());
  rclcpp::shutdown();
  return 0;
}
