// =============================================================================
// Node:          gps_node
// Runs on:       Pi
// Mode:          AUTO
// Hardware:      u-blox NEO-M9N (UART, external antenna)
// Publishes:     /gps/fix (sensor_msgs/msg/NavSatFix) @ 10 Hz
// Subscribes:    (none)
// Owner:         TBD
// Required:      rclcpp, sensor_msgs
// =============================================================================
#ifndef GPS_NODE__GPS_NODE_HPP_
#define GPS_NODE__GPS_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>

namespace gps_node
{

class GpsNode : public rclcpp::Node
{
public:
  GpsNode();

private:
  void publishFix();

  rclcpp::Publisher<sensor_msgs::msg::NavSatFix>::SharedPtr fix_pub_;
  rclcpp::TimerBase::SharedPtr fix_timer_;
};

}  // namespace gps_node

#endif  // GPS_NODE__GPS_NODE_HPP_
