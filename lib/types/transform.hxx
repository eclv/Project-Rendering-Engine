#include <types/transform.hh>

namespace types
{
  inline math::vector3 Transform::get_position() const
  {
    return position_;
  }

  inline math::quaternion Transform::get_rotation() const
  {
    return rotation_;
  }

  inline math::vector3 Transform::get_scale() const
  {
    return scale_;
  }
} // namespace types
