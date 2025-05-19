#include <math/matrix4.hh>

namespace math
{
  inline const float* matrix4::operator[](int i) const { return data_ + 4 * i; }
  inline float* matrix4::operator[](int i) { return data_ + 4 * i; }
  inline const float* matrix4::data() const { return data_; }
} // namespace math
