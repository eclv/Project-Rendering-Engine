#pragma once

#include <iostream>

#include <math/matrix4.hh>
#include <math/quaternion.hh>
#include <math/vector3.hh>

namespace types
{
  class Transform
  {
  public:
    Transform();
    Transform(const math::vector3& position);
    Transform(const math::vector3& position, const math::quaternion& rotation);
    Transform(const math::vector3& position, const math::quaternion& rotation,
              const math::vector3& scale);

    math::matrix4 compute_transform_matrix() const;

    math::vector3 get_position() const;
    math::quaternion get_rotation() const;
    math::vector3 get_scale() const;

  private:
    math::vector3 position_;
    math::quaternion rotation_;
    math::vector3 scale_;
  };
} // namespace types

#include <types/transform.hxx>
