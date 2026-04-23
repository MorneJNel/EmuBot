# stereo_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Hardware:** Intel RealSense D415
- **Required packages:** `rclcpp`, `sensor_msgs`

**NOTE:** `realsense2_camera` must be built from source for Ubuntu 24.04 / ROS2 Jazzy. See: https://github.com/IntelRealSense/realsense-ros branch `ros2-master`.

## Subscribes

| Topic | Type | Purpose |
|-------|------|---------|
| `/imu/data` | `sensor_msgs/msg/Imu` | timestamp synchronisation with stereo frames |

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/camera/depth/color/points` | `sensor_msgs/msg/PointCloud2` | 30 Hz |
| `/camera/color/image_raw` | `sensor_msgs/msg/Image` | 30 Hz |
| `/camera/aligned_depth_to_color/image_raw` | `sensor_msgs/msg/Image` | 30 Hz |

## Critical Variables

### `/camera/depth/color/points` (pub)
- `header.frame_id = "camera_link"`.
- `fields` — `x`, `y`, `z`, `rgb`.
- `is_dense = false`.

### `/camera/color/image_raw` (pub)
- `header.frame_id = "camera_color_optical_frame"`.
- `encoding = "rgb8"`.
- Used by `slam_node` as monocular input.

### `/camera/aligned_depth_to_color/image_raw` (pub)
- `header.frame_id = "camera_color_optical_frame"`.
- `encoding = "16UC1"` — depth in millimetres.
- Used by `obstacle_detection_node`.

## Implementation Notes

- TODO: wrap `realsense2_camera` or directly talk to `librealsense2` for lower latency.
- TODO: confirm timestamp-sync strategy with `imu_node`.
