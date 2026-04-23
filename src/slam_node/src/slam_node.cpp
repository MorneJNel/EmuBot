// =============================================================================
// Node:          slam_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "slam_node/slam_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace slam_node
{

SlamNode::SlamNode()
: rclcpp::Node("slam_node")
{
  color_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
    "/camera/color/image_raw", 10,
    std::bind(&SlamNode::colorCallback, this, std::placeholders::_1));
  depth_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
    "/camera/aligned_depth_to_color/image_raw", 10,
    std::bind(&SlamNode::depthCallback, this, std::placeholders::_1));
  imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
    "/imu/data", 50,
    std::bind(&SlamNode::imuCallback, this, std::placeholders::_1));

  map_pub_ = this->create_publisher<nav_msgs::msg::OccupancyGrid>("/map", 10);
  odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/slam/odometry", 10);

  // 1 Hz map publish
  map_timer_ = this->create_wall_timer(
    1000ms, std::bind(&SlamNode::publishMap, this));
  // 30 Hz odometry publish
  odom_timer_ = this->create_wall_timer(
    33ms, std::bind(&SlamNode::publishOdom, this));

  RCLCPP_INFO(this->get_logger(), "slam_node stub started.");
}

void SlamNode::colorCallback(const sensor_msgs::msg::Image::SharedPtr msg)
{
  (void)msg;
  // TODO: forward to rtabmap_ros synchroniser.
}

void SlamNode::depthCallback(const sensor_msgs::msg::Image::SharedPtr msg)
{
  (void)msg;
  // TODO: forward to rtabmap_ros synchroniser.
}

void SlamNode::imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
{
  (void)msg;
  // TODO: forward to rtabmap_ros synchroniser.
}

void SlamNode::publishMap()
{
  nav_msgs::msg::OccupancyGrid msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "map";
  // TODO: populate info.resolution, info.width/height, data[] from rtabmap grid.
  map_pub_->publish(msg);
}

void SlamNode::publishOdom()
{
  nav_msgs::msg::Odometry msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "map";
  msg.child_frame_id = "base_link";
  // TODO: populate pose + covariance from rtabmap visual odometry.
  odom_pub_->publish(msg);
}

}  // namespace slam_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<slam_node::SlamNode>());
  rclcpp::shutdown();
  return 0;
}
