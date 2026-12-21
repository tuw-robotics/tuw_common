cmake_minimum_required(VERSION 3.8...3.28)
project(tuw_rviz)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rcpputils REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rviz_common REQUIRED)
find_package(rviz_default_plugins REQUIRED)
find_package(rviz_ogre_vendor REQUIRED)
find_package(rviz_rendering REQUIRED)
find_package(tuw_graph_msgs REQUIRED)
find_package(tuw_object_msgs REQUIRED)
find_package(yaml_cpp_vendor REQUIRED)

# use the Qt version rviz_common was built with: Qt6 (lyrical, rolling), Qt5 (humble, jazzy)
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
  set(QT_WIDGETS Qt6::Widgets)
else()
  find_package(Qt5 REQUIRED COMPONENTS Widgets)
  set(QT_WIDGETS Qt5::Widgets)
endif()

# Qt's moc is needed for the signal/slot connections of the displays,
# headers with Q_OBJECT are listed in add_library so that AUTOMOC finds them
set(CMAKE_AUTOMOC ON)
add_definitions(-DQT_NO_KEYWORDS)

# Both libraries are plugins of this package, so rviz2 lists all displays under "tuw_rviz".

# library tuw_rviz_objects: displays tuw_rviz_objects/ObjectDetection, ObjectStamped,
# ObjectWithCovarianceStamped and ObjectWithCovarianceArray
add_library(tuw_rviz_objects SHARED
  include/tuw_rviz_objects/object_detection_display.hpp
  include/tuw_rviz_objects/object_stamped_display.hpp
  include/tuw_rviz_objects/object_with_covariance_stamped_display.hpp
  include/tuw_rviz_objects/object_with_covariance_array_display.hpp
  include/tuw_rviz_objects/shape_as_property.hpp
  src/tuw_rviz_objects/objects_axes_visual.cpp
  src/tuw_rviz_objects/shape_as_property.cpp
  src/tuw_rviz_objects/object_detection_display.cpp
  src/tuw_rviz_objects/object_stamped_display.cpp
  src/tuw_rviz_objects/object_with_covariance_stamped_display.cpp
  src/tuw_rviz_objects/object_with_covariance_array_display.cpp
)
target_compile_features(tuw_rviz_objects PUBLIC cxx_std_17)
target_include_directories(tuw_rviz_objects PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(tuw_rviz_objects PRIVATE
  ${geometry_msgs_TARGETS}
  ${tuw_object_msgs_TARGETS}
  pluginlib::pluginlib
  rviz_common::rviz_common
  rviz_ogre_vendor::OgreMain
  rviz_rendering::rviz_rendering
  ${QT_WIDGETS}
)

# library tuw_rviz_shapes: displays tuw_shape_array/ShapeArray and tuw_graph/Graph
add_library(tuw_rviz_shapes SHARED
  include/tuw_shape_array/shape_array_display.hpp
  include/tuw_graph/graph_display.hpp
  src/tuw_shape_array/shape_array_display.cpp
  src/tuw_shape_array/shape_array_display_selection_handler.cpp
  src/tuw_graph/graph_display.cpp
  src/tuw_graph/graph_display_selection_handler.cpp
)
target_include_directories(tuw_rviz_shapes PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
# causes the visibility macros to use dllexport rather than dllimport (Windows)
target_compile_definitions(tuw_rviz_shapes PRIVATE "RVIZ_DEFAULT_PLUGINS_BUILDING_LIBRARY")
target_link_libraries(tuw_rviz_shapes PRIVATE
  ${QT_WIDGETS}
  rviz_ogre_vendor::OgreMain
  rviz_ogre_vendor::OgreOverlay
  ${rcpputils_TARGETS}
  ${rclcpp_TARGETS}
  rviz_common::rviz_common
  ${rviz_rendering_TARGETS}
  ${rviz_default_plugins_TARGETS}
  ${yaml_cpp_vendor_TARGETS}
  ${tuw_object_msgs_TARGETS}
  ${tuw_graph_msgs_TARGETS}
)

# one plugin description for both libraries
pluginlib_export_plugin_description_file(rviz_common plugin_description.xml)

install(TARGETS tuw_rviz_objects tuw_rviz_shapes
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# rviz2 looks for the display icons in share/<package>/icons/classes/<class name>.png
install(DIRECTORY icons config launch
  DESTINATION share/${PROJECT_NAME}
)

# demos: ros2 launch tuw_rviz demo_objects.launch.py, ros2 launch tuw_rviz demo_graph.launch.py
install(PROGRAMS scripts/publish_demo_objects.py scripts/publish_demo_graph.py
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # skip the copyright check and cpplint (not all files have a copyright header yet)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  list(APPEND AMENT_LINT_AUTO_EXCLUDE ament_cmake_uncrustify)
  ament_lint_auto_find_test_dependencies()
  find_package(ament_cmake_uncrustify REQUIRED)
  ament_uncrustify(MAX_LINE_LENGTH 200)
endif()

ament_package()
