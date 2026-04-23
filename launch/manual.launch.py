"""Manual (teleop) mode launch file.

NOTE: teleop publishes /cmd_vel directly. Do not run simultaneously with
auto.launch.py — both would drive /cmd_vel and fight each other. The
navigation node self-gates on /active_mode, but teleop_twist_keyboard does
not, so the operator is responsible for mode hygiene here.
"""
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='state_machine',
            executable='state_machine',
            name='state_machine',
            output='screen',
        ),
        Node(
            package='motor_controller',
            executable='motor_controller',
            name='motor_controller',
            output='screen',
        ),
        Node(
            package='teleop_twist_keyboard',
            executable='teleop_twist_keyboard',
            name='teleop_twist_keyboard',
            output='screen',
            prefix='xterm -e',
            remappings=[
                ('/cmd_vel', '/cmd_vel'),
            ],
        ),
    ])
