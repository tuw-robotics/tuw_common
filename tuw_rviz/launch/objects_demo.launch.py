"""
Demo of the object displays (tuw_rviz_objects/...): starts the demo node publish_demo_objects.py and rviz2.

publish_demo_objects.py publishes tuw_object_msgs on object_detection, object_stamped, object_cov_stamped
and object_cov_array
and the tf map -> base_link, rviz2 shows them with the config config/rviz/objects_demo.rviz.

Usage:
ros2 launch tuw_rviz objects_demo.launch.py
ros2 launch tuw_rviz objects_demo.launch.py rviz:=false   # only the demo node
"""

import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    rviz_config = os.path.join(
        get_package_share_directory('tuw_rviz'), 'config', 'rviz', 'objects_demo.rviz')

    return LaunchDescription([
        DeclareLaunchArgument('rviz', default_value='true', description='start rviz2'),
        DeclareLaunchArgument('rviz_config', default_value=rviz_config,
                              description='rviz2 config file'),
        Node(
            package='tuw_rviz',
            executable='publish_demo_objects.py',
            name='publish_demo_objects',
            output='screen',
        ),
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', LaunchConfiguration('rviz_config')],
            condition=IfCondition(LaunchConfiguration('rviz')),
            output='screen',
        ),
    ])
