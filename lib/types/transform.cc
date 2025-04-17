#include <cmath>

#include <types/transform.hh>

using namespace math;

namespace types
{
  Transform::Transform()
    : scale_(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position)
    : position_(position)
    , scale_(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position,
                       const math::quaternion& rotation)
    : position_(position)
    , rotation_(rotation)
    , scale_(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position,
                       const math::quaternion& rotation,
                       const math::vector3& scale)
    : position_(position)
    , rotation_(rotation)
    , scale_(scale)
  {}

  matrix4 Transform::compute_transform_matrix() const
  {
    matrix4 translation = matrix4::translate(position_);
    matrix4 rotation = rotation_.toRotationMatrix();

    // clang-format off
    const float data[16] = {
      scale_.x, 0.0f,     0.0f,     0.0f,
      0.0f,     scale_.y, 0.0f,     0.0f,
      0.0f,     0.0f,     scale_.y, 0.0f,
      0.0f,     0.0f,     0.0f,     1.0f,
    };
    // clang-format on

    matrix4 scale = matrix4(data);

    return scale * translation * rotation;
  }
} // namespace types
