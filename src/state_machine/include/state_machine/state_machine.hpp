// =============================================================================
// Node:          state_machine
// Runs on:       Pi
// Mode:          Always alive
// Publishes:     /active_mode (std_msgs/msg/String) — on change
//                /estop       (std_msgs/msg/Bool)   — on trigger
//                /goal_pose   (geometry_msgs/msg/PoseStamped) — on AUTO entry
// Subscribes:    /wheel_odom         (nav_msgs/msg/Odometry)          @ 20 Hz
//                /nav2/status        (std_msgs/msg/String)            @ 10 Hz
//                /obstacles          (vision_msgs/msg/Detection3DArray) @ 10 Hz
//                /odometry/filtered  (nav_msgs/msg/Odometry)          @ 50 Hz
// Owner:         TBD
// Required:      rclcpp, std_msgs, geometry_msgs, nav_msgs, vision_msgs
// =============================================================================
#ifndef STATE_MACHINE__STATE_MACHINE_HPP_
#define STATE_MACHINE__STATE_MACHINE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_msgs/msg/bool.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <vision_msgs/msg/detection3_d_array.hpp>

namespace state_machine
{

enum class Mode
{
  IDLE,
  MANUAL,
  AUTO,
  ESTOP
};

class StateMachine : public rclcpp::Node
{
public:
  StateMachine();

private:
  void wheelOdomCallback(const nav_msgs::msg::Odometry::SharedPtr msg);
  void nav2StatusCallback(const std_msgs::msg::String::SharedPtr msg);
  void obstaclesCallback(const vision_msgs::msg::Detection3DArray::SharedPtr msg);
  void odomFilteredCallback(const nav_msgs::msg::Odometry::SharedPtr msg);

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr wheel_odom_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr nav2_status_sub_;
  rclcpp::Subscription<vision_msgs::msg::Detection3DArray>::SharedPtr obstacles_sub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_filtered_sub_;

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr active_mode_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr estop_pub_;
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr goal_pose_pub_;

  Mode current_mode_{Mode::IDLE};
};

}  // namespace state_machine

#endif  // STATE_MACHINE__STATE_MACHINE_HPP_
