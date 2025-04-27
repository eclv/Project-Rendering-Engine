#include <math/matrix4.hh>

namespace math
{
  inline const float* matrix4::data() const
  {
    return data_;
  }
} // namespace math
