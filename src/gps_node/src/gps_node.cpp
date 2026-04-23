// =============================================================================
// Node:          gps_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
// =============================================================================
#include "gps_node/gps_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace gps_node
{

GpsNode::GpsNode()
: rclcpp::Node("gps_node")
{
  fix_pub_ = this->create_publisher<sensor_msgs::msg::NavSatFix>("/gps/fix", 10);

  // 10 Hz
  fix_timer_ = this->create_wall_timer(
    100ms, std::bind(&GpsNode::publishFix, this));

  RCLCPP_INFO(this->get_logger(), "gps_node stub started.");
}

void GpsNode::publishFix()
{
  sensor_msgs::msg::NavSatFix msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "gps_link";

  // TODO: parse NMEA/UBX frames from NEO-M9N UART and fill in the fix.
  msg.latitude = 0.0;
  msg.longitude = 0.0;
  msg.altitude = 0.0;

  msg.status.status = sensor_msgs::msg::NavSatStatus::STATUS_NO_FIX;
  msg.status.service = sensor_msgs::msg::NavSatStatus::SERVICE_GPS;

  // Placeholder diagonal covariance (m²); tune from reported HDOP.
  msg.position_covariance = {
    1.0, 0.0, 0.0,
    0.0, 1.0, 0.0,
    0.0, 0.0, 4.0
  };
  msg.position_covariance_type = sensor_msgs::msg::NavSatFix::COVARIANCE_TYPE_DIAGONAL_KNOWN;

  fix_pub_->publish(msg);
}

}  // namespace gps_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<gps_node::GpsNode>());
  rclcpp::shutdown();
  return 0;
}
