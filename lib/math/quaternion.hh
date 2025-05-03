#pragma once

#include <math/matrix4.hh>
#include <math/vector3.hh>

namespace math
{
  class quaternion
  {
  public:
    quaternion();
    quaternion(float w, float x, float y, float z);

    static quaternion fromAxis(const vector3& axis, float angle);
    static quaternion fromEulerAngles(float pitch, float yaw, float roll);

    vector3 toEulerAngles() const;
    matrix4 toRotationMatrix() const;

    float w;
    float x;
    float y;
    float z;
  };
} // namespace math
