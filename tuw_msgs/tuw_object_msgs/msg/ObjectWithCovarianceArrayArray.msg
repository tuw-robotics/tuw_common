# A list of object lists, e.g. one ObjectWithCovarianceArray per sensor or per time step.
# Each element carries its own header.
std_msgs/Header header       # time and frame of the whole collection
ObjectWithCovarianceArray[] objects_array
