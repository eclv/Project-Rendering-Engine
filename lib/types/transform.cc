#include <cmath>

#include <types/transform.hh>

using namespace math;

namespace types
{
  Transform::Transform()
    : scale(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position)
    : position(position)
    , scale(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position,
                       const math::quaternion& rotation)
    : position(position)
    , rotation(rotation)
    , scale(vector3(1.0f, 1.0f, 1.0f))
  {}

  Transform::Transform(const math::vector3& position,
                       const math::quaternion& rotation,
                       const math::vector3& scale)
    : position(position)
    , rotation(rotation)
    , scale(scale)
  {}

  matrix4 Transform::compute_transform_matrix() const
  {
    // clang-format off
    const float data[16] = {
      scale.x, 0.0f,     0.0f,     0.0f,
      0.0f,     scale.y, 0.0f,     0.0f,
      0.0f,     0.0f,     scale.z, 0.0f,
      0.0f,     0.0f,     0.0f,     1.0f,
    };
    // clang-format on

    matrix4 scale = matrix4(data);

    return matrix4::translate(position) * rotation.toRotationMatrix() * scale;
  }
} // namespace types
