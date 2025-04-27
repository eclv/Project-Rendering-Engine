#include <math/vector3.hh>

namespace math
{
  inline const float* vector3::data() const
  {
    return &x;
  }
} // namespace math
