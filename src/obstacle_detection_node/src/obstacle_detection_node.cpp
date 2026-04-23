// =============================================================================
// Node:          obstacle_detection_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "obstacle_detection_node/obstacle_detection_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace obstacle_detection_node
{

ObstacleDetectionNode::ObstacleDetectionNode()
: rclcpp::Node("obstacle_detection_node")
{
  depth_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
    "/camera/aligned_depth_to_color/image_raw", 10,
    std::bind(&ObstacleDetectionNode::depthCallback, this, std::placeholders::_1));
  map_sub_ = this->create_subscription<nav_msgs::msg::OccupancyGrid>(
    "/map", 10,
    std::bind(&ObstacleDetectionNode::mapCallback, this, std::placeholders::_1));

  obstacles_pub_ = this->create_publisher<vision_msgs::msg::Detection3DArray>(
    "/obstacles", 10);

  // 10 Hz
  obstacles_timer_ = this->create_wall_timer(
    100ms, std::bind(&ObstacleDetectionNode::publishObstacles, this));

  RCLCPP_INFO(this->get_logger(), "obstacle_detection_node stub started.");
}

void ObstacleDetectionNode::depthCallback(const sensor_msgs::msg::Image::SharedPtr msg)
{
  (void)msg;
  // TODO: cluster depth image into bounding boxes.
}

void ObstacleDetectionNode::mapCallback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
{
  (void)msg;
  // TODO: use occupancy grid to suppress already-mapped static features.
}

void ObstacleDetectionNode::publishObstacles()
{
  vision_msgs::msg::Detection3DArray msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "camera_link";
  // TODO: populate msg.detections[] with bbox center/size and
  // results[].hypothesis.{class_id, score}.
  obstacles_pub_->publish(msg);
}

}  // namespace obstacle_detection_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<obstacle_detection_node::ObstacleDetectionNode>());
  rclcpp::shutdown();
  return 0;
}
