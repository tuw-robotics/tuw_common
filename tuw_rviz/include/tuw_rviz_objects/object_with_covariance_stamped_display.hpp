// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#ifndef TUW_RVIZ_OBJECTS__OBJECT_WITH_COVARIANCE_STAMPED_DISPLAY_HPP_
#define TUW_RVIZ_OBJECTS__OBJECT_WITH_COVARIANCE_STAMPED_DISPLAY_HPP_

#include <memory>

#include "rviz_common/message_filter_display.hpp"
#include "tuw_object_msgs/msg/object_with_covariance_stamped.hpp"

namespace rviz_common
{
namespace properties
{
class BoolProperty;
class ColorProperty;
class FloatProperty;
}  // namespace properties
}  // namespace rviz_common

namespace tuw_rviz_objects
{

class ObjectsAxesVisual;
class ShapeAsProperty;

/// Displays the object of a tuw_object_msgs/ObjectWithCovarianceStamped message (the covariance is not shown).
class ObjectWithCovarianceStampedDisplay
  : public rviz_common::MessageFilterDisplay<tuw_object_msgs::msg::ObjectWithCovarianceStamped>
{
  Q_OBJECT

public:
  ObjectWithCovarianceStampedDisplay();

  ~ObjectWithCovarianceStampedDisplay() override;

protected:
  void onInitialize() override;

  void reset() override;

  void processMessage(tuw_object_msgs::msg::ObjectWithCovarianceStamped::ConstSharedPtr msg) override;

private Q_SLOTS:
  void updateVisual();

private:
  rviz_common::properties::BoolProperty * show_axes_property_;
  rviz_common::properties::FloatProperty * axes_length_property_;
  rviz_common::properties::FloatProperty * axes_radius_property_;
  rviz_common::properties::BoolProperty * show_id_property_;
  rviz_common::properties::ColorProperty * id_color_property_;
  rviz_common::properties::FloatProperty * id_size_property_;
  rviz_common::properties::BoolProperty * show_shape_property_;
  rviz_common::properties::ColorProperty * shape_color_property_;
  rviz_common::properties::FloatProperty * shape_alpha_property_;
  ShapeAsProperty * shape_as_property_;

  std::unique_ptr<ObjectsAxesVisual> visual_;
};

}  // namespace tuw_rviz_objects

#endif  // TUW_RVIZ_OBJECTS__OBJECT_WITH_COVARIANCE_STAMPED_DISPLAY_HPP_
