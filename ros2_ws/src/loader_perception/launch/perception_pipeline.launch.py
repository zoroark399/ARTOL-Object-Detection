#!/usr/bin/env python3
"""
ROS 2 Launch file for Bulk Storage Loader Perception and Reflex Safety Pipeline.
Compatible with ROS 2 Foxy, Humble, and newer distros.
"""

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    pkg_share = get_package_share_directory('loader_perception')
    default_params_file = os.path.join(pkg_share, 'config', 'perception_params.yaml')

    params_file_arg = DeclareLaunchArgument(
        'params_file',
        default_value=default_params_file,
        description='Full path to the ROS 2 parameters YAML file'
    )

    engine_path_arg = DeclareLaunchArgument(
        'engine_path',
        default_value='/home/ongasp/models/yolov8n.engine',
        description='Path to YOLOv8n TensorRT .engine serialized model'
    )

    use_sim_time_arg = DeclareLaunchArgument(
        'use_sim_time',
        default_value='false',
        description='Use simulation (Gazebo) clock if true'
    )

    loader_vision_node = Node(
        package='loader_perception',
        executable='loader_vision_node',
        name='loader_vision_node',
        output='screen',
        parameters=[
            LaunchConfiguration('params_file'),
            {
                'engine_path': LaunchConfiguration('engine_path'),
                'use_sim_time': LaunchConfiguration('use_sim_time')
            }
        ]
    )

    edge_detector_node = Node(
        package='loader_perception',
        executable='edge_detector_node',
        name='edge_detector_node',
        output='screen',
        parameters=[
            LaunchConfiguration('params_file'),
            {
                'use_sim_time': LaunchConfiguration('use_sim_time')
            }
        ]
    )

    return LaunchDescription([
        params_file_arg,
        engine_path_arg,
        use_sim_time_arg,
        loader_vision_node,
        edge_detector_node
    ])
