// =============================================================================
// Node:          imu_node
// Runs on:       Pi
// Mode:          AUTO
// Hardware:      MPU-6050 (GY-521 breakout), I2C 0x68
// Publishes:     /imu/data (sensor_msgs/msg/Imu) @ 100 Hz
// Subscribes:    (none)
// Owner:         TBD
// Required:      rclcpp, sensor_msgs
// =============================================================================
#ifndef IMU_NODE__IMU_NODE_HPP_
#define IMU_NODE__IMU_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>

namespace imu_node
{

class ImuNode : public rclcpp::Node
{
public:
  ImuNode();

private:
  void publishImu();

  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_pub_;
  rclcpp::TimerBase::SharedPtr imu_timer_;
};

}  // namespace imu_node

#endif  // IMU_NODE__IMU_NODE_HPP_
