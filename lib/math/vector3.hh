#pragma once

#include <iostream>

namespace math
{
  class vector3
  {
  public:
    vector3() = default;
    vector3(float x, float y, float z);

    float magnitude() const;
    vector3 normalize() const;
    vector3 cross(const vector3& vec) const;

    vector3 operator+(const vector3& vec) const;
    vector3 operator-(const vector3& vec) const;
    vector3 operator-() const;
    vector3 operator*(float val) const;
    vector3 operator/(float val) const;

    const float* data() const;
    float* data();

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
  };

  std::ostream& operator<<(std::ostream& out, const vector3& vec);
} // namespace math

#include <math/vector3.hxx>
