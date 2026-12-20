#!/usr/bin/env python3
"""
Demo node: publishes a demo tuw_graph_msgs/Graph on the topic graph for the RViz2 display Graph.

The graph has six nodes and seven directed edges; each edge has a path through intermediate points.
It is published in the frame map, every 0.1 s while someone subscribes.
Usage:
  ros2 run tuw_rviz_shapes publish_demo_graph.py
  rviz2 -d $(ros2 pkg prefix tuw_rviz_shapes)/share/tuw_rviz_shapes/config/rviz/graph_demo.rviz
"""

from geometry_msgs.msg import Pose
import rclpy
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.signals import SignalHandlerOptions
from tuw_graph_msgs.msg import Edge, Graph
from tuw_graph_msgs.msg import Node as GraphNode

# node id -> (x, y) [m]
NODES = {
    0: (-6.0, -6.0),
    1: (-3.0, -6.0),
    2: (-3.0, 1.0),
    3: (-6.0, 0.0),
    4: (3.0, -2.0),
    5: (3.0, -5.0),
}

# (start node, end node, intermediate points of the path)
EDGES = [
    (0, 1, [(-5.0, -7.0), (-4.0, -7.0)]),
    (1, 2, [(-2.0, -2.0)]),
    (2, 3, [(-5.0, 0.0)]),
    (3, 0, []),
    (2, 4, [(-1.0, -1.0)]),
    (4, 5, [(4.0, -3.0)]),
    (5, 1, [(0.0, -6.0)]),
]


def create_pose(x, y):
    pose = Pose()
    pose.position.x = x
    pose.position.y = y
    pose.orientation.w = 1.0
    return pose


def create_graph():
    graph = Graph()
    graph.origin.orientation.w = 1.0
    for node_id, (x, y) in NODES.items():
        node = GraphNode()
        node.id = node_id
        node.valid = True
        node.pose = create_pose(x, y)
        graph.nodes.append(node)
    for edge_id, (start, end, path) in enumerate(EDGES):
        edge = Edge()
        edge.id = edge_id
        edge.valid = True
        edge.weight = 1.0
        edge.start = start
        edge.end = end
        edge.path = [create_pose(x, y) for x, y in path]
        graph.edges.append(edge)
    return graph


class PublishDemoGraph(Node):

    def __init__(self):
        super().__init__('publish_demo_graph')
        self.publisher = self.create_publisher(Graph, 'graph', 10)
        self.graph = create_graph()
        self.timer = self.create_timer(0.1, self.publish_graph)

    def publish_graph(self):
        if self.publisher.get_subscription_count() == 0:
            return
        self.graph.header.stamp = self.get_clock().now().to_msg()
        self.graph.header.frame_id = 'map'
        self.publisher.publish(self.graph)


def main(args=None):
    # Ctrl-C (also from ros2 launch) as KeyboardInterrupt, for a clean shutdown
    rclpy.init(args=args, signal_handler_options=SignalHandlerOptions.NO)
    node = PublishDemoGraph()
    try:
        rclpy.spin(node)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
