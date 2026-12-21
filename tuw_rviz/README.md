# tuw_rviz

RViz2 displays for [tuw_msgs](../tuw_msgs). In the rviz2 dialog **Add** → **By display type** all of them are listed under `tuw_rviz`.

| Display | Message | Library |
|---|---|---|
| `tuw_rviz_objects/ObjectDetection` | `tuw_object_msgs/msg/ObjectDetection` | `tuw_rviz_objects` |
| `tuw_rviz_objects/ObjectStamped` | `tuw_object_msgs/msg/ObjectStamped` | `tuw_rviz_objects` |
| `tuw_rviz_objects/ObjectWithCovarianceStamped` | `tuw_object_msgs/msg/ObjectWithCovarianceStamped` | `tuw_rviz_objects` |
| `tuw_rviz_objects/ObjectWithCovarianceArray` | `tuw_object_msgs/msg/ObjectWithCovarianceArray` | `tuw_rviz_objects` |
| `tuw_shape_array/ShapeArray` | `tuw_object_msgs/msg/ShapeArray` | `tuw_rviz_shapes` |
| `tuw_graph/Graph` | `tuw_graph_msgs/msg/Graph` | `tuw_rviz_shapes` |

The display names (class names in `.rviz` files) are the same as in the former packages `tuw_rviz_objects` and
`tuw_rviz_shapes`, so existing rviz configs still work.

## Object displays

Every object is shown as axes at its pose (red x, green y, blue z) and/or as its shape,
relative to the frame of the message header. Only the objects of the last message are shown.
The covariance is not shown, the ids only with `Show Id`, the shape only with `Show Shape` or `Show As`.
An unset orientation (all quaternion components zero) is shown as identity.

### Properties

* `Show Axes` show the axes of the objects. default `true`
* `Axes Length` length of each axis [m]. default `0.1`
* `Axes Radius` radius of each axis [m]. default `0.01`
* `Show Id` show the ids of an object as text above it (comma separated, nothing if the object has no ids). default `false`
  * `Id Color` color of the ids. default `230; 230; 230`
  * `Id Size` character height of the ids [m]. default `0.2`
* `Show Shape` draw the shape of an object, independent of `Show Axes` (both can be shown). default `false`.
  Other shapes, or missing or invalid shape variables, are not drawn. Drawn shapes, in the frame of the object:

  | Shape | `shape_variables` | Drawn as |
  |---|---|---|
  | `SHAPE_POINT` | `[]` | small sphere (0.05 m) |
  | `SHAPE_CIRCLE` | `[radius]` | flat disk in the xy plane |
  | `SHAPE_ELLIPSE` | `[radius1, radius2]` (semi-axes along x, y) | flat elliptic disk in the xy plane |
  | `SHAPE_SQUARE` | `[width]` | flat square in the xy plane |
  | `SHAPE_RECTANGLE` | `[length, width]` (along x, y) | flat rectangle in the xy plane |
  | `SHAPE_HULL` | `[x0, y0, x1, y1, ...]` (at least 3 points) | closed polygon line in the xy plane |
  | `SHAPE_LINE` | `[]` or `[length]` | line along x, centred on the pose, 1 m if the length is unknown |
  | `SHAPE_SPHERE` | `[radius]` | sphere |
  | `SHAPE_ELLIPSOID` | `[radius1, radius2, radius3]` (semi-axes along x, y, z) | ellipsoid |
  | `SHAPE_CUBE` | `[width]` | cube |
  | `SHAPE_BOX` | `[length, width, height]` | box |
  | `SHAPE_MESH` | `[x0, y0, z0, x1, y1, z1, x2, y2, z2, ...]` (triangle list, 9 values per triangle) | triangles, lit from both sides |

  * `Shape Color` color of the shapes. default `0; 204; 204`
  * `Shape Alpha` alpha of the shapes (0 transparent, 1 opaque). default `0.8`
* `Show As` draw all objects with the shape selected here instead of the shape in the message, also if `Show Shape` is off
  (color and alpha from `Show Shape`). default `false`.
  If checked, `Shape` selects the shape and only its parameters are shown:
  `Radius`, `Radius 1..3`, `Length`, `Width`, `Height` [m], `Hull Points` (`x0, y0, x1, y1, ...`)
  or `Mesh Triangles` (`x0, y0, z0, x1, y1, z1, x2, y2, z2, ...`).
  For `SHAPE_LINE` a `Length` of 0 means unknown length.

### Demo

`scripts/publish_demo_objects.py` publishes demo messages on `object_detection` (`ObjectDetection`, frame `base_link`),
`object_stamped` (`ObjectStamped`, frame `base_link`),
`object_cov_stamped` (`ObjectWithCovarianceStamped`, frame `map`) and `object_cov_array` (`ObjectWithCovarianceArray`, frame `map`)
and the tf `map -> base_link`. The launch file starts it together with rviz2 and `config/rviz/objects_demo.rviz`.

```bash
ros2 launch tuw_rviz objects_demo.launch.py
ros2 launch tuw_rviz objects_demo.launch.py rviz:=false   # only the demo node
```

Test messages:

```bash
ros2 topic pub -r 1 /objects tuw_object_msgs/msg/ObjectDetection \
  "{header: {frame_id: map}, objects: [{object: {pose: {position: {x: 1.0}, orientation: {w: 1.0}}}}]}"
ros2 topic pub -r 1 /object tuw_object_msgs/msg/ObjectStamped \
  "{header: {frame_id: map}, object: {pose: {position: {x: -1.0}, orientation: {z: 0.707, w: 0.707}}}}"
```

## Graph and ShapeArray displays

`tuw_graph/Graph` shows the nodes and edges of a `tuw_graph_msgs/Graph`,
`tuw_shape_array/ShapeArray` the shapes of a `tuw_object_msgs/ShapeArray` (example config `config/rviz/shape_array.rviz`).

### Demo

```bash
ros2 launch tuw_rviz graph_demo.launch.py
```

Starts the demo node [`publish_demo_graph.py`](scripts/publish_demo_graph.py), which publishes a graph with six nodes
and seven edges on `/graph`, and rviz2 with [`graph_demo.rviz`](config/rviz/graph_demo.rviz), which shows it with the
`Graph` display.
