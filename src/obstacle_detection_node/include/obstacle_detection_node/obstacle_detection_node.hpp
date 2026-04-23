// =============================================================================
// Node:          obstacle_detection_node
// Runs on:       Pi
// Mode:          AUTO
// Publishes:     /obstacles (vision_msgs/msg/Detection3DArray) @ 10 Hz
// Subscribes:    /camera/aligned_depth_to_color/image_raw (sensor_msgs/msg/Image)
//                /map                                     (nav_msgs/msg/OccupancyGrid)
// Owner:         TBD
// Required:      rclcpp, sensor_msgs, nav_msgs, vision_msgs
// =============================================================================
#ifndef OBSTACLE_DETECTION_NODE__OBSTACLE_DETECTION_NODE_HPP_
#define OBSTACLE_DETECTION_NODE__OBSTACLE_DETECTION_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include <vision_msgs/msg/detection3_d_array.hpp>

namespace obstacle_detection_node
{

class ObstacleDetectionNode : public rclcpp::Node
{
public:
  ObstacleDetectionNode();

private:
  void depthCallback(const sensor_msgs::msg::Image::SharedPtr msg);
  void mapCallback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg);
  void publishObstacles();

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
  rclcpp::Publisher<vision_msgs::msg::Detection3DArray>::SharedPtr obstacles_pub_;
  rclcpp::TimerBase::SharedPtr obstacles_timer_;
};

}  // namespace obstacle_detection_node

#endif  // OBSTACLE_DETECTION_NODE__OBSTACLE_DETECTION_NODE_HPP_
