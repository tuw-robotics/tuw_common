#!/usr/bin/env python3
"""
Publishes a sample tuw_graph_msgs/Graph on the topic graph for the RViz2 display Graph.

The graph has six nodes and seven directed edges; each edge has a path through intermediate points.
Usage:
  python3 PublishGraph.py
  rviz2  (add the display tuw_graph/Graph, topic graph, fixed frame map)
"""

from geometry_msgs.msg import Pose
import rclpy
from rclpy.node import Node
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


class PublishGraph(Node):

    def __init__(self):
        super().__init__('publish_graph_sample')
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
    rclpy.init(args=args)
    node = PublishGraph()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
