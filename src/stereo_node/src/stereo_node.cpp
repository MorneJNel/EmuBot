// =============================================================================
// Node:          stereo_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "stereo_node/stereo_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace stereo_node
{

StereoNode::StereoNode()
: rclcpp::Node("stereo_node")
{
  imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
    "/imu/data", 50,
    std::bind(&StereoNode::imuCallback, this, std::placeholders::_1));

  points_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
    "/camera/depth/color/points", 10);
  color_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
    "/camera/color/image_raw", 10);
  depth_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
    "/camera/aligned_depth_to_color/image_raw", 10);

  // 30 Hz
  frame_timer_ = this->create_wall_timer(
    33ms, std::bind(&StereoNode::publishFrames, this));

  RCLCPP_INFO(this->get_logger(), "stereo_node stub started.");
}

void StereoNode::imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
{
  (void)msg;
  // TODO: cache most recent IMU timestamp for hardware-frame synchronisation
  // with RealSense frames.
}

void StereoNode::publishFrames()
{
  const auto now = this->now();

  // --- /camera/depth/color/points ---
  sensor_msgs::msg::PointCloud2 cloud;
  cloud.header.stamp = now;
  cloud.header.frame_id = "camera_link";
  cloud.is_dense = false;
  // TODO: populate fields x,y,z,rgb and point data from RealSense.
  points_pub_->publish(cloud);

  // --- /camera/color/image_raw ---
  sensor_msgs::msg::Image color;
  color.header.stamp = now;
  color.header.frame_id = "camera_color_optical_frame";
  color.encoding = "rgb8";
  // TODO: populate width/height/step/data from RealSense colour stream.
  color_pub_->publish(color);

  // --- /camera/aligned_depth_to_color/image_raw ---
  sensor_msgs::msg::Image depth;
  depth.header.stamp = now;
  depth.header.frame_id = "camera_color_optical_frame";
  depth.encoding = "16UC1";
  // TODO: populate width/height/step/data (depth in mm) from RealSense.
  depth_pub_->publish(depth);
}

}  // namespace stereo_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<stereo_node::StereoNode>());
  rclcpp::shutdown();
  return 0;
}
