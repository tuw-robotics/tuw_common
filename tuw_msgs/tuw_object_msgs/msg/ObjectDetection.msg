# Objects detected by one sensor or detector in one measurement.
std_msgs/Header header                        # acquisition time and frame of the sensor, the object poses are in this frame

float32 distance_min                          # minimum detection range [m]
float32 distance_max                          # maximum detection range [m]
float32 distance_max_id                       # maximum range up to which an id can be identified [m]

geometry_msgs/Quaternion view_direction       # view direction of the sensor in the header frame (identity if the frame looks along x)
float32 fov_horizontal                        # horizontal field of view [rad]
float32 fov_vertical                          # vertical field of view [rad]

string   type                                 # detected object type, see OBJECT_TYPE_* below

ObjectWithCovariance[] objects                # detected objects with covariance

string          sensor_type                   # sensor or detector type, see SENSOR_TYPE_* below

# object type constants
string OBJECT_TYPE_NA = na
string OBJECT_TYPE_PERSON = person
string OBJECT_TYPE_OBSTACLE = obstacle
string OBJECT_TYPE_TRAFFIC_CONE = traffic_cone
string OBJECT_TYPE_DOOR = door
string OBJECT_TYPE_SPHERE = sphere

# sensor type constants
string SENSOR_TYPE_GENERIC_LASER_2D = laser2d
string SENSOR_TYPE_GENERIC_LASER_3D = laser3d
string SENSOR_TYPE_GENERIC_MONOCULAR_VISION = mono
string SENSOR_TYPE_GENERIC_STEREO_VISION = stereo
string SENSOR_TYPE_GENERIC_RGBD = rgbd
