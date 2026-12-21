cmake_minimum_required(VERSION 3.8...3.28)
project(tuw_rviz_objects)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rviz_common REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rviz_ogre_vendor REQUIRED)
find_package(rviz_rendering REQUIRED)
find_package(tuw_object_msgs REQUIRED)

# use the Qt version rviz_common was built with: Qt6 (lyrical, rolling), Qt5 (humble, jazzy)
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
  set(QT_WIDGETS Qt6::Widgets)
else()
  find_package(Qt5 REQUIRED COMPONENTS Widgets)
  set(QT_WIDGETS Qt5::Widgets)
endif()

# Qt's moc is needed for the signal/slot connections of the displays
set(CMAKE_AUTOMOC ON)
add_definitions(-DQT_NO_KEYWORDS)

add_library(${PROJECT_NAME} SHARED
  # headers with Q_OBJECT are listed so that AUTOMOC finds them
  include/tuw_rviz_objects/object_detection_display.hpp
  include/tuw_rviz_objects/object_stamped_display.hpp
  include/tuw_rviz_objects/object_with_covariance_array_display.hpp
  src/objects_axes_visual.cpp
  src/object_detection_display.cpp
  src/object_stamped_display.cpp
  src/object_with_covariance_array_display.cpp
)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(${PROJECT_NAME} PRIVATE
  ${geometry_msgs_TARGETS}
  ${tuw_object_msgs_TARGETS}
  pluginlib::pluginlib
  rviz_common::rviz_common
  rviz_ogre_vendor::OgreMain
  rviz_rendering::rviz_rendering
  ${QT_WIDGETS}
)

pluginlib_export_plugin_description_file(rviz_common plugin_description.xml)

install(TARGETS ${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# rviz2 looks for the display icons in share/<package>/icons/classes/<class name>.png
install(DIRECTORY icons config launch
  DESTINATION share/${PROJECT_NAME}
)

# demo: scripts/send_demo_msgs.py and launch/demo.launch.py
install(PROGRAMS scripts/send_demo_msgs.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
