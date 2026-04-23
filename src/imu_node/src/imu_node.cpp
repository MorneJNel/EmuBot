// =============================================================================
// Node:          imu_node
// Runs on:       Pi
// Mode:          AUTO
// See header for full topic/frequency spec.
//
// Covariance matrices are required by robot_localization EKF; placeholder
// diagonal values are inserted so consumer nodes don't reject the message.
// =============================================================================
#include "imu_node/imu_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace imu_node
{

ImuNode::ImuNode()
: rclcpp::Node("imu_node")
{
  imu_pub_ = this->create_publisher<sensor_msgs::msg::Imu>("/imu/data", 10);

  // 100 Hz
  imu_timer_ = this->create_wall_timer(
    10ms, std::bind(&ImuNode::publishImu, this));

  RCLCPP_INFO(this->get_logger(), "imu_node stub started.");
}

void ImuNode::publishImu()
{
  sensor_msgs::msg::Imu msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "imu_link";

  // TODO: read from MPU-6050 over I2C, fuse gyro+accel into a quaternion.
  msg.orientation.x = 0.0;
  msg.orientation.y = 0.0;
  msg.orientation.z = 0.0;
  msg.orientation.w = 1.0;

  msg.angular_velocity.x = 0.0;
  msg.angular_velocity.y = 0.0;
  msg.angular_velocity.z = 0.0;

  msg.linear_acceleration.x = 0.0;
  msg.linear_acceleration.y = 0.0;
  msg.linear_acceleration.z = 0.0;

  // Placeholder diagonal covariances; tune after calibration.
  msg.orientation_covariance = {
    0.01, 0.0,  0.0,
    0.0,  0.01, 0.0,
    0.0,  0.0,  0.01
  };
  msg.angular_velocity_covariance = {
    0.01, 0.0,  0.0,
    0.0,  0.01, 0.0,
    0.0,  0.0,  0.01
  };
  msg.linear_acceleration_covariance = {
    0.1, 0.0, 0.0,
    0.0, 0.1, 0.0,
    0.0, 0.0, 0.1
  };

  imu_pub_->publish(msg);
}

}  // namespace imu_node

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<imu_node::ImuNode>());
  rclcpp::shutdown();
  return 0;
}
