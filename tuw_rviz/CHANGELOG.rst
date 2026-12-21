^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Changelog for package tuw_rviz
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Forthcoming
-----------
* tuw_rviz_shapes and tuw_rviz_objects merged into one package tuw_rviz, so rviz2 lists all displays under "tuw_rviz";
  the libraries tuw_rviz_shapes and tuw_rviz_objects and the display class names are unchanged
* object displays (library tuw_rviz_objects): ObjectDetection, ObjectStamped, ObjectWithCovarianceStamped and
  ObjectWithCovarianceArray as axes, shapes and ids, option Show As; demo demo_objects.launch.py
* demos named demo_<name>: launch/demo_graph.launch.py (former demo.launch.py of tuw_rviz_shapes) and
  launch/demo_objects.launch.py, rviz configs config/rviz/demo_graph.rviz and config/rviz/demo_objects.rviz
* Contributors: Markus Bader

The entries below are from the former package tuw_rviz_shapes.

1.0.0 (2026-12-20)
------------------
* moved into the multi-package repository tuw_common (former folder tuw_rviz of tuw_robotics)
* Qt6 with Qt5 fallback, the Qt version of rviz_common (Qt6 on lyrical and rolling)
* demo node scripts/publish_demo_graph.py (former samples/PublishGraph.py) for the current tuw_graph_msgs/Graph
  (nodes and edges), installed; RViz2 configs in config/rviz (graph_demo.rviz new, shape_array.rviz with the
  current class name), installed; launch/demo.launch.py starts the demo node and rviz2; README
* LICENSE file in the package
* Contributors: Markus Bader

0.0.2 (2024-11-28)
------------------
* first commit
  tuw_debug removed
  ament export fixed
  viz added
  shape array plugin added
  minor
  pose rviz plugin added
  rviz
  header barrier updated
  header uodate
  code formated
  namespace fixed
  ready for release
  first commit
  tuw_debug removed
  ament export fixed
  viz added
  shape array plugin added
  minor
  pose rviz plugin added
  rviz
  header barrier updated
  header uodate
  code formated
  namespace fixed
  ready for release
* Contributors: Markus Bader
