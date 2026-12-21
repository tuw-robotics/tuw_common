# An object in 3D space.
# The pose and twist are given in the frame of the header of the enclosing message
# (e.g. ObjectStamped, ObjectWithCovarianceStamped, ObjectDetection).
# Units: [m] for lengths and positions, [rad] for angles.
int32[] ids                  # possible ids of the object (empty if no id could be identified or assigned)
int32   shape                # shape type, one of the SHAPE_* constants below
float64[] shape_variables    # shape parameters, their meaning depends on the shape type (listed below)
float64[] ids_confidence     # confidence of each id in ids, in [0, 1] (same length as ids)
geometry_msgs/Pose pose      # pose of the object, the shape is defined in this object frame
geometry_msgs/Twist twist    # twist of the object

# SHAPE_TYPE                       # SHAPE_VARIABLES
# ====================================================
# 2D shapes, drawn in the xy plane of the object frame
int32 SHAPE_UNKOWN           = 0   # [] (unknown shape)
int32 SHAPE_POINT            = 1   # [] (a point at the pose)
int32 SHAPE_CIRCLE           = 2   # [radius]
int32 SHAPE_ELLIPSE          = 3   # [radius1, radius2] (semi-axes along x, y of the object)
int32 SHAPE_SQUARE           = 4   # [width] (centred on the pose)
int32 SHAPE_RECTANGLE        = 5   # [length, width] (along x, y of the object, centred on the pose)
int32 SHAPE_HULL             = 6   # [x0, y0, x1, y1, ...] (closed polygon, points in the object frame)
int32 SHAPE_LINE             = 7   # [] or [length] (along x of the object, centred on the pose, [] = unknown length)

# 3D shapes, centred on the pose
int32 SHAPE_SPHERE           = 102 # [radius]
int32 SHAPE_ELLIPSOID        = 103 # [radius1, radius2, radius3] (semi-axes along x, y, z of the object)
int32 SHAPE_CUBE             = 104 # [width]
int32 SHAPE_BOX              = 105 # [length, width, height] (along x, y, z of the object)
int32 SHAPE_MESH             = 106 # [x0, y0, z0, x1, y1, z1, x2, y2, z2, ...] (triangle list, 9 values per triangle, in the object frame)

# Semantic shapes
int32 SHAPE_TRAFFIC_CONE     = 201 # [radius1, radius2, height, color] (color: 1 = blue, 2 = yellow, 3 = red)
int32 SHAPE_DOOR             = 202 # [width, height, opening angle (0 = closed), number of door leaves, direction (0 = clockwise, 1 = counterclockwise)]
int32 SHAPE_PERSON           = 203 # []
int32 SHAPE_VEHICLE          = 204 # []
int32 SHAPE_FIDUCIAL         = 205 # []
int32 SHAPE_CONE             = 206 # [radius, height]
int32 SHAPE_MAP_DOOR         = 212 # door already in the map, same variables as SHAPE_DOOR
