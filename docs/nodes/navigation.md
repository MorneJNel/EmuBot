# navigation

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Package:** nav2 — `sudo apt install ros-jazzy-nav2-bringup`
- **Required packages:** `rclcpp`, `std_msgs`, `geometry_msgs`, `nav_msgs`

## Subscribes

| Topic | Type |
|-------|------|
| `/odometry/filtered` | `nav_msgs/msg/Odometry` |
| `/map` | `nav_msgs/msg/OccupancyGrid` |
| `/goal_pose` | `geometry_msgs/msg/PoseStamped` |
| `/active_mode` | `std_msgs/msg/String` |

`/active_mode` acts as a gate: only publish `/cmd_vel` when `data == "AUTO"`.

## Publishes

| Topic | Type | Frequency | Notes |
|-------|------|-----------|-------|
| `/cmd_vel` | `geometry_msgs/msg/Twist` | 20 Hz | AUTO mode only |
| `/nav2/status` | `std_msgs/msg/String` | 10 Hz | |

## Critical Variables

### `/cmd_vel` (pub)
- `linear.x` m/s — forward velocity command to `motor_controller`.
- `angular.z` rad/s — rotational velocity command to `motor_controller`.
- NOTE: same topic as teleop in MANUAL mode — `/active_mode` gates which publisher is active.

### `/nav2/status` (pub)
- `data` — one of: `NAVIGATING`, `GOAL_REACHED`, `FAILED`, `IDLE`.
- Subscriber: `state_machine`.

## Implementation Notes

- TODO: wire up real nav2 BT + planner + controller configuration.
- TODO: implement `/active_mode` gate inside the planner wrapper so `/cmd_vel` is suppressed in MANUAL.
