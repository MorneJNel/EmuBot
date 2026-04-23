// =============================================================================
// Node:          stereo_node
// Runs on:       Pi
// Mode:          AUTO
// Hardware:      Intel RealSense D415
// Publishes:     /camera/depth/color/points                (PointCloud2) @ 30 Hz
//                /camera/color/image_raw                   (Image rgb8)  @ 30 Hz
//                /camera/aligned_depth_to_color/image_raw  (Image 16UC1) @ 30 Hz
// Subscribes:    /imu/data (sensor_msgs/msg/Imu) — for timestamp sync
// Owner:         TBD
// Required:      rclcpp, sensor_msgs
//
// NOTE: realsense2_camera must be built from source for Ubuntu 24.04 /
// ROS2 Jazzy. See https://github.com/IntelRealSense/realsense-ros branch
// ros2-master.
// =============================================================================
#ifndef STEREO_NODE__STEREO_NODE_HPP_
#define STEREO_NODE__STEREO_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>

namespace stereo_node
{

class StereoNode : public rclcpp::Node
{
public:
  StereoNode();

private:
  void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg);
  void publishFrames();

  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr points_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr color_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depth_pub_;
  rclcpp::TimerBase::SharedPtr frame_timer_;
};

}  // namespace stereo_node

#endif  // STEREO_NODE__STEREO_NODE_HPP_
