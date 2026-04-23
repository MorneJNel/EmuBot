# Knuckey Rover

## Project

Knuckey Rover — autonomous navigation and safety control layer for a CTM3000 seeding tractor. Capstone project, RMIT Engineering. ROS2 Jazzy, Ubuntu 24.04, C++.

## Setup

```bash
# Clone the repo
git clone https://github.com/YOUR_USERNAME/knuckey_rover.git
cd knuckey_rover

# Source ROS2 before every session
source /opt/ros/jazzy/setup.bash

# Build
colcon build --event-handlers console_direct+
source install/setup.bash

# Launch CLion from terminal after sourcing (required for CMake integration)
clion .
```

## Dependencies

Each node lists its own required packages in `docs/nodes/`. Install only what your node needs. Pi environment is managed separately — contact the Pi lead for hardware deployment questions.

## Visualisation

```bash
# View live node graph
rqt_graph

# Monitor topics
ros2 topic list
ros2 topic echo /topic_name

# Foxglove
ros2 launch foxglove_bridge foxglove_bridge_launch.xml
```
