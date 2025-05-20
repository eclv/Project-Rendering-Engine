#pragma once

#include <math/matrix4.hh>

namespace anim
{
  class Interpolation
  {
  public:
    Interpolation(const math::matrix4 mat_start, const math::matrix4 mat_end,
                  float duration);
    
    const math::matrix4 mat_start;
    const math::matrix4 mat_end;
    

    math::matrix4 Update(float dt);
    math::matrix4 Reset(); // set current to 0

  private:
    float duration_;
    float current_;
  };
} // namespace anim