# ekf_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Package:** `robot_localization` — `sudo apt install ros-jazzy-robot-localization`
- **Required packages:** `rclcpp`, `sensor_msgs`, `nav_msgs`

## Subscribes

| Topic | Type |
|-------|------|
| `/imu/data` | `sensor_msgs/msg/Imu` |
| `/gps/fix` | `sensor_msgs/msg/NavSatFix` |

NOTE: `/slam/odometry` is **excluded** from EKF fusion for this prototype — paddock environment is featureless, SLAM odometry is unreliable as EKF input.

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/odometry/filtered` | `nav_msgs/msg/Odometry` | 50 Hz |

## Critical Variables

### `/odometry/filtered` (pub)
- `header.frame_id = "odom"`.
- `child_frame_id = "base_link"`.
- `pose.pose.position.x/y/z`.
- `pose.pose.orientation.x/y/z/w`.
- `pose.covariance`.
- `twist.twist.linear.x` — forward velocity m/s.
- `twist.twist.angular.z` — rotational velocity rad/s.
- `twist.covariance`.
- Subscribers: `navigation`, `state_machine`.

## Implementation Notes

- TODO: produce `robot_localization` YAML config tuned for IMU + GPS only.
- TODO: pair with `navsat_transform_node` to convert `/gps/fix` into odometry-frame pose.
