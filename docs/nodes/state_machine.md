# state_machine

- **Runs on:** Pi
- **Mode:** Always alive
- **Owner:** TBD
- **Required packages:** `rclcpp`, `std_msgs`, `nav_msgs`, `geometry_msgs`, `vision_msgs`

## Subscribes

| Topic | Type | Frequency | Purpose |
|-------|------|-----------|---------|
| `/wheel_odom` | `nav_msgs/msg/Odometry` | 20 Hz | monitor for stall/fault |
| `/nav2/status` | `std_msgs/msg/String` | 10 Hz | NAVIGATING / GOAL_REACHED / FAILED / IDLE |
| `/obstacles` | `vision_msgs/msg/Detection3DArray` | 10 Hz | obstacle alerts |
| `/odometry/filtered` | `nav_msgs/msg/Odometry` | 50 Hz | fused pose from EKF |

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/active_mode` | `std_msgs/msg/String` | on change |
| `/estop` | `std_msgs/msg/Bool` | on trigger |
| `/goal_pose` | `geometry_msgs/msg/PoseStamped` | on AUTO mode entry |

## Critical Variables

### `/active_mode` (pub)
- `data = "MANUAL"` — activates teleop, disables nav2.
- `data = "AUTO"` — activates nav2, disables teleop.

### `/estop` (pub)
- `data = true` — hard stop, sent to `motor_controller`, bypasses everything.
- `data = false` — normal, sent on mode resume.

### `/goal_pose` (pub)
- `header.frame_id = "map"`.
- `pose.position.x/y/z` — target position.
- `pose.orientation.x/y/z/w` — target heading (quaternion).

## States

`IDLE`, `MANUAL`, `AUTO`, `ESTOP`.

## Transitions

| From | To | Trigger |
|------|----|---------|
| `IDLE` | `MANUAL` | operator command |
| `IDLE` | `AUTO` | operator command + valid `/odometry/filtered` + valid `/map` |
| `MANUAL` | `ESTOP` | operator command or wheel stall detected on `/wheel_odom` |
| `AUTO` | `ESTOP` | obstacle detected on `/obstacles` or nav2 FAILED |
| `ESTOP` | `IDLE` | operator reset command |

## Implementation Notes

- TODO: implement transition guards and operator command input (service or topic).
- TODO: define stall-detection logic for `/wheel_odom`.
