# gps_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Hardware:** u-blox NEO-M9N, UART, comes with antenna
- **Required packages:** `rclcpp`, `sensor_msgs`

## Subscribes

None.

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/gps/fix` | `sensor_msgs/msg/NavSatFix` | 10 Hz |

## Critical Variables

### `/gps/fix` (pub)
- `header.frame_id = "gps_link"`.
- `latitude` — degrees.
- `longitude` — degrees.
- `altitude` — metres.
- `position_covariance` — 9 values — required by `robot_localization`.
- `position_covariance_type = 2` — diagonal known.
- `status.status` — fix status.
- `status.service` — GNSS constellation.

## Implementation Notes

- TODO: implement UART driver, NMEA/UBX parser.
- TODO: populate `position_covariance` from HDOP / reported accuracy.
- TODO: handle fix-loss and hot-start scenarios.
