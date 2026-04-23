# imu_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Hardware:** MPU-6050 (GY-521 breakout), I2C address `0x68`, connected to Pi
- **Required packages:** `rclcpp`, `sensor_msgs`

## Subscribes

None.

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/imu/data` | `sensor_msgs/msg/Imu` | 100 Hz |

## Critical Variables

### `/imu/data` (pub)
- `header.frame_id = "imu_link"`.
- `orientation.x/y/z/w` — quaternion — must be populated, not zeroed.
- `angular_velocity.x/y/z` — rad/s.
- `linear_acceleration.x/y/z` — m/s².
- `orientation_covariance` — 9 values — cannot be left zero, `robot_localization` will reject it.
- `angular_velocity_covariance` — 9 values — same requirement.
- `linear_acceleration_covariance` — 9 values — same requirement.

Covariance matrices are required by `robot_localization` EKF. Stub populates with placeholder diagonal values.

## Implementation Notes

- TODO: implement I2C driver for MPU-6050.
- TODO: integrate DMP or Madgwick/Mahony filter to produce fused quaternion.
- TODO: calibrate gyro bias and accelerometer, tune covariance matrices.
