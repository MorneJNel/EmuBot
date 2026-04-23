// =============================================================================
// Node:          motor_controller
// Runs on:       ESP32 (stub lives here for interface testing on Pi)
// Mode:          Always alive
// Publishes:     /wheel_odom (nav_msgs/msg/Odometry) @ 20 Hz
// Subscribes:    /cmd_vel    (geometry_msgs/msg/Twist) @ 20 Hz
//                /estop      (std_msgs/msg/Bool)
// Owner:         TBD
// Required:      rclcpp, geometry_msgs, std_msgs, nav_msgs
//
// The real implementation runs on ESP32. This stub runs on the Pi for network
// testing only. The real motor_controller receives /cmd_vel over USB serial
// from the Pi.
// =============================================================================
#include "motor_controller/motor_controller.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace motor_controller
{

MotorController::MotorController()
: rclcpp::Node("motor_controller")
{
  cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel", 10,
    std::bind(&MotorController::cmdVelCallback, this, std::placeholders::_1));

  estop_sub_ = this->create_subscription<std_msgs::msg::Bool>(
    "/estop", 10,
    std::bind(&MotorController::estopCallback, this, std::placeholders::_1));

  wheel_odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>(
    "/wheel_odom", 10);

  // 20 Hz wheel odometry publish
  wheel_odom_timer_ = this->create_wall_timer(
    50ms, std::bind(&MotorController::publishWheelOdom, this));

  RCLCPP_INFO(this->get_logger(), "motor_controller stub started.");
}

void MotorController::cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
{
  (void)msg;
  // TODO: forward linear.x (m/s) and angular.z (rad/s) over USB serial to the
  // ESP32 motor driver. Respect estop_active_ — ignore /cmd_vel when true.
}

void MotorController::estopCallback(const std_msgs::msg::Bool::SharedPtr msg)
{
  estop_active_ = msg->data;
  // TODO: immediately command zero velocity to the motor driver when data=true,
  // bypassing any pending /cmd_vel.
}

void MotorController::publishWheelOdom()
{
  nav_msgs::msg::Odometry msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = "odom";
  msg.child_frame_id = "base_link";

  // TODO: populate pose and twist from wheel encoder integration. Pose is for
  // diagnostics and onboard PID only; EKF does not fuse it.
  msg.twist.twist.linear.x = 0.0;   // forward velocity (m/s)
  msg.twist.twist.angular.z = 0.0;  // rotational velocity (rad/s)

  wheel_odom_pub_->publish(msg);
}

}  // namespace motor_controller

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<motor_controller::MotorController>());
  rclcpp::shutdown();
  return 0;
}
