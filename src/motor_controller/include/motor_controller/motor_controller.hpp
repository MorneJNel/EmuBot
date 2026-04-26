// =============================================================================
// Node:          motor_controller
// Runs on:       ESP32 (stub lives here for interface testing on Pi)
// Mode:          Always alive
// Publishes:     /wheel_odom (nav_msgs/msg/Odometry) @ 20 Hz
// Subscribes:    /cmd_vel    (geometry_msgs/msg/Twist) @ 20 Hz
//                /estop      (std_msgs/msg/Bool)
// Owner:         TBD
// Required:      rclcpp, geometry_msgs, std_msgs, nav_msgs
// =============================================================================
#ifndef MOTOR_CONTROLLER__MOTOR_CONTROLLER_HPP_
#define MOTOR_CONTROLLER__MOTOR_CONTROLLER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/bool.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <chrono>

//below used for SPI communication
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <unistd.h>
#include <iostream>

namespace motor_controller
{

class MotorController : public rclcpp::Node
{
public:
  MotorController();

  ~MotorController() {
        if (spi_fd_ >= 0) close(spi_fd_); // close the SPI when node is closed
    }

private:
  void SPI_init();
  void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg);
  void estopCallback(const std_msgs::msg::Bool::SharedPtr msg);
  void publishWheelOdom();

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr estop_sub_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr wheel_odom_pub_;
  rclcpp::TimerBase::SharedPtr wheel_odom_timer_;

  bool estop_active_{false};
  int spi_fd_;
};

}  // namespace motor_controller

#endif  // MOTOR_CONTROLLER__MOTOR_CONTROLLER_HPP_
