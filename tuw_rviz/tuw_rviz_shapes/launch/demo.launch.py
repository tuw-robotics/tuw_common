"""
Demo of the RViz2 display Graph: starts the demo node publish_demo_graph.py and rviz2.

publish_demo_graph.py publishes a tuw_graph_msgs/Graph on the topic graph (frame map),
rviz2 shows it with the config config/rviz/graph_demo.rviz (display tuw_graph/Graph).

Usage:
ros2 launch tuw_rviz_shapes demo.launch.py
ros2 launch tuw_rviz_shapes demo.launch.py rviz:=false   # only the demo node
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
        get_package_share_directory('tuw_rviz_shapes'), 'config', 'rviz', 'graph_demo.rviz')

    return LaunchDescription([
        DeclareLaunchArgument('rviz', default_value='true', description='start rviz2'),
        DeclareLaunchArgument('rviz_config', default_value=rviz_config,
                              description='rviz2 config file'),
        Node(
            package='tuw_rviz_shapes',
            executable='publish_demo_graph.py',
            name='publish_demo_graph',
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
