# motor_controller

- **Runs on:** Pi (need seperate executable for ESP32)
- **Mode:** Always alive
- **Owner:** TBD
- **Required packages:** `rclcpp`, `geometry_msgs`, `std_msgs`, `nav_msgs`

## Subscribes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/cmd_vel` | `geometry_msgs/msg/Twist` | 20 Hz |
| `/estop` | `std_msgs/msg/Bool` | on trigger |

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/wheel_odom` | `nav_msgs/msg/Odometry` | 20 Hz |

## Critical Variables

### `/cmd_vel` (sub)
- `linear.x` (m/s) — forward/back velocity.
- `angular.z` (rad/s) — rotational velocity.
- All other fields are zero and unused.

### `/estop` (sub)
- `data = true` — immediately stop all motors, override everything.
- `data = false` — normal operation.

### `/wheel_odom` (pub)
- `header.frame_id = "odom"`.
- `child_frame_id = "base_link"`.
- `twist.twist.linear.x` (m/s) — forward velocity from encoders.
- `twist.twist.angular.z` (rad/s) — rotational velocity from encoders.
- Pose fields are populated but not used for EKF — encoders are for diagnostics and onboard PID only.

## Implementation Notes

- Implementation required two parts, this one on the Pi and one on the ESP32
- `motor_controller` receives `/cmd_vel` over and publishes to ESP32 via SPI.
- ESP32 needs to start by completing handshake with this node
- TODO: wire ESP32 serial bridge; implement encoder → odometry math; implement e-stop latch.
