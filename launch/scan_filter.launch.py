#!/usr/bin/env python3
# Copyright (c) 2024, RoboVerse community
# SPDX-License-Identifier: BSD-3-Clause

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node


def generate_launch_description():
    """
    Launch file for Go2 robot navigation system.
    Launches: Robot model, SLAM, Nav2, RViz2, and sensor processing.
    """

    # ============================================================================
    # RPLIDAR
    # ============================================================================
    rplidar_filter_node = Node(
        package='ldrobot_filter',
        executable='rplidar_filter_node',
        name='rplidar_filter_node',
        output='screen'
    )
    
    # ============================================================================
    # ROBOT MODEL (from go2_description package)
    # ============================================================================

    static_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='rplidar_link_to_rplidar_link_rotated',
        arguments=['0', '0', '0', '1.57079632679', '0', '0', 'rplidar_link', 'rplidar_link_rotated']
    )
    
    # ============================================================================
    # LAUNCH DESCRIPTION
    # ============================================================================
    return LaunchDescription([
        # Scan filter
        rplidar_filter_node,
        # Static TF
        static_tf
    ])