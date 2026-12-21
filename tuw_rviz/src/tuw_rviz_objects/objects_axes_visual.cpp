// Copyright (c) 2026, TU Wien Robotics
// BSD-3-Clause, see LICENSE

#include "tuw_rviz_objects/objects_axes_visual.hpp"

#include <OgreManualObject.h>
#include <OgreMaterialManager.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>

#include <algorithm>
#include <string>
#include <vector>

#include "rviz_rendering/objects/axes.hpp"
#include "rviz_rendering/material_manager.hpp"
#include "rviz_rendering/objects/billboard_line.hpp"
#include "rviz_rendering/objects/movable_text.hpp"
#include "rviz_rendering/objects/shape.hpp"

namespace tuw_rviz_objects
{

namespace
{
/// thickness of a flat disk (SHAPE_CIRCLE) [m]
constexpr float kDiskHeight = 0.01f;
/// diameter of a point (SHAPE_POINT) [m]
constexpr float kPointSize = 0.05f;
/// width of the lines of SHAPE_HULL and SHAPE_LINE [m]
constexpr float kLineWidth = 0.02f;
/// length of a SHAPE_LINE without length [m]
constexpr double kLineLengthUnknown = 1.0;

/// rotation of the rviz cylinder (along its y axis) onto the z axis, for flat disks
const Ogre::Quaternion kCylinderToZ(Ogre::Degree(90), Ogre::Vector3::UNIT_X);

/// rviz shape type, scale and extra rotation of an object, false if its shape is not drawn
bool shapeOf(
  const tuw_object_msgs::msg::Object & o, rviz_rendering::Shape::Type & type, Ogre::Vector3 & scale,
  Ogre::Quaternion & rotation)
{
  using Object = tuw_object_msgs::msg::Object;
  const auto & v = o.shape_variables;
  rotation = Ogre::Quaternion::IDENTITY;
  switch (o.shape) {
    case Object::SHAPE_SPHERE:  // [radius]
      if (v.size() < 1 || v[0] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Sphere;
      scale = Ogre::Vector3(2.0 * v[0], 2.0 * v[0], 2.0 * v[0]);
      return true;
    case Object::SHAPE_ELLIPSOID:  // [radius1, radius2, radius3], semi-axes along x, y, z
      if (v.size() < 3 || v[0] <= 0.0 || v[1] <= 0.0 || v[2] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Sphere;
      scale = Ogre::Vector3(2.0 * v[0], 2.0 * v[1], 2.0 * v[2]);
      return true;
    case Object::SHAPE_CUBE:  // [width]
      if (v.size() < 1 || v[0] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cube;
      scale = Ogre::Vector3(v[0], v[0], v[0]);
      return true;
    case Object::SHAPE_BOX:  // [length, width, height]
      if (v.size() < 3 || v[0] <= 0.0 || v[1] <= 0.0 || v[2] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cube;
      scale = Ogre::Vector3(v[0], v[1], v[2]);
      return true;
    case Object::SHAPE_POINT:  // []
      type = rviz_rendering::Shape::Sphere;
      scale = Ogre::Vector3(kPointSize, kPointSize, kPointSize);
      return true;
    case Object::SHAPE_CIRCLE:  // [radius], flat disk
      if (v.size() < 1 || v[0] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cylinder;
      scale = Ogre::Vector3(2.0 * v[0], kDiskHeight, 2.0 * v[0]);
      rotation = kCylinderToZ;
      return true;
    case Object::SHAPE_ELLIPSE:  // [radius1, radius2], flat disk, after the rotation the cylinder's z is along -y
      if (v.size() < 2 || v[0] <= 0.0 || v[1] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cylinder;
      scale = Ogre::Vector3(2.0 * v[0], kDiskHeight, 2.0 * v[1]);
      rotation = kCylinderToZ;
      return true;
    case Object::SHAPE_SQUARE:  // [width], flat box
      if (v.size() < 1 || v[0] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cube;
      scale = Ogre::Vector3(v[0], v[0], kDiskHeight);
      return true;
    case Object::SHAPE_RECTANGLE:  // [length, width], flat box
      if (v.size() < 2 || v[0] <= 0.0 || v[1] <= 0.0) {return false;}
      type = rviz_rendering::Shape::Cube;
      scale = Ogre::Vector3(v[0], v[1], kDiskHeight);
      return true;
    default:
      return false;
  }
}

/// points of the line of an object in its own frame, false if it is not drawn as a line
bool lineOf(const tuw_object_msgs::msg::Object & o, std::vector<Ogre::Vector3> & points)
{
  using Object = tuw_object_msgs::msg::Object;
  const auto & v = o.shape_variables;
  points.clear();
  switch (o.shape) {
    case Object::SHAPE_HULL:  // [x0, y0, x1, y1, ...], closed polygon
      if (v.size() < 6 || v.size() % 2 != 0) {return false;}
      for (size_t i = 0; i + 1 < v.size(); i += 2) {
        points.emplace_back(v[i], v[i + 1], 0.0);
      }
      points.push_back(points.front());
      return true;
    case Object::SHAPE_LINE: {  // [] or [length], along x, centred on the pose
        const double length = v.empty() ? kLineLengthUnknown : v[0];
        if (length <= 0.0) {return false;}
        points.emplace_back(-length / 2.0, 0.0, 0.0);
        points.emplace_back(length / 2.0, 0.0, 0.0);
        return true;
      }
    default:
      return false;
  }
}
}  // namespace

ObjectsAxesVisual::ObjectsAxesVisual(Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node)
: scene_manager_(scene_manager)
{
  frame_node_ = parent_node->createChildSceneNode();
}

ObjectsAxesVisual::~ObjectsAxesVisual()
{
  clear();  // axes and shapes destroy their own scene nodes, the id texts are destroyed here
  scene_manager_->destroySceneNode(frame_node_);
}

void ObjectsAxesVisual::setObjects(const std::vector<tuw_object_msgs::msg::Object> & objects)
{
  objects_ = objects;
  update();
}

void ObjectsAxesVisual::setPoses(const std::vector<geometry_msgs::msg::Pose> & poses)
{
  objects_.resize(poses.size());
  for (size_t i = 0; i < poses.size(); i++) {
    objects_[i] = tuw_object_msgs::msg::Object();
    objects_[i].pose = poses[i];
  }
  update();
}

void ObjectsAxesVisual::destroyText(Entry & e)
{
  if (e.text_node) {
    e.text_node->detachAllObjects();
    scene_manager_->destroySceneNode(e.text_node);
    e.text_node = nullptr;
  }
  e.text.reset();
}

void ObjectsAxesVisual::destroyMesh(Entry & e)
{
  if (e.mesh_node) {
    e.mesh_node->detachAllObjects();
    scene_manager_->destroySceneNode(e.mesh_node);
    e.mesh_node = nullptr;
  }
  if (e.mesh) {
    scene_manager_->destroyManualObject(e.mesh);
    e.mesh = nullptr;
  }
  if (e.mesh_material) {
    Ogre::MaterialManager::getSingleton().remove(e.mesh_material);
    e.mesh_material.reset();
  }
}

bool ObjectsAxesVisual::updateMesh(
  Entry & e, const tuw_object_msgs::msg::Object & o, const Ogre::Vector3 & position, const Ogre::Quaternion & q)
{
  const auto & v = o.shape_variables;
  if (o.shape != tuw_object_msgs::msg::Object::SHAPE_MESH || v.size() < 9 || v.size() % 9 != 0) {
    return false;
  }
  if (!e.mesh) {
    // one material per mesh: colour and alpha, lit, visible from both sides
    static int count = 0;
    e.mesh_material = rviz_rendering::MaterialManager::createMaterialWithLighting(
      "tuw_rviz_objects_mesh_" + std::to_string(count++));
    e.mesh_material->setCullingMode(Ogre::CULL_NONE);
    e.mesh = scene_manager_->createManualObject();
    e.mesh_node = frame_node_->createChildSceneNode();
    e.mesh_node->attachObject(e.mesh);
  }
  auto * technique = e.mesh_material->getTechnique(0);
  technique->setAmbient(shape_color_.r * 0.5f, shape_color_.g * 0.5f, shape_color_.b * 0.5f);
  technique->setDiffuse(shape_color_);
  rviz_rendering::MaterialManager::enableAlphaBlending(e.mesh_material, shape_color_.a);

  e.mesh->clear();
  e.mesh->begin(e.mesh_material, Ogre::RenderOperation::OT_TRIANGLE_LIST);
  for (size_t i = 0; i + 8 < v.size(); i += 9) {
    const Ogre::Vector3 p0(v[i], v[i + 1], v[i + 2]);
    const Ogre::Vector3 p1(v[i + 3], v[i + 4], v[i + 5]);
    const Ogre::Vector3 p2(v[i + 6], v[i + 7], v[i + 8]);
    Ogre::Vector3 normal = (p1 - p0).crossProduct(p2 - p0);
    normal.normalise();
    for (const auto & p : {p0, p1, p2}) {
      e.mesh->position(p);
      e.mesh->normal(normal);
    }
  }
  e.mesh->end();
  e.mesh_node->setPosition(position);
  e.mesh_node->setOrientation(q);
  return true;
}

void ObjectsAxesVisual::update()
{
  // reuse existing entries, create or remove only the difference
  for (size_t i = objects_.size(); i < entries_.size(); i++) {
    destroyText(entries_[i]);
    destroyMesh(entries_[i]);
  }
  entries_.resize(objects_.size());
  // "Show As" draws the shapes even if "Show Shape" is off
  const bool show_shapes = show_shapes_ || override_shape_;
  for (size_t i = 0; i < objects_.size(); i++) {
    // with "Show As" a copy of the object gets the selected shape
    tuw_object_msgs::msg::Object overridden;
    if (override_shape_) {
      overridden = objects_[i];
      overridden.shape = override_shape_type_;
      overridden.shape_variables = override_shape_variables_;
    }
    const auto & o = override_shape_ ? overridden : objects_[i];
    auto & e = entries_[i];
    const Ogre::Vector3 position(o.pose.position.x, o.pose.position.y, o.pose.position.z);
    Ogre::Quaternion q(o.pose.orientation.w, o.pose.orientation.x, o.pose.orientation.y, o.pose.orientation.z);
    if (q.Norm() < 1e-6) {
      q = Ogre::Quaternion::IDENTITY;  // an unset orientation (all zero) is shown as identity
    }
    q.normalise();

    if (!e.axes) {
      e.axes = std::make_unique<rviz_rendering::Axes>(scene_manager_, frame_node_, length_, radius_);
    }
    e.axes->setPosition(position);
    e.axes->setOrientation(q);

    rviz_rendering::Shape::Type type;
    Ogre::Vector3 scale;
    Ogre::Quaternion rotation;
    const bool draw_shape = show_shapes && shapeOf(o, type, scale, rotation);
    if (draw_shape) {
      if (!e.shape || e.shape_type != static_cast<int>(type)) {
        e.shape = std::make_unique<rviz_rendering::Shape>(type, scene_manager_, frame_node_);
        e.shape_type = static_cast<int>(type);
      }
      e.shape->setPosition(position);
      e.shape->setOrientation(q * rotation);
      e.shape->setScale(scale);
      e.shape->setColor(shape_color_);
    } else {
      e.shape.reset();
      e.shape_type = -1;
    }

    std::vector<Ogre::Vector3> points;
    if (show_shapes && lineOf(o, points)) {
      if (!e.line) {
        e.line = std::make_unique<rviz_rendering::BillboardLine>(scene_manager_, frame_node_);
      }
      e.line->clear();
      e.line->setLineWidth(kLineWidth);
      e.line->setMaxPointsPerLine(static_cast<uint32_t>(points.size()));
      for (const auto & p : points) {
        e.line->addPoint(p, shape_color_);
      }
      e.line->setPosition(position);
      e.line->setOrientation(q);
    } else {
      e.line.reset();
    }

    if (!(show_shapes && updateMesh(e, o, position, q))) {
      destroyMesh(e);
    }
    e.axes->getSceneNode()->setVisible(show_axes_);

    // ids as text above the object, not rotated with it
    std::string caption;
    for (size_t j = 0; j < o.ids.size(); j++) {
      caption += (j > 0 ? "," : "") + std::to_string(o.ids[j]);
    }
    if (show_ids_ && !caption.empty()) {
      if (!e.text) {
        e.text = std::make_unique<rviz_rendering::MovableText>(caption, "Liberation Sans", id_size_);
        e.text->setTextAlignment(rviz_rendering::MovableText::H_CENTER, rviz_rendering::MovableText::V_ABOVE);
        e.text_node = frame_node_->createChildSceneNode();
        e.text_node->attachObject(e.text.get());
      }
      e.text->setCaption(caption);
      e.text->setCharacterHeight(id_size_);
      e.text->setColor(id_color_);
      e.text_node->setPosition(position + Ogre::Vector3(0.0f, 0.0f, std::max(length_, 0.1f)));
    } else {
      destroyText(e);
    }
  }
}

void ObjectsAxesVisual::setFramePosition(const Ogre::Vector3 & position)
{
  frame_node_->setPosition(position);
}

void ObjectsAxesVisual::setFrameOrientation(const Ogre::Quaternion & orientation)
{
  frame_node_->setOrientation(orientation);
}

void ObjectsAxesVisual::setAxes(float length, float radius)
{
  length_ = length;
  radius_ = radius;
  for (auto & e : entries_) {
    if (e.axes) {
      e.axes->set(length_, radius_);
    }
  }
}

void ObjectsAxesVisual::setShowAxes(bool show)
{
  show_axes_ = show;
  update();
}

void ObjectsAxesVisual::setShowShapes(bool show)
{
  show_shapes_ = show;
  update();
}

void ObjectsAxesVisual::setShapeColor(const Ogre::ColourValue & color)
{
  shape_color_ = color;
  update();
}

void ObjectsAxesVisual::setShapeOverride(bool enabled, int32_t shape, const std::vector<double> & shape_variables)
{
  override_shape_ = enabled;
  override_shape_type_ = shape;
  override_shape_variables_ = shape_variables;
  update();
}

void ObjectsAxesVisual::setShowIds(bool show)
{
  show_ids_ = show;
  update();
}

void ObjectsAxesVisual::setIdStyle(const Ogre::ColourValue & color, float size)
{
  id_color_ = color;
  id_size_ = size;
  update();
}

void ObjectsAxesVisual::clear()
{
  for (auto & e : entries_) {
    destroyText(e);
    destroyMesh(e);
  }
  objects_.clear();
  entries_.clear();
}

}  // namespace tuw_rviz_objects
