# Knuckey Rover

## Project

Knuckey Rover — autonomous navigation and safety control layer for a CTM3000 seeding tractor. Capstone project, RMIT Engineering. ROS2 Jazzy, Ubuntu 24.04, C++.

## Team

| Role | Name  |
|---|-------|
| Pi environment | Morne |
| Motor control | Roffe |
| Localisation | Bella |
| System integration | Manas |
| Mechanical design | Roe   |
| SLAM | Alex  |

Fork the repo, open PRs to main — see `CONTRIBUTING.md`.
Topic and node spec is in `docs/ros2_architecture.md` — do not change without admin approval.

## Setup

```bash
# Clone the repo
git clone https://github.com/alexguymcintosh/EmuBot.git
cd EmuBot

# Source ROS2 before every session
source /opt/ros/jazzy/setup.bash

# Build
colcon build --event-handlers console_direct+
source install/setup.bash

# Launch CLion from terminal after sourcing (required for CMake integration)
clion .
```

## Dependencies

Each node lists its own required packages in `docs/nodes/`. Install only what your node needs. Pi environment is managed by Morne — contact him for hardware deployment questions.

One known manual install required before building:

```bash
sudo apt install ros-jazzy-vision-msgs
```

## Visualisation

```bash
# View live node graph
rqt_graph

# Monitor topics
ros2 topic list
ros2 topic echo /topic_name

# Foxglove bridge
ros2 launch foxglove_bridge foxglove_bridge_launch.xml
# Then open Foxglove app -> Open Connection -> Rosbridge -> ws://localhost:8765
```

## Architecture

All nodes run on the Pi. The motor_controller stub runs on the Pi for network testing — the real implementation runs on the ESP32 via USB serial.

Full topic and node reference: `docs/ros2_architecture.md`

Node-level documentation: `docs/nodes/`