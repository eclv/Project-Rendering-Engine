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

    quaternion normalize();

    static quaternion fromAxis(const vector3& axis, float angle);
    static quaternion fromEulerAngles(float pitch, float yaw, float roll);

    static quaternion RotationMatrixtoQuaternion(const matrix4& mat);

    vector3 toEulerAngles() const;
    matrix4 toRotationMatrix() const;

    quaternion slerp(const quaternion q1, float t);

    float w;
    float x;
    float y;
    float z;
  };
  std::ostream& operator<<(std::ostream& out, const quaternion& q);
} // namespace math

