#include <types/transform.hh>

namespace types
{
  inline const math::matrix4& Transform::get_matrix() const { return matrix; }
} // namespace types
