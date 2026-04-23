# motor_controller

- **Runs on:** ESP32 (stub lives in this repo for interface testing on Pi)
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

- The real implementation runs on ESP32. This stub runs on the Pi for network testing only.
- Real `motor_controller` receives `/cmd_vel` over USB serial from the Pi.
- TODO: wire ESP32 serial bridge; implement encoder → odometry math; implement e-stop latch.
