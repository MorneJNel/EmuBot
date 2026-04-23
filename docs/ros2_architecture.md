# ROS2 Architecture — Ground Truth

This document is the ground truth for all topic names, message types, frequencies, and frame IDs in the Knuckey Rover system. **Do not change any value in this document without approval from the repo admin.** Every node in `src/` must match these definitions exactly.

- **ROS2 distro:** Jazzy
- **OS:** Ubuntu 24.04
- **Language:** C++

---

## Nodes Overview

| Node | Runs on | Mode |
|------|---------|------|
| `motor_controller` | ESP32 (stub on Pi for testing) | Always alive |
| `state_machine` | Pi | Always alive |
| `imu_node` | Pi | AUTO |
| `gps_node` | Pi | AUTO |
| `stereo_node` | Pi | AUTO |
| `slam_node` | Pi | AUTO |
| `ekf_node` | Pi | AUTO |
| `obstacle_detection_node` | Pi | AUTO |
| `navigation` | Pi | AUTO |

---

## Topic Reference

### `/cmd_vel`

| Field | Value |
|-------|-------|
| Type | `geometry_msgs/msg/Twist` |
| Publisher | `navigation` (AUTO), `teleop_twist_keyboard` (MANUAL) |
| Subscriber | `motor_controller` |
| Frequency | 20 Hz |

Variables:
- `linear.x` (m/s) — **CRITICAL** — forward/back velocity.
- `angular.z` (rad/s) — **CRITICAL** — rotational velocity.
- All other fields are zero and unused.

---

### `/estop`

| Field | Value |
|-------|-------|
| Type | `std_msgs/msg/Bool` |
| Publisher | `state_machine` |
| Subscriber | `motor_controller` |
| Frequency | on trigger |

Variables:
- `data = true` — **CRITICAL** — immediately stop all motors, override everything.
- `data = false` — **CRITICAL** — normal operation.

---

### `/wheel_odom`

| Field | Value |
|-------|-------|
| Type | `nav_msgs/msg/Odometry` |
| Publisher | `motor_controller` |
| Subscriber | `state_machine` |
| Frequency | 20 Hz |

Variables:
- `header.frame_id = "odom"` — **CRITICAL**.
- `child_frame_id = "base_link"` — **CRITICAL**.
- `twist.twist.linear.x` (m/s) — **CRITICAL** — forward velocity from encoders.
- `twist.twist.angular.z` (rad/s) — **CRITICAL** — rotational velocity from encoders.
- Pose fields are populated but not used for EKF — encoders are for diagnostics and onboard PID only.

---

### `/active_mode`

| Field | Value |
|-------|-------|
| Type | `std_msgs/msg/String` |
| Publisher | `state_machine` |
| Subscriber | `navigation` |
| Frequency | on change |

Variables:
- `data = "MANUAL"` — **CRITICAL** — activates teleop, disables nav2.
- `data = "AUTO"` — **CRITICAL** — activates nav2, disables teleop.

---

### `/goal_pose`

| Field | Value |
|-------|-------|
| Type | `geometry_msgs/msg/PoseStamped` |
| Publisher | `state_machine` |
| Subscriber | `navigation` |
| Frequency | on AUTO mode entry |

Variables:
- `header.frame_id = "map"`.
- `pose.position.x/y/z` — target position.
- `pose.orientation.x/y/z/w` — target heading (quaternion).

---

### `/imu/data`

| Field | Value |
|-------|-------|
| Type | `sensor_msgs/msg/Imu` |
| Publisher | `imu_node` |
| Subscribers | `stereo_node`, `slam_node`, `ekf_node` |
| Frequency | 100 Hz |

Variables:
- `header.frame_id = "imu_link"` — **CRITICAL**.
- `orientation.x/y/z/w` — **CRITICAL** — quaternion, must be populated, not zeroed.
- `angular_velocity.x/y/z` — **CRITICAL** — rad/s.
- `linear_acceleration.x/y/z` — **CRITICAL** — m/s².
- `orientation_covariance` (9 values) — **CRITICAL** — cannot be left zero, `robot_localization` will reject it.
- `angular_velocity_covariance` (9 values) — **CRITICAL**.
- `linear_acceleration_covariance` (9 values) — **CRITICAL**.

Covariance matrices are required by `robot_localization` EKF. Stub should populate with placeholder diagonal values.

---

### `/gps/fix`

| Field | Value |
|-------|-------|
| Type | `sensor_msgs/msg/NavSatFix` |
| Publisher | `gps_node` |
| Subscriber | `ekf_node` |
| Frequency | 10 Hz |

Variables:
- `header.frame_id = "gps_link"` — **CRITICAL**.
- `latitude` (degrees) — **CRITICAL**.
- `longitude` (degrees) — **CRITICAL**.
- `altitude` (metres) — **CRITICAL**.
- `position_covariance` (9 values) — **CRITICAL** — required by `robot_localization`.
- `position_covariance_type = 2` — **CRITICAL** — diagonal known.
- `status.status` — fix status.
- `status.service` — GNSS constellation.

---

### `/camera/depth/color/points`

| Field | Value |
|-------|-------|
| Type | `sensor_msgs/msg/PointCloud2` |
| Publisher | `stereo_node` |
| Subscribers | (visualisation / future use) |
| Frequency | 30 Hz |

Variables:
- `header.frame_id = "camera_link"`.
- `fields` — `x`, `y`, `z`, `rgb`.
- `is_dense = false`.

---

### `/camera/color/image_raw`

| Field | Value |
|-------|-------|
| Type | `sensor_msgs/msg/Image` |
| Publisher | `stereo_node` |
| Subscriber | `slam_node` |
| Frequency | 30 Hz |

Variables:
- `header.frame_id = "camera_color_optical_frame"` — **CRITICAL**.
- `encoding = "rgb8"` — **CRITICAL**.

---

### `/camera/aligned_depth_to_color/image_raw`

| Field | Value |
|-------|-------|
| Type | `sensor_msgs/msg/Image` |
| Publisher | `stereo_node` |
| Subscribers | `slam_node`, `obstacle_detection_node` |
| Frequency | 30 Hz |

Variables:
- `header.frame_id = "camera_color_optical_frame"` — **CRITICAL**.
- `encoding = "16UC1"` — **CRITICAL** — depth in millimetres.

---

### `/map`

| Field | Value |
|-------|-------|
| Type | `nav_msgs/msg/OccupancyGrid` |
| Publisher | `slam_node` |
| Subscribers | `navigation`, `obstacle_detection_node` |
| Frequency | 1 Hz |

Variables:
- `header.frame_id = "map"` — **CRITICAL**.
- `info.resolution` — metres per cell.
- `info.width/height`.
- `data` — occupancy values 0–100.

---

### `/slam/odometry`

| Field | Value |
|-------|-------|
| Type | `nav_msgs/msg/Odometry` |
| Publisher | `slam_node` |
| Subscriber | `ekf_node` (NOTE: excluded from fusion for this prototype) |
| Frequency | 30 Hz |

Variables:
- `header.frame_id = "map"` — **CRITICAL**.
- `child_frame_id = "base_link"` — **CRITICAL**.
- `pose.pose.position.x/y/z`.
- `pose.pose.orientation.x/y/z/w`.
- `pose.covariance`.

---

### `/odometry/filtered`

| Field | Value |
|-------|-------|
| Type | `nav_msgs/msg/Odometry` |
| Publisher | `ekf_node` |
| Subscribers | `navigation`, `state_machine` |
| Frequency | 50 Hz |

Variables:
- `header.frame_id = "odom"` — **CRITICAL**.
- `child_frame_id = "base_link"` — **CRITICAL**.
- `pose.pose.position.x/y/z`.
- `pose.pose.orientation.x/y/z/w`.
- `pose.covariance`.
- `twist.twist.linear.x` (m/s) — **CRITICAL** — forward velocity.
- `twist.twist.angular.z` (rad/s) — **CRITICAL** — rotational velocity.
- `twist.covariance`.

---

### `/obstacles`

| Field | Value |
|-------|-------|
| Type | `vision_msgs/msg/Detection3DArray` |
| Publisher | `obstacle_detection_node` |
| Subscriber | `state_machine` |
| Frequency | 10 Hz |

Variables:
- `header.frame_id = "camera_link"` — **CRITICAL**.
- `detections[].bbox.center.position.x/y/z` — obstacle position in camera frame.
- `detections[].bbox.size.x/y/z` — obstacle bounding box dimensions.
- `detections[].results[].hypothesis.class_id` — **CRITICAL** — obstacle class label.
- `detections[].results[].hypothesis.score` — **CRITICAL** — confidence 0.0–1.0.

---

### `/nav2/status`

| Field | Value |
|-------|-------|
| Type | `std_msgs/msg/String` |
| Publisher | `navigation` |
| Subscriber | `state_machine` |
| Frequency | 10 Hz |

Variables:
- `data` — **CRITICAL** — one of: `NAVIGATING`, `GOAL_REACHED`, `FAILED`, `IDLE`.

---

## State Machine

### States
`IDLE`, `MANUAL`, `AUTO`, `ESTOP`.

### Transitions

| From | To | Trigger |
|------|----|---------|
| `IDLE` | `MANUAL` | operator command |
| `IDLE` | `AUTO` | operator command + valid `/odometry/filtered` + valid `/map` |
| `MANUAL` | `ESTOP` | operator command or wheel stall detected on `/wheel_odom` |
| `AUTO` | `ESTOP` | obstacle detected on `/obstacles` or nav2 FAILED |
| `ESTOP` | `IDLE` | operator reset command |

---

## `/cmd_vel` Mux

Both `teleop_twist_keyboard` (MANUAL) and `navigation` (AUTO) publish to `/cmd_vel`. The design is:

- `navigation` subscribes to `/active_mode` and only publishes `/cmd_vel` when `data == "AUTO"`.
- `teleop_twist_keyboard` is an external package and always publishes when running. The operator is responsible for not running it in AUTO mode.
- `motor_controller` receives `/cmd_vel` regardless — it does not care who published it.

---

## Frames

| Frame | Usage |
|-------|-------|
| `map` | Global frame — SLAM and goal poses. |
| `odom` | Local frame — wheel odometry and EKF output. |
| `base_link` | Robot body frame. |
| `imu_link` | IMU mounting. |
| `gps_link` | GPS antenna mounting. |
| `camera_link` | RealSense body. |
| `camera_color_optical_frame` | RealSense colour/depth image frames. |
