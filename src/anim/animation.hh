#pragma once

#include <list>
#include <vector>

#include <anim/interpolation.hh>

namespace anim
{
  class Animation
  {
  public:
    Animation(float duration, bool start,
              std::list<std::tuple<int, math::matrix4>> event);
    void Start();
    math::matrix4 Update();
    math::matrix4 Set_time(float t);
    bool start;
    Interpolation interpolation;

  private:
    float time;
    int pos_matrix4;
    float duration;
    
    std::list<std::tuple<int, math::matrix4>> event;
  };

} // namespace anim