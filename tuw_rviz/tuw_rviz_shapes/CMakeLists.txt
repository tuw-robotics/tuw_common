cmake_minimum_required(VERSION 3.8...3.28)
project(tuw_rviz_shapes)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(yaml_cpp_vendor REQUIRED)
find_package(ament_cmake REQUIRED)
find_package(rcpputils)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(tuw_object_msgs REQUIRED)
find_package(tuw_graph_msgs REQUIRED)
find_package(rviz_common REQUIRED)
find_package(rviz_default_plugins REQUIRED)
find_package(rviz_rendering REQUIRED)

# use the Qt version rviz_common was built with: Qt6 (lyrical, rolling), Qt5 (humble, jazzy)
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
  set(QT_WIDGETS Qt6::Widgets)
else()
  find_package(Qt5 REQUIRED COMPONENTS Widgets)
  set(QT_WIDGETS Qt5::Widgets)
endif()

## This setting causes Qt's "MOC" generation to happen automatically, which is required for
## Qt's signal/slot connections to work. The headers with Q_OBJECT are listed in add_library.
set(CMAKE_AUTOMOC ON)

set(tuw_rviz_headers_to_moc
  include/tuw_shape_array/shape_array_display.hpp
  include/tuw_graph/graph_display.hpp
)

## Here we specify the list of source files.
## The generated MOC files are included automatically as headers.
set(tuw_rviz_source_files
src/tuw_shape_array/shape_array_display.cpp
src/tuw_shape_array/shape_array_display_selection_handler.cpp
src/tuw_graph/graph_display.cpp
src/tuw_graph/graph_display_selection_handler.cpp
)

add_library(${PROJECT_NAME} SHARED
  ${tuw_rviz_headers_to_moc}
  ${tuw_rviz_source_files}
)

target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  ${QT_WIDGETS}
  rviz_ogre_vendor::OgreMain
  rviz_ogre_vendor::OgreOverlay
  rviz_common::rviz_common
)

# Causes the visibility macros to use dllexport rather than dllimport (for Windows, when your plugin should be used as library)
target_compile_definitions(${PROJECT_NAME} PRIVATE "RVIZ_DEFAULT_PLUGINS_BUILDING_LIBRARY")


target_link_libraries(${PROJECT_NAME} PUBLIC
  ${rcpputils_TARGETS}
  ${rclcpp_TARGETS}
  ${rviz_common_TARGETS}
  ${rviz_rendering_TARGETS}
  ${rviz_default_plugins_TARGETS}
  ${yaml_cpp_vendor_TARGETS}
  ${tuw_object_msgs_TARGETS}
  ${tuw_graph_msgs_TARGETS}
)

# Export the plugin to be imported by rviz2
pluginlib_export_plugin_description_file(rviz_common plugins_description.xml)

# Export old-style CMake variables
ament_export_include_directories("include/${PROJECT_NAME}")

# Export modern CMake targets
ament_export_targets(${PROJECT_NAME} HAS_LIBRARY_TARGET)

ament_export_dependencies(
  rcpputils
  rclcpp
  rviz_common
  rviz_rendering
  tuw_object_msgs
  tuw_graph_msgs
)

install(
  TARGETS ${PROJECT_NAME}
  EXPORT ${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(
  DIRECTORY include/
  DESTINATION include/${PROJECT_NAME}
)

install(
  DIRECTORY icons config launch
  DESTINATION share/${PROJECT_NAME}
)

# demo node: ros2 run tuw_rviz_shapes publish_demo_graph.py
install(PROGRAMS scripts/publish_demo_graph.py
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  list(APPEND AMENT_LINT_AUTO_EXCLUDE ament_cmake_uncrustify)
  ament_lint_auto_find_test_dependencies()
  find_package(ament_cmake_uncrustify REQUIRED)
  ament_uncrustify(MAX_LINE_LENGTH 200)
endif()

ament_package()
