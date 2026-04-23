# obstacle_detection_node

- **Runs on:** Pi
- **Mode:** AUTO
- **Owner:** TBD
- **Required packages:** `rclcpp`, `sensor_msgs`, `nav_msgs`, `vision_msgs`

## Subscribes

| Topic | Type |
|-------|------|
| `/camera/aligned_depth_to_color/image_raw` | `sensor_msgs/msg/Image` |
| `/map` | `nav_msgs/msg/OccupancyGrid` |

## Publishes

| Topic | Type | Frequency |
|-------|------|-----------|
| `/obstacles` | `vision_msgs/msg/Detection3DArray` | 10 Hz |

## Critical Variables

### `/obstacles` (pub)
- `header.frame_id = "camera_link"`.
- `detections[].bbox.center.position.x/y/z` — obstacle position in camera frame.
- `detections[].bbox.size.x/y/z` — obstacle bounding box dimensions.
- `detections[].results[].hypothesis.class_id` — obstacle class label.
- `detections[].results[].hypothesis.score` — confidence 0.0–1.0.
- Subscriber: `state_machine`.

## Implementation Notes

- TODO: implement depth-image → clustering → bounding-box pipeline.
- TODO: decide whether classification is learned or heuristic.
- TODO: cross-reference detections against `/map` to ignore static map features.
