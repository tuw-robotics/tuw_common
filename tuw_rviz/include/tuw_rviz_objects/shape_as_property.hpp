// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#ifndef TUW_RVIZ_OBJECTS__SHAPE_AS_PROPERTY_HPP_
#define TUW_RVIZ_OBJECTS__SHAPE_AS_PROPERTY_HPP_

#include <cstdint>
#include <map>
#include <vector>

#include "rviz_common/properties/bool_property.hpp"

namespace rviz_common
{
namespace properties
{
class EnumProperty;
class FloatProperty;
class StringProperty;
}  // namespace properties
}  // namespace rviz_common

namespace tuw_rviz_objects
{

/// "Show As" property: if checked, all objects are drawn with the selected shape and the entered
/// shape variables instead of the shape in the message.
/// Only the parameters of the selected shape are shown, the other ones are hidden.
class ShapeAsProperty : public rviz_common::properties::BoolProperty
{
  Q_OBJECT

public:
  /// changed_slot of receiver is called on every change (checkbox, shape or a parameter)
  ShapeAsProperty(rviz_common::properties::Property * parent, const char * changed_slot, QObject * receiver);

  /// selected shape (tuw_object_msgs/Object SHAPE_*) and its shape variables,
  /// false if the property is not checked
  bool getShape(int32_t & shape, std::vector<double> & shape_variables) const;

private Q_SLOTS:
  /// shows the parameters of the selected shape, hides all if not checked
  void updateVisibility();

private:
  rviz_common::properties::EnumProperty * shape_property_;
  rviz_common::properties::FloatProperty * radius_property_;
  rviz_common::properties::FloatProperty * radius1_property_;
  rviz_common::properties::FloatProperty * radius2_property_;
  rviz_common::properties::FloatProperty * radius3_property_;
  rviz_common::properties::FloatProperty * length_property_;
  rviz_common::properties::FloatProperty * width_property_;
  rviz_common::properties::FloatProperty * height_property_;
  rviz_common::properties::StringProperty * hull_property_;
  rviz_common::properties::StringProperty * mesh_property_;

  /// parameters of each shape, in the order of the shape variables
  std::map<int32_t, std::vector<rviz_common::properties::Property *>> parameters_;
};

}  // namespace tuw_rviz_objects

#endif  // TUW_RVIZ_OBJECTS__SHAPE_AS_PROPERTY_HPP_
