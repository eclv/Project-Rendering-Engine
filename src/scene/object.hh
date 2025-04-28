#pragma once

#include <scene/instance.hh>
#include <types/transform.hh>

namespace scene
{
  /// @brief A generic scene object with a transform.
  ///
  /// This class represents a basic object in the scene graph that
  /// holds a transform, allowing it to be positioned, rotated and scaled
  /// in the world. It does not have any specific rendering logic or geometry.
  ///
  /// It serves as a convenient base for logical or visual objects that only
  /// need a spatial presence in the scene.
  class Object : public Instance
  {
  public:
    void accept(ConstVisitor& visitor) override = 0;

    /// @brief The local transformation of this object (position, rotation,
    /// scale).
    types::Transform transform;
  };
} // namespace scene
