// =============================================================================
// Node:          ekf_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "ekf_node/ekf_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace ekf_node
{

EkfNode::EkfNode()
: rclcpp::Node("ekf_node")
{
  imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
    "/imu/data", 100,
    std::bind(&EkfNode::imuCallback, this, std::placeholders::_1));
  gps_sub_ = this->create_subscription<sensor_msgs::msg::NavSatFix>(
    "/gps/fix", 10,
    std::bind(&EkfNode::gpsCallback, this, std::placeholders::_1));

  filtered_pub_ = this->create_publisher<nav_msgs::msg::Odometry>(
    "/odometry/filtered", 10);

  // 50 Hz
  filtered_timer_ = this->create_wall_timer(
    20ms, std::bind(&EkfNode::publishFiltered, this));

  RCLCPP_INFO(this->get_logger(), "ekf_node stub started.");
}

void EkfNode::imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
{
  (void)msg;
  // TODO: forward to robot_localization EKF instance.
}

void EkfNode::gpsCallback(const sensor_msgs::msg::NavSatFix::SharedPtr msg)
{
  (void)msg;
  // TODO: feed into navsat_transform_node for odom-frame conversion.
}

void EkfNode::publishFiltered()
{
  nav_msgs::msg::Odometry msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "odom";
  msg.child_frame_id = "base_link";
  // TODO: populate pose, twist, and covariances from robot_localization output.
  msg.twist.twist.linear.x = 0.0;
  msg.twist.twist.angular.z = 0.0;
  filtered_pub_->publish(msg);
}

}  // namespace ekf_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ekf_node::EkfNode>());
  rclcpp::shutdown();
  return 0;
}
