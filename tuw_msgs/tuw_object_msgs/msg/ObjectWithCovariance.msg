# An object in 3D space with uncertainty.

Object object

# Covariances are stored row-major and are empty if unknown.
# A 3x3 matrix (9 values) uses the planar parameters
#   (x, y, rotation about the Z axis).
# A 6x6 matrix (36 values) uses
#   (x, y, z, rotation about the X axis, rotation about the Y axis, rotation about the Z axis);
#   the rotations use a fixed-axis representation.
# For the twist the same order is used with linear and angular velocities.

float64[] covariance_pose   # pose covariance, 3x3 or 6x6 (empty if unknown)
float64[] covariance_twist  # twist covariance, 3x3 or 6x6 (empty if unknown)
float64[] correlation       # cross-covariance between pose (rows) and twist (columns), 3x3 or 6x6 (empty if unknown)
