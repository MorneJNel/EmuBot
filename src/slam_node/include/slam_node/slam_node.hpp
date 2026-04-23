// =============================================================================
// Node:          slam_node
// Runs on:       Pi
// Mode:          AUTO
// Package:       rtabmap_ros
// Publishes:     /map           (nav_msgs/msg/OccupancyGrid) @ 1 Hz
//                /slam/odometry (nav_msgs/msg/Odometry)      @ 30 Hz
// Subscribes:    /camera/color/image_raw
//                /camera/aligned_depth_to_color/image_raw
//                /imu/data
// Owner:         TBD
// Required:      rclcpp, sensor_msgs, nav_msgs
// =============================================================================
#ifndef SLAM_NODE__SLAM_NODE_HPP_
#define SLAM_NODE__SLAM_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include <nav_msgs/msg/odometry.hpp>

namespace slam_node
{

class SlamNode : public rclcpp::Node
{
public:
  SlamNode();

private:
  void colorCallback(const sensor_msgs::msg::Image::SharedPtr msg);
  void depthCallback(const sensor_msgs::msg::Image::SharedPtr msg);
  void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg);
  void publishMap();
  void publishOdom();

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr color_sub_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;

  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr map_pub_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;

  rclcpp::TimerBase::SharedPtr map_timer_;
  rclcpp::TimerBase::SharedPtr odom_timer_;
};

}  // namespace slam_node

#endif  // SLAM_NODE__SLAM_NODE_HPP_
