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


using namespace std::chrono_literals;

namespace motor_controller
{

MotorController::MotorController()
: rclcpp::Node("motor_controller")
  {

    SPI_init();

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

void MotorController::SPI_init()
  {
    // 1. Open SPI
    spi_fd_ = open("/dev/spidev0.0", O_RDWR); // Init the SPI /dev/spidev<Bus>.<Device>
    if (spi_fd_ < 0) {
      throw std::runtime_error("SPI Initialization Failed"); // If the SPI file does exist or permission denied
    }

    // 2. configure SPI bus settings
    uint8_t mode = 0; // SPI communication mdoe 
    uint32_t speed = 500000; // Clock speed 500kHz

    ioctl(spi_fd_, SPI_IOC_WR_MODE, &mode); // Read when clock line pulled up
    ioctl(spi_fd_, SPI_IOC_WR_MAX_SPEED_HZ, &speed); // Clock speed

    // 3. Prepare handshake buffers 
    uint8_t tx_buf = 0xAA; // Challenge byte for handshake with esp32
    uint8_t rx_buf = 0x00; // Initiallising a return from the esp32

    // 4. SPI transfer structure for handshake
    struct spi_ioc_transfer tr = {}; // Init to zero
      tr.tx_buf = (unsigned long)&tx_buf; // Data to send
      tr.rx_buf = (unsigned long)&rx_buf; // Where to recieve
      tr.len = 1;                         // Number of bytes
      tr.speed_hz = speed;                // Clock speed
      tr.delay_usecs = 0;                 // No delay bwtween bits
      tr.bits_per_word = 8;               // Standard 8-bit data

    // 5. Handshake
    if (ioctl(spi_fd_, SPI_IOC_MESSAGE(1), &tr) < 0) { // If the handshake failed
      RCLCPP_ERROR(this->get_logger(), "Failed to send SPI message!");
      throw std::runtime_error("SPI Transfer Error");
    }

    // Display esp32 response for debugging
    RCLCPP_INFO(this->get_logger(), "Handshake sent. Received: 0x%02X", rx_buf);

    // 6. Verify slave
    if (rx_buf != 0x55 ) { // Esp32 needs to be programed to return 0x55
      RCLCPP_FATAL(this->get_logger(), "SPI device not responding! (Expected 0x55, got 0x%02X)", rx_buf);
      throw std::runtime_error("Physical SPI Handshake Failed");
    }
  }

void MotorController::cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {

    if (estop_active_) {
      // Send 0,0 for safety
      return;
    }

    // 1. Differential Drive Kinematics (Logic from bridge_node.py)
    // Constants from your measurements: diameter=0.069m, separation=0.157m
    double v_left  = msg->linear.x - (msg->angular.z * 0.157 / 2.0);
    double v_right = msg->linear.x + (msg->angular.z * 0.157 / 2.0);

    // 2. Convert linear velocity (m/s) to RPM
    // Circumference = PI * 0.069
    double circumference = M_PI * 0.069;
    float rpm_left  = (v_left / circumference) * 60.0;
    float rpm_right = (v_right / circumference) * 60.0;

    // 3. Safety: Apply E-Stop or clamp to MAX_RPM (200.0)
    if (estop_active_) {
      rpm_left = 0.0f;
      rpm_right = 0.0f;
    } else {
      rpm_left  = std::max(-200.0f, std::min(200.0f, rpm_left));
      rpm_right = std::max(-200.0f, std::min(200.0f, rpm_right));
    }

    // 4. Send over SPI (8-byte payload: two floats)
    float payload[2] = {rpm_left, rpm_right};
    
    struct spi_ioc_transfer tr = {};
    tr.tx_buf = (unsigned long)payload;
    tr.len = sizeof(payload);
    tr.speed_hz = 500000;
    tr.bits_per_word = 8;

    if (ioctl(spi_fd_, SPI_IOC_MESSAGE(1), &tr) < 0) {
      RCLCPP_ERROR(this->get_logger(), "Failed to send motor commands over SPI");
    }

  }

void MotorController::estopCallback(const std_msgs::msg::Bool::SharedPtr msg)
  {
    estop_active_ = msg->data;
    
    if (estop_active_) {
      float stop_payload[2] = {0.0f, 0.0f};
      struct spi_ioc_transfer tr = {};
      tr.tx_buf = (unsigned long)stop_payload;
      tr.len = sizeof(stop_payload);
      tr.speed_hz = 500000;
      
      ioctl(spi_fd_, SPI_IOC_MESSAGE(1), &tr);
      RCLCPP_WARN(this->get_logger(), "E-STOP ACTIVE: Motors commanded to 0 RPM");
    }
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

} // namespace motor_controller

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  try{
    rclcpp::spin(std::make_shared<motor_controller::MotorController>());
  }
  catch (const std::exception & e) {
    fprintf(stderr, "FATAL: %s\n", e.what());
  }
  
  rclcpp::shutdown();
  return 0;
}
