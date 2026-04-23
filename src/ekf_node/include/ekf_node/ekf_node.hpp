// =============================================================================
// Node:          ekf_node
// Runs on:       Pi
// Mode:          AUTO
// Package:       robot_localization (sudo apt install ros-jazzy-robot-localization)
// Publishes:     /odometry/filtered (nav_msgs/msg/Odometry) @ 50 Hz
// Subscribes:    /imu/data (sensor_msgs/msg/Imu)
//                /gps/fix  (sensor_msgs/msg/NavSatFix)
// Owner:         TBD
// Required:      rclcpp, sensor_msgs, nav_msgs
//
// NOTE: /slam/odometry is excluded from EKF fusion for this prototype —
// paddock environment is featureless and SLAM odometry is unreliable as
// EKF input.
// =============================================================================
#ifndef EKF_NODE__EKF_NODE_HPP_
#define EKF_NODE__EKF_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <nav_msgs/msg/odometry.hpp>

namespace ekf_node
{

class EkfNode : public rclcpp::Node
{
public:
  EkfNode();

private:
  void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg);
  void gpsCallback(const sensor_msgs::msg::NavSatFix::SharedPtr msg);
  void publishFiltered();

  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
  rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr gps_sub_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr filtered_pub_;
  rclcpp::TimerBase::SharedPtr filtered_timer_;
};

}  // namespace ekf_node

#endif  // EKF_NODE__EKF_NODE_HPP_
