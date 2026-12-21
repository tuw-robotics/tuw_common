// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#include "tuw_rviz_objects/shape_as_property.hpp"

#include <QRegularExpression>
#include <QString>
#include <QStringList>

#include "rviz_common/properties/enum_property.hpp"
#include "rviz_common/properties/float_property.hpp"
#include "rviz_common/properties/string_property.hpp"
#include "tuw_object_msgs/msg/object.hpp"

namespace tuw_rviz_objects
{

namespace
{
using Object = tuw_object_msgs::msg::Object;
using rviz_common::properties::FloatProperty;
using rviz_common::properties::Property;
using rviz_common::properties::StringProperty;

/// numbers of a list like "0.1, 0.2 0.3", invalid entries are skipped
std::vector<double> parseNumbers(const QString & text)
{
  std::vector<double> values;
  const QStringList parts = text.split(QRegularExpression("[,;\\s]+"), Qt::SkipEmptyParts);
  for (const auto & p : parts) {
    bool ok = false;
    const double v = p.toDouble(&ok);
    if (ok) {
      values.push_back(v);
    }
  }
  return values;
}
}  // namespace

ShapeAsProperty::ShapeAsProperty(Property * parent, const char * changed_slot, QObject * receiver)
: BoolProperty(
    "Show As", false,
    "Draw all objects with the shape selected here (and its parameters) instead of the shape in the message.",
    parent, changed_slot, receiver)
{
  shape_property_ = new rviz_common::properties::EnumProperty(
    "Shape", "SHAPE_SPHERE", "Shape used for all objects.", this, changed_slot, receiver);
  shape_property_->addOption("SHAPE_POINT", Object::SHAPE_POINT);
  shape_property_->addOption("SHAPE_CIRCLE", Object::SHAPE_CIRCLE);
  shape_property_->addOption("SHAPE_ELLIPSE", Object::SHAPE_ELLIPSE);
  shape_property_->addOption("SHAPE_SQUARE", Object::SHAPE_SQUARE);
  shape_property_->addOption("SHAPE_RECTANGLE", Object::SHAPE_RECTANGLE);
  shape_property_->addOption("SHAPE_HULL", Object::SHAPE_HULL);
  shape_property_->addOption("SHAPE_LINE", Object::SHAPE_LINE);
  shape_property_->addOption("SHAPE_SPHERE", Object::SHAPE_SPHERE);
  shape_property_->addOption("SHAPE_ELLIPSOID", Object::SHAPE_ELLIPSOID);
  shape_property_->addOption("SHAPE_CUBE", Object::SHAPE_CUBE);
  shape_property_->addOption("SHAPE_BOX", Object::SHAPE_BOX);
  shape_property_->addOption("SHAPE_MESH", Object::SHAPE_MESH);

  auto length = [&](const char * name, float value, const char * description) {
      auto * p = new FloatProperty(name, value, description, this, changed_slot, receiver);
      p->setMin(0.0f);
      return p;
    };
  radius_property_ = length("Radius", 0.1f, "Radius [m].");
  radius1_property_ = length("Radius 1", 0.2f, "Semi-axis along x of the object [m].");
  radius2_property_ = length("Radius 2", 0.1f, "Semi-axis along y of the object [m].");
  radius3_property_ = length("Radius 3", 0.05f, "Semi-axis along z of the object [m].");
  length_property_ = length("Length", 0.4f, "Length along x of the object [m], for SHAPE_LINE 0 = unknown length.");
  width_property_ = length("Width", 0.2f, "Width (along y of the object) [m].");
  height_property_ = length("Height", 0.1f, "Height along z of the object [m].");
  hull_property_ = new StringProperty(
    "Hull Points", "0.2, 0.0, -0.1, 0.1, -0.1, -0.1",
    "Points of the closed polygon in the object frame: x0, y0, x1, y1, ... [m].", this, changed_slot, receiver);
  mesh_property_ = new StringProperty(
    "Mesh Triangles", "0.0, 0.0, 0.0, 0.2, 0.0, 0.0, 0.0, 0.2, 0.0",
    "Triangle list in the object frame, 9 values per triangle: x0, y0, z0, x1, y1, z1, x2, y2, z2, ... [m].",
    this, changed_slot, receiver);

  parameters_ = {
    {Object::SHAPE_POINT, {}},
    {Object::SHAPE_CIRCLE, {radius_property_}},
    {Object::SHAPE_ELLIPSE, {radius1_property_, radius2_property_}},
    {Object::SHAPE_SQUARE, {width_property_}},
    {Object::SHAPE_RECTANGLE, {length_property_, width_property_}},
    {Object::SHAPE_HULL, {hull_property_}},
    {Object::SHAPE_LINE, {length_property_}},
    {Object::SHAPE_SPHERE, {radius_property_}},
    {Object::SHAPE_ELLIPSOID, {radius1_property_, radius2_property_, radius3_property_}},
    {Object::SHAPE_CUBE, {width_property_}},
    {Object::SHAPE_BOX, {length_property_, width_property_, height_property_}},
    {Object::SHAPE_MESH, {mesh_property_}},
  };

  connect(this, SIGNAL(changed()), this, SLOT(updateVisibility()));
  connect(shape_property_, SIGNAL(changed()), this, SLOT(updateVisibility()));
  updateVisibility();
}

void ShapeAsProperty::updateVisibility()
{
  const bool show = getBool();
  shape_property_->setHidden(!show);
  const auto it = parameters_.find(shape_property_->getOptionInt());
  for (int i = 0; i < numChildren(); i++) {
    Property * p = childAt(i);
    if (p == shape_property_) {
      continue;
    }
    bool used = false;
    if (it != parameters_.end()) {
      for (const auto * q : it->second) {
        used = used || q == p;
      }
    }
    p->setHidden(!show || !used);
  }
}

bool ShapeAsProperty::getShape(int32_t & shape, std::vector<double> & shape_variables) const
{
  if (!getBool()) {
    return false;
  }
  shape = shape_property_->getOptionInt();
  shape_variables.clear();
  const auto it = parameters_.find(shape);
  if (it == parameters_.end()) {
    return true;
  }
  for (const auto * p : it->second) {
    if (const auto * f = qobject_cast<const FloatProperty *>(p)) {
      shape_variables.push_back(f->getFloat());
    } else if (const auto * s = qobject_cast<const StringProperty *>(p)) {
      const auto values = parseNumbers(s->getString());
      shape_variables.insert(shape_variables.end(), values.begin(), values.end());
    }
  }
  if (shape == Object::SHAPE_LINE && !shape_variables.empty() && shape_variables[0] <= 0.0) {
    shape_variables.clear();  // unknown length
  }
  return true;
}

}  // namespace tuw_rviz_objects
