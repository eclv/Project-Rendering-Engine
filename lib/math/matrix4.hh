#pragma once

#include <iostream>

#include <math/vector3.hh>

namespace math
{
  class matrix4
  {
  public:
    matrix4() = default;
    matrix4(const float data[16]);

    static matrix4 identity();
    static matrix4 lookAt(const vector3& eye, const vector3& target);
    static matrix4 frustum(float l, float r, float b, float t, float n,
                           float f);
    static matrix4 translate(const vector3& vec);
    static matrix4 rotate(float angle, const vector3& axis);

    matrix4 operator*(const matrix4& mat) const;
    matrix4 operator*(float val) const;

    matrix4 operator+(const matrix4& mat) const;

    const float* operator[](int i) const;
    float* operator[](int i);

    matrix4 invert() const;
    bool isInvertible() const;
    float determinant() const;

    const float* data() const;

  private:
    float data_[16] = {};
  };

  std::ostream& operator<<(std::ostream& out, const matrix4& mat);
} // namespace math

#include <math/matrix4.hxx>
