# tuw_rviz_shapes

RViz2 displays for [tuw_msgs](../../tuw_msgs): `tuw_graph/Graph` (`tuw_graph_msgs/Graph`) and
`tuw_shape_array/ShapeArray` (`tuw_object_msgs/ShapeArray`).

## Test the plugin

```bash
ros2 launch tuw_rviz_shapes demo.launch.py
```

Starts the demo node [`publish_demo_graph.py`](scripts/publish_demo_graph.py), which publishes a graph with six nodes
and seven edges on `/graph`, and rviz2 with [`graph_demo.rviz`](config/rviz/graph_demo.rviz), which shows it with the
`Graph` display.
