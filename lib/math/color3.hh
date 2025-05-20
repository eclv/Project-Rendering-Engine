#pragma once

namespace math
{
  class color3
  {
  public:
    color3() = default;
    color3(float r, float g, float b);

    const float* data() const;
    float* data();

    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
  };
} // namespace math

#include <math/color3.hxx>
