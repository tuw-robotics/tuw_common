# tuw_common

Common ROS 2 packages of [TU Wien Robotics](https://github.com/tuw-robotics): a geometry library, message
definitions and RViz2 plugins to visualize them. `tuw_common` is the metapackage of this repository and depends on
all other packages.

> [!NOTE]
> **Work in progress.** This repository replaces the separate repositories
> [tuw_geometry](https://github.com/tuw-robotics/tuw_geometry), [tuw_msgs](https://github.com/tuw-robotics/tuw_msgs)
> and the RViz2 plugins of [tuw_robotics](https://github.com/tuw-robotics/tuw_robotics) (`tuw_rviz/`).
> Their packages are being moved here;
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
| `tuw_rviz` | RViz2 displays `ObjectDetection`, `ObjectStamped`, `ObjectWithCovarianceStamped`, `ObjectWithCovarianceArray` (objects as axes, shapes and ids) and `ShapeArray` (`tuw_object_msgs`), `Graph` (`tuw_graph_msgs`); former packages `tuw_rviz_shapes` and `tuw_rviz_objects` | tuw_robotics (`tuw_rviz/`) |

## License

BSD-3-Clause, see the `LICENSE` file of each package.
