# slam_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Package:** `rtabmap_ros` (check build requirements for Jazzy/24.04)
- **Required packages:** `rclcpp`, `sensor_msgs`, `nav_msgs`

## Subscribes

| Topic | Type |
|-------|------|
| `/camera/color/image_raw` | `sensor_msgs/msg/Image` |
| `/camera/aligned_depth_to_color/image_raw` | `sensor_msgs/msg/Image` |
| `/imu/data` | `sensor_msgs/msg/Imu` |

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/map` | `nav_msgs/msg/OccupancyGrid` | 1 Hz |
| `/slam/odometry` | `nav_msgs/msg/Odometry` | 30 Hz |

## Critical Variables

### `/map` (pub)
- `header.frame_id = "map"`.
- `info.resolution` — metres per cell.
- `info.width/height`.
- `data` — occupancy values 0–100.
- Subscribers: `navigation`, `obstacle_detection_node`.

### `/slam/odometry` (pub)
- `header.frame_id = "map"`.
- `child_frame_id = "base_link"`.
- `pose.pose.position.x/y/z`.
- `pose.pose.orientation.x/y/z/w`.
- `pose.covariance`.
- Subscriber: `ekf_node`.

## Implementation Notes

- TODO: configure `rtabmap_ros` parameters for paddock (low-feature) environment.
- TODO: confirm frame setup — `slam_node` owns the `map → odom` transform.
