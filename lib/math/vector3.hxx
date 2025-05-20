#include <math/vector3.hh>

namespace math
{
  inline const float* vector3::data() const { return &x; }
  inline float* vector3::data() { return &x; }
} // namespace math
