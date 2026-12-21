#!/usr/bin/env python3
"""Publishes demo messages for the object displays of tuw_rviz (tuw_rviz_objects/...).

Topics:
  object_detection  tuw_object_msgs/ObjectDetection            (frame base_link)
  object_stamped    tuw_object_msgs/ObjectStamped              (frame base_link)
  object_cov_stamped tuw_object_msgs/ObjectWithCovarianceStamped (frame map)
  object_cov_array  tuw_object_msgs/ObjectWithCovarianceArray  (frame map)
and the tf map -> base_link.

  ros2 launch tuw_rviz objects_demo.launch.py
or
  ros2 run tuw_rviz publish_demo_objects.py
  rviz2 -d $(ros2 pkg prefix tuw_rviz)/share/tuw_rviz/config/rviz/objects_demo.rviz
"""

from math import cos, pi, sin
import signal

import rclpy
from geometry_msgs.msg import Pose, Quaternion, TransformStamped
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from tf2_ros import TransformBroadcaster
from tuw_object_msgs.msg import (Object, ObjectDetection, ObjectStamped,
                                 ObjectWithCovariance, ObjectWithCovarianceArray,
                                 ObjectWithCovarianceStamped)


def quaternion_from_euler(roll, pitch, yaw):
    cr, sr = cos(roll / 2), sin(roll / 2)
    cp, sp = cos(pitch / 2), sin(pitch / 2)
    cy, sy = cos(yaw / 2), sin(yaw / 2)
    return Quaternion(x=sr * cp * cy - cr * sp * sy,
                      y=cr * sp * cy + sr * cp * sy,
                      z=cr * cp * sy - sr * sp * cy,
                      w=cr * cp * cy + sr * sp * sy)


def make_object(object_id, x, y, z, orientation, shape=Object.SHAPE_UNKOWN, shape_variables=()):
    obj = Object()
    obj.ids = [object_id]
    obj.ids_confidence = [1.0]
    obj.shape = shape
    obj.shape_variables = list(shape_variables)
    obj.pose = Pose()
    obj.pose.position.x = x
    obj.pose.position.y = y
    obj.pose.position.z = z
    obj.pose.orientation = orientation
    return obj


def make_object_with_cov(object_id, x, y, yaw, covariance, shape=Object.SHAPE_UNKOWN, shape_variables=()):
    o = ObjectWithCovariance()
    o.object = make_object(object_id, x, y, 0.0, quaternion_from_euler(0.0, 0.0, yaw), shape, shape_variables)
    o.covariance_pose = covariance
    return o


def tetrahedron(size):
    # triangle list [x0, y0, z0, x1, y1, z1, x2, y2, z2, ...] of a tetrahedron standing on the xy plane
    a, b, c = (size / 2, 0.0, 0.0), (-size / 4, size * 0.433, 0.0), (-size / 4, -size * 0.433, 0.0)
    top = (0.0, 0.0, size * 0.8)
    triangles = [(a, b, c), (a, b, top), (b, c, top), (c, a, top)]
    return [value for triangle in triangles for point in triangle for value in point]


def diag_cov(sxx, syy, syaw):
    # row-major 6x6: x, y, z, rotation about X, rotation about Y, rotation about Z
    c = [0.0] * 36
    c[0], c[7], c[35] = sxx, syy, syaw
    return c


class DemoPublisher(Node):

    def __init__(self):
        super().__init__('publish_demo_objects')
        self.pub_detection = self.create_publisher(ObjectDetection, 'object_detection', 5)
        self.pub_stamped = self.create_publisher(ObjectStamped, 'object_stamped', 5)
        self.pub_cov_stamped = self.create_publisher(ObjectWithCovarianceStamped, 'object_cov_stamped', 5)
        self.pub_cov_array = self.create_publisher(ObjectWithCovarianceArray, 'object_cov_array', 5)
        self.tf_broadcaster = TransformBroadcaster(self)
        self.angle = 0.0
        self.timer = self.create_timer(0.01, self.on_timer)

    def on_timer(self):
        stamp = self.get_clock().now().to_msg()

        # tf map -> base_link
        tf = TransformStamped()
        tf.header.stamp = stamp
        tf.header.frame_id = 'map'
        tf.child_frame_id = 'base_link'
        tf.transform.translation.x = 1.0
        tf.transform.rotation = quaternion_from_euler(0.0, 0.0, 0.3)
        self.tf_broadcaster.sendTransform(tf)

        # ObjectDetection: two objects seen by a mono camera, one of them turning
        detection = ObjectDetection()
        detection.header.frame_id = 'base_link'
        detection.header.stamp = stamp
        detection.type = 'sphere'
        detection.sensor_type = ObjectDetection.SENSOR_TYPE_GENERIC_MONOCULAR_VISION
        detection.distance_min = 0.1
        detection.distance_max = 5.0
        detection.fov_horizontal = 1.2
        detection.fov_vertical = 1.0
        detection.view_direction = Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
        detection.objects = [
            ObjectWithCovariance(object=make_object(
                1, 2.5, 1.0, 0.0, quaternion_from_euler(pi / 2, pi / 3, cos(10 * self.angle)))),
            # box [length, width, height]
            ObjectWithCovariance(object=make_object(
                2, 2.0, -1.0, 0.0, quaternion_from_euler(0.0, 0.0, 0.0),
                shape=Object.SHAPE_BOX, shape_variables=(0.5, 0.3, 0.2))),
            # sphere [radius]
            ObjectWithCovariance(object=make_object(
                10, 3.0, 0.0, 0.0, quaternion_from_euler(0.0, 0.0, 0.0),
                shape=Object.SHAPE_SPHERE, shape_variables=(0.15,))),
            # cube [width]
            ObjectWithCovariance(object=make_object(
                11, 3.5, -1.5, 0.0, quaternion_from_euler(0.0, 0.0, 0.8),
                shape=Object.SHAPE_CUBE, shape_variables=(0.25,))),
            # circle [radius], flat disk in the xy plane
            ObjectWithCovariance(object=make_object(
                12, 1.5, 1.5, 0.0, quaternion_from_euler(0.0, 0.0, 0.0),
                shape=Object.SHAPE_CIRCLE, shape_variables=(0.3,))),
        ]
        self.pub_detection.publish(detection)

        # ObjectStamped: one box moving on a circle, heading along the circle
        stamped = ObjectStamped()
        stamped.header.frame_id = 'base_link'
        stamped.header.stamp = stamp
        stamped.object = make_object(
            3, 4.0 + cos(self.angle * 20), 2.0 + sin(self.angle * 20), 0.0,
            quaternion_from_euler(0.0, 0.0, self.angle * 20 + pi / 2),
            shape=Object.SHAPE_BOX, shape_variables=(0.4, 0.2, 0.2))
        self.pub_stamped.publish(stamped)

        # ObjectWithCovarianceStamped: one cube with covariance turning on the spot
        cov_stamped = ObjectWithCovarianceStamped()
        cov_stamped.header.frame_id = 'map'
        cov_stamped.header.stamp = stamp
        cov_stamped.object = make_object_with_cov(
            14, -4.0, 0.0, self.angle * 20, diag_cov(0.02, 0.01, 0.05),
            shape=Object.SHAPE_CUBE, shape_variables=(0.4,))
        self.pub_cov_stamped.publish(cov_stamped)

        # ObjectWithCovarianceArray
        array = ObjectWithCovarianceArray()
        array.header.frame_id = 'map'
        array.header.stamp = stamp
        array.objects = [
            make_object_with_cov(4, 3.0, 2.0, 1.3953, diag_cov(0.01, 0.004, 0.05)),
            make_object_with_cov(5, -3.0, 2.0, 0.0, diag_cov(0.002, 0.02, 0.01)),
            make_object_with_cov(6, 0.0, -1.0, -0.002, diag_cov(0.03, 0.03, 0.2)),
            # sphere [radius]
            make_object_with_cov(7, 3.0, 3.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_SPHERE, shape_variables=(0.1,)),
            # box [length, width, height], rotated by 0.5 rad
            make_object_with_cov(8, 3.0, -2.0, 0.5, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_BOX, shape_variables=(0.5, 0.3, 0.2)),
            # cube [width]
            make_object_with_cov(9, -2.0, -2.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_CUBE, shape_variables=(0.3,)),
            # ellipsoid [radius1, radius2, radius3], semi-axes along x, y, z, rotated by 0.8 rad
            make_object_with_cov(13, -1.0, 3.0, 0.8, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_ELLIPSOID, shape_variables=(0.4, 0.2, 0.1)),
            # 2D shapes in a row at y = -4, drawn flat in the xy plane of the object
            # point []
            make_object_with_cov(20, -4.0, -4.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_POINT, shape_variables=()),
            # circle [radius]
            make_object_with_cov(21, -3.0, -4.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_CIRCLE, shape_variables=(0.3,)),
            # ellipse [radius1, radius2], semi-axes along x, y, rotated by 0.5 rad
            make_object_with_cov(22, -1.5, -4.0, 0.5, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_ELLIPSE, shape_variables=(0.5, 0.25)),
            # square [width]
            make_object_with_cov(23, 0.0, -4.0, 0.3, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_SQUARE, shape_variables=(0.5,)),
            # rectangle [length, width]
            make_object_with_cov(24, 1.5, -4.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_RECTANGLE, shape_variables=(0.8, 0.4)),
            # hull [x0, y0, x1, y1, ...], closed polygon in the object frame
            make_object_with_cov(25, 3.0, -4.0, 0.0, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_HULL,
                                 shape_variables=(-0.4, -0.3, 0.4, -0.3, 0.5, 0.1, 0.0, 0.5, -0.5, 0.2)),
            # line [length], along x, centred on the pose, rotated by 0.5 rad
            make_object_with_cov(26, 4.5, -4.0, 0.5, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_LINE, shape_variables=(0.8,)),
            # line [], unknown length (drawn with 1 m)
            make_object_with_cov(27, 5.5, -4.0, 1.57, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_LINE, shape_variables=()),
            # mesh [x0, y0, z0, x1, y1, z1, x2, y2, z2, ...], triangle list: a tetrahedron
            make_object_with_cov(28, -3.0, -2.0, 0.3, diag_cov(0.01, 0.01, 0.05),
                                 shape=Object.SHAPE_MESH, shape_variables=tetrahedron(0.5)),
        ]
        self.pub_cov_array.publish(array)

        self.angle += 0.0005


def main():
    rclpy.init()
    node = DemoPublisher()
    try:
        rclpy.spin(node)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass
    except Exception:  # noqa: B902
        if rclpy.ok():
            raise  # a real error, not ctrl-c shutting down the context while spinning
    finally:
        # ctrl-c in ros2 launch sends SIGINT twice (terminal and launch), ignore the second while shutting down
        signal.signal(signal.SIGINT, signal.SIG_IGN)
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
