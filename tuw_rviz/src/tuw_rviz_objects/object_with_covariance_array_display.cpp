// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#include "tuw_rviz_objects/object_with_covariance_array_display.hpp"

#include <vector>

#include "rviz_common/display_context.hpp"
#include "rviz_common/frame_manager_iface.hpp"
#include "rviz_common/properties/bool_property.hpp"
#include "rviz_common/properties/color_property.hpp"
#include "rviz_common/properties/float_property.hpp"

#include "tuw_rviz_objects/objects_axes_visual.hpp"
#include "tuw_rviz_objects/shape_as_property.hpp"

namespace tuw_rviz_objects
{

ObjectWithCovarianceArrayDisplay::ObjectWithCovarianceArrayDisplay()
{
  show_axes_property_ = new rviz_common::properties::BoolProperty(
    "Show Axes", true, "Show the axes of the objects.", this, SLOT(updateVisual()));
  axes_length_property_ = new rviz_common::properties::FloatProperty(
    "Axes Length", 0.1f, "Length of each axis [m].", this, SLOT(updateVisual()));
  axes_length_property_->setMin(0.0001f);
  axes_radius_property_ = new rviz_common::properties::FloatProperty(
    "Axes Radius", 0.01f, "Radius of each axis [m].", this, SLOT(updateVisual()));
  axes_radius_property_->setMin(0.0001f);
  show_id_property_ = new rviz_common::properties::BoolProperty(
    "Show Id", false, "Show the ids of an object as text above it.", this, SLOT(updateVisual()));
  id_color_property_ = new rviz_common::properties::ColorProperty(
    "Id Color", QColor(230, 230, 230), "Color of the ids.", show_id_property_, SLOT(updateVisual()), this);
  id_size_property_ = new rviz_common::properties::FloatProperty(
    "Id Size", 0.2f, "Character height of the ids [m].", show_id_property_, SLOT(updateVisual()), this);
  id_size_property_->setMin(0.001f);
  show_shape_property_ = new rviz_common::properties::BoolProperty(
    "Show Shape", false,
    "Draw the shape of an object (independent of the axes): SHAPE_POINT, SHAPE_CIRCLE, SHAPE_ELLIPSE, SHAPE_SQUARE, "
    "SHAPE_RECTANGLE, SHAPE_HULL, SHAPE_LINE, SHAPE_SPHERE, SHAPE_ELLIPSOID, SHAPE_CUBE, SHAPE_BOX and SHAPE_MESH "
    "(shape_variables see tuw_object_msgs/Object). Other shapes are not drawn.",
    this, SLOT(updateVisual()));
  shape_color_property_ = new rviz_common::properties::ColorProperty(
    "Shape Color", QColor(0, 204, 204), "Color of the shapes.", show_shape_property_, SLOT(updateVisual()), this);
  shape_alpha_property_ = new rviz_common::properties::FloatProperty(
    "Shape Alpha", 0.8f, "Alpha of the shapes, 0 is transparent and 1 is opaque.", show_shape_property_, SLOT(updateVisual()), this);
  shape_alpha_property_->setMin(0.0f);
  shape_alpha_property_->setMax(1.0f);
  shape_as_property_ = new ShapeAsProperty(this, SLOT(updateVisual()), this);
}

ObjectWithCovarianceArrayDisplay::~ObjectWithCovarianceArrayDisplay() = default;

void ObjectWithCovarianceArrayDisplay::onInitialize()
{
  MFDClass::onInitialize();
  visual_ = std::make_unique<ObjectsAxesVisual>(scene_manager_, scene_node_);
  updateVisual();
}

void ObjectWithCovarianceArrayDisplay::reset()
{
  MFDClass::reset();
  if (visual_) {
    visual_->clear();
  }
}

void ObjectWithCovarianceArrayDisplay::updateVisual()
{
  if (!visual_) {
    return;
  }
  visual_->setAxes(axes_length_property_->getFloat(), axes_radius_property_->getFloat());
  visual_->setShowAxes(show_axes_property_->getBool());
  visual_->setIdStyle(id_color_property_->getOgreColor(), id_size_property_->getFloat());
  visual_->setShowIds(show_id_property_->getBool());
  Ogre::ColourValue color = shape_color_property_->getOgreColor();
  color.a = shape_alpha_property_->getFloat();
  visual_->setShapeColor(color);
  int32_t shape_as = 0;
  std::vector<double> shape_as_variables;
  const bool show_as = shape_as_property_->getShape(shape_as, shape_as_variables);
  visual_->setShapeOverride(show_as, shape_as, shape_as_variables);
  visual_->setShowShapes(show_shape_property_->getBool());
  context_->queueRender();
}

void ObjectWithCovarianceArrayDisplay::processMessage(tuw_object_msgs::msg::ObjectWithCovarianceArray::ConstSharedPtr msg)
{
  // pose of the message frame relative to the fixed frame
  Ogre::Quaternion orientation;
  Ogre::Vector3 position;
  if (!context_->getFrameManager()->getTransform(msg->header, position, orientation)) {
    setMissingTransformToFixedFrame(msg->header.frame_id);
    return;
  }
  setTransformOk();

  std::vector<tuw_object_msgs::msg::Object> objects;
  for (const auto & o : msg->objects) {
    objects.push_back(o.object);
  }
  visual_->setObjects(objects);
  visual_->setFramePosition(position);
  visual_->setFrameOrientation(orientation);

  context_->queueRender();
}

}  // namespace tuw_rviz_objects

#include <pluginlib/class_list_macros.hpp>  // NOLINT
PLUGINLIB_EXPORT_CLASS(tuw_rviz_objects::ObjectWithCovarianceArrayDisplay, rviz_common::Display)
