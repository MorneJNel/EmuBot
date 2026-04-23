// =============================================================================
// Node:          navigation
// Runs on:       Pi
// Mode:          AUTO
// Package:       nav2 (sudo apt install ros-jazzy-nav2-bringup)
// Publishes:     /cmd_vel     (geometry_msgs/msg/Twist) @ 20 Hz — AUTO mode only
//                /nav2/status (std_msgs/msg/String)     @ 10 Hz
// Subscribes:    /odometry/filtered (nav_msgs/msg/Odometry)
//                /map               (nav_msgs/msg/OccupancyGrid)
//                /goal_pose         (geometry_msgs/msg/PoseStamped)
//                /active_mode       (std_msgs/msg/String) — gate for /cmd_vel
// Owner:         TBD
// Required:      rclcpp, std_msgs, geometry_msgs, nav_msgs
//
// NOTE: /cmd_vel is shared with teleop_twist_keyboard in MANUAL mode. This
// node only publishes /cmd_vel when /active_mode data == "AUTO".
// =============================================================================
#ifndef NAVIGATION__NAVIGATION_HPP_
#define NAVIGATION__NAVIGATION_HPP_

#include <string>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>

namespace navigation
{

class Navigation : public rclcpp::Node
{
public:
  Navigation();

private:
  void odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg);
  void mapCallback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg);
  void goalCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg);
  void activeModeCallback(const std_msgs::msg::String::SharedPtr msg);
  void publishCmdVel();
  void publishStatus();

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr active_mode_sub_;

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr status_pub_;

  rclcpp::TimerBase::SharedPtr cmd_vel_timer_;
  rclcpp::TimerBase::SharedPtr status_timer_;

  std::string active_mode_{"IDLE"};
};

}  // namespace navigation

#endif  // NAVIGATION__NAVIGATION_HPP_
