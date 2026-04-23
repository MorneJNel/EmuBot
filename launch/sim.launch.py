"""Simulation mode launch file — placeholder for Gazebo integration.

# TODO — add Gazebo world and robot description
"""
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(package='state_machine',           executable='state_machine',           name='state_machine',           output='screen'),
        Node(package='motor_controller',        executable='motor_controller',        name='motor_controller',        output='screen'),
        Node(package='imu_node',                executable='imu_node',                name='imu_node',                output='screen'),
        Node(package='gps_node',                executable='gps_node',                name='gps_node',                output='screen'),
        Node(package='stereo_node',             executable='stereo_node',             name='stereo_node',             output='screen'),
        Node(package='slam_node',               executable='slam_node',               name='slam_node',               output='screen'),
        Node(package='ekf_node',                executable='ekf_node',                name='ekf_node',                output='screen'),
        Node(package='obstacle_detection_node', executable='obstacle_detection_node', name='obstacle_detection_node', output='screen'),
        Node(package='navigation',              executable='navigation',              name='navigation',              output='screen'),
    ])
