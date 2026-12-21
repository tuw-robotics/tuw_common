// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#ifndef TUW_RVIZ_OBJECTS__OBJECTS_AXES_VISUAL_HPP_
#define TUW_RVIZ_OBJECTS__OBJECTS_AXES_VISUAL_HPP_

#include <cstdint>
#include <memory>
#include <vector>

#include <OgreColourValue.h>
#include <OgreMaterial.h>
#include <OgreQuaternion.h>
#include <OgreVector.h>

#include "geometry_msgs/msg/pose.hpp"
#include "tuw_object_msgs/msg/object.hpp"

namespace Ogre
{
class ManualObject;
class SceneManager;
class SceneNode;
}  // namespace Ogre

namespace rviz_rendering
{
class Axes;
class BillboardLine;
class MovableText;
class Shape;
}  // namespace rviz_rendering

namespace tuw_rviz_objects
{

/// Shows a set of objects (poses relative to the message frame) as axes and/or as their shape.
/// Used by all displays of this package, only the objects of the last message are shown.
/// Shapes drawn (shape_variables in brackets), all other shapes are not drawn:
///   SHAPE_POINT [], SHAPE_CIRCLE [radius], SHAPE_ELLIPSE [radius1, radius2], SHAPE_SQUARE [width],
///   SHAPE_RECTANGLE [length, width], SHAPE_HULL [x0, y0, x1, y1, ...], SHAPE_LINE [] or [length]
///   (the 2D shapes flat in the xy plane of the object),
///   SHAPE_SPHERE [radius], SHAPE_ELLIPSOID [radius1, radius2, radius3], SHAPE_CUBE [width], SHAPE_BOX [length, width, height],
///   SHAPE_MESH [x0, y0, z0, x1, y1, z1, x2, y2, z2, ...] (triangle list)
class ObjectsAxesVisual
{
public:
  ObjectsAxesVisual(Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node);
  ~ObjectsAxesVisual();

  /// replaces the shown objects, one axes (or shape) per object
  void setObjects(const std::vector<tuw_object_msgs::msg::Object> & objects);

  /// replaces the shown objects by poses without shape (always shown as axes)
  void setPoses(const std::vector<geometry_msgs::msg::Pose> & poses);

  /// pose of the message frame relative to the fixed frame
  void setFramePosition(const Ogre::Vector3 & position);
  void setFrameOrientation(const Ogre::Quaternion & orientation);

  /// length and radius of the axes [m]
  void setAxes(float length, float radius);

  /// show the axes of the objects
  void setShowAxes(bool show);

  /// draw the shape of an object (if the shape is supported), independent of the axes
  void setShowShapes(bool show);

  /// colour and alpha of the shapes
  void setShapeColor(const Ogre::ColourValue & color);

  /// if enabled, all objects are drawn with this shape and shape variables instead of their own
  /// (shapes are then drawn even if setShowShapes is false)
  void setShapeOverride(bool enabled, int32_t shape, const std::vector<double> & shape_variables);

  /// show the ids of an object as text above it (comma separated, nothing if it has no ids)
  void setShowIds(bool show);

  /// colour and character height [m] of the ids
  void setIdStyle(const Ogre::ColourValue & color, float size);

  /// removes all objects
  void clear();

private:
  /// one shown object: axes and, if shown, its shape
  struct Entry
  {
    std::unique_ptr<rviz_rendering::Axes> axes;
    std::unique_ptr<rviz_rendering::Shape> shape;
    std::unique_ptr<rviz_rendering::BillboardLine> line;  ///< SHAPE_HULL and SHAPE_LINE
    Ogre::SceneNode * mesh_node{nullptr};  ///< SHAPE_MESH, nullptr if none
    Ogre::ManualObject * mesh{nullptr};
    Ogre::MaterialPtr mesh_material;
    int shape_type{-1};  ///< rviz_rendering::Shape::Type of shape, -1 if none
    Ogre::SceneNode * text_node{nullptr};  ///< node of the id text, nullptr if none
    std::unique_ptr<rviz_rendering::MovableText> text;
  };

  /// removes the id text of an entry
  void destroyText(Entry & e);

  /// removes the mesh of an entry
  void destroyMesh(Entry & e);

  /// draws the triangle list of a SHAPE_MESH, false if the shape variables are no triangle list
  bool updateMesh(Entry & e, const tuw_object_msgs::msg::Object & o, const Ogre::Vector3 & position, const Ogre::Quaternion & q);

  /// updates the scene from objects_
  void update();

  Ogre::SceneManager * scene_manager_;
  Ogre::SceneNode * frame_node_;
  std::vector<tuw_object_msgs::msg::Object> objects_;
  std::vector<Entry> entries_;
  float length_{0.1f};
  float radius_{0.01f};
  bool show_axes_{true};
  bool show_shapes_{false};
  Ogre::ColourValue shape_color_{0.0f, 0.8f, 0.8f, 0.8f};
  bool override_shape_{false};
  int32_t override_shape_type_{0};
  std::vector<double> override_shape_variables_;
  bool show_ids_{false};
  Ogre::ColourValue id_color_{0.9f, 0.9f, 0.9f, 1.0f};
  float id_size_{0.2f};
};

}  // namespace tuw_rviz_objects

#endif  // TUW_RVIZ_OBJECTS__OBJECTS_AXES_VISUAL_HPP_
