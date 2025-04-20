#include <math/color3.hh>

namespace math
{
  inline const float* color3::data() const
  {
    return &r;
  }
} // namespace math
