# tuw_rviz_objects

RViz2 displays for `tuw_object_msgs`. Every object is shown as axes at its pose (red x, green y, blue z) and/or as its shape,
relative to the frame of the message header. Only the objects of the last message are shown.
The covariance is not shown, the ids only with `Show Id`, the shape only with `Show Shape`.

| Display | Message |
|---|---|
| `tuw_rviz_objects/ObjectDetection` | `tuw_object_msgs/msg/ObjectDetection` |
| `tuw_rviz_objects/ObjectStamped` | `tuw_object_msgs/msg/ObjectStamped` |
| `tuw_rviz_objects/ObjectWithCovarianceArray` | `tuw_object_msgs/msg/ObjectWithCovarianceArray` |

An unset orientation (all quaternion components zero) is shown as identity.

## Properties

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

  * `Shape Color` color of the shapes. default `0; 204; 204`
  * `Shape Alpha` alpha of the shapes (0 transparent, 1 opaque). default `0.8`

## Demo

`scripts/send_demo_msgs.py` publishes demo messages on `object_detection` (`ObjectDetection`, frame `base_link`),
`object_stamped` (`ObjectStamped`, frame `base_link`) and `object_cov_array` (`ObjectWithCovarianceArray`, frame `map`)
and the tf `map -> base_link`. The launch file starts it together with rviz2 and `config/rviz/demo.rviz`.

```bash
ros2 launch tuw_rviz_objects demo.launch.py
ros2 launch tuw_rviz_objects demo.launch.py rviz:=false   # only the demo node
```

## Usage

In RViz2: **Add** → **By display type** → `tuw_rviz_objects`, or **By topic** for a topic of one of the message types.

Test messages:

```bash
ros2 topic pub -r 1 /objects tuw_object_msgs/msg/ObjectDetection \
  "{header: {frame_id: map}, objects: [{object: {pose: {position: {x: 1.0}, orientation: {w: 1.0}}}}]}"
ros2 topic pub -r 1 /object tuw_object_msgs/msg/ObjectStamped \
  "{header: {frame_id: map}, object: {pose: {position: {x: -1.0}, orientation: {z: 0.707, w: 0.707}}}}"
```
