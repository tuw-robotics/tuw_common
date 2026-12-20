# tuw_common

Common ROS 2 packages of [TU Wien Robotics](https://github.com/tuw-robotics): a geometry library, message
definitions and RViz2 plugins to visualize them. `tuw_common` is the metapackage of this repository and depends on
all other packages.

> [!NOTE]
> **Work in progress.** This repository replaces the separate repositories
> [tuw_geometry](https://github.com/tuw-robotics/tuw_geometry), [tuw_msgs](https://github.com/tuw-robotics/tuw_msgs)
> and [tuw_rviz_plugins](https://github.com/tuw-robotics/tuw_rviz_plugins). Their packages are being moved here;
> until the first release of `tuw_common`, use the old repositories.

## Packages

| Package | Description | Former repository |
|---|---|---|
| `tuw_common` | Metapackage, depends on all packages of this repository | — |
| `tuw_geometry` | Classes to handle and visualize 2D and 3D objects such as points, poses and lines, and a plot window for debugging | tuw_geometry |
| `tuw_msgs` | Metapackage of the message packages, with libraries to read and write them as files | tuw_msgs |
| `tuw_airskin_msgs` | Messages for AIRSKIN pads: info, pressures, colors | tuw_msgs |
| `tuw_geo_msgs` | GeoJSON messages (feature, geometry, properties) | tuw_msgs |
| `tuw_geometry_msgs` | Line segments and weighted poses with covariance | tuw_msgs |
| `tuw_graph_msgs` | Graphs (nodes, edges) and the service `GetGraph` | tuw_msgs |
| `tuw_multi_robot_msgs` | Multi-robot routing: graphs, routes, route progress, orders, stations, robot goals and info | tuw_msgs |
| `tuw_nav_msgs` | Navigation and control: splines, route segments, controller state, drive commands | tuw_msgs |
| `tuw_object_map_msgs` | Maps of objects with geo points, GeoJSON export and the service `GetObjects` | tuw_msgs |
| `tuw_object_msgs` | Objects, object detections, shapes (with covariance) and the service `GetShapeArray` | tuw_msgs |
| `tuw_std_msgs` | Parameters (name/value) and the service `GetParameterFloat64` | tuw_msgs |
| `tuw_graph_rviz_plugins` | RViz2 display `Graph` for `tuw_graph_msgs` | tuw_rviz_plugins |
| `tuw_multi_robot_rviz_plugins` | RViz2 display `Graph` for `tuw_multi_robot_msgs` | tuw_rviz_plugins |
| `tuw_object_map_rviz_plugins` | RViz2 display `ObjectMap` for `tuw_object_map_msgs` | tuw_rviz_plugins |
| `tuw_object_rviz_plugins` | RViz2 display `ShapeArray` for `tuw_object_msgs` | tuw_rviz_plugins |
| `tuw_pose_rviz_plugins` | RViz2 display `Pose` | tuw_rviz_plugins |

## Build

```bash
cd ~/ros2_ws/src
git clone -b lyrical https://github.com/tuw-robotics/tuw_common.git
cd ~/ros2_ws
rosdep install --from-paths src --ignore-src -y
colcon build --packages-up-to tuw_common   # all packages, tuw_common is the metapackage
```

## Branches

| Branch | Use |
|---|---|
| `lyrical`, `rolling` | release branches, released with bloom for the ROS 2 distribution of the same name |
| `lyrical-devel`, `rolling-devel` | development; changes are made here and then merged into the release branches |

## License

BSD-3-Clause, see the `LICENSE` file of each package.
