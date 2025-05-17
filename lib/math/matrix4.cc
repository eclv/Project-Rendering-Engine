#include <cmath>
#include <cstring>
#include <iostream>

#include <math/matrix4.hh>

namespace math
{
  matrix4::matrix4(const float data[16])
  {
    std::memcpy(data_, data, 16 * sizeof(float));
  }

  matrix4 matrix4::identity()
  {
    // clang-format off
    static const float data[16] = {
      1, 0, 0, 0,
      0, 1, 0, 0,
      0, 0, 1, 0,
      0, 0, 0, 1,
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::lookAt(const vector3& eye, const vector3& target)
  {
    vector3 f = (target - eye).normalize();
    vector3 up = f.y == 1.0f ? vector3(0, 0, 1) : vector3(0, 1, 0);

    vector3 s = -up.cross(f).normalize();
    vector3 u = s.cross(f);

    // clang-format off
    const float rot[16] = {
      s.x, u.x, -f.x, 0,
      s.y, u.y, -f.y, 0,
      s.z, u.z, -f.z, 0,
      0,   0,   0,    1,
    };
    // clang-format on

    return matrix4(rot) * translate(-eye);
  }

  matrix4 matrix4::frustum(float l, float r, float b, float t, float n, float f)
  {
    // clang-format off
    const float data[16] = {
      (2 * n) / (r - l), 0,                 0,                      0,
      0,                 (2 * n) / (t - b), 0,                      0,
      (r + l) / (r - l), (t + b) / (t - b), -(f + n) / (f - n),     -1,
      0,                 0,                 -(2 * f * n) / (f - n), 0,
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::translate(const vector3& vec)
  {
    // clang-format off
    const float data[16] = {
      1, 0, 0, 0,
      0, 1, 0, 0,
      0, 0, 1, 0,
      vec.x, vec.y, vec.z, 1
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::rotate(float angle, const vector3& axis)
  {
    float rad = angle * 3.14159f / 180.0f;
    float len = axis.magnitude();

    float c = std::cos(rad);
    float s = std::sin(rad);
    float t = 1.0f - c;

    float x = axis.x / len;
    float y = axis.y / len;
    float z = axis.z / len;

    // clang-format off
    float data[16] = {
      x * x * t + c,     x * y * t + z * s, x * z * t - y * s, 0,
      x * y * t - z * s, y * y * t + c,     y * z * t + x * s, 0,
      x * z * t + y * s, y * z * t - x * s, z * z * t + c,     0,
      0,                 0,                 0,                 1,
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::operator*(const matrix4& mat) const
  {
    float data[16] = {};

    for (int row = 0; row < 4; row++)
      for (int col = 0; col < 4; col++)
        for (int k = 0; k < 4; k++)
          data[col * 4 + row] += data_[k * 4 + row] * mat.data_[col * 4 + k];

    return matrix4(data);
  }

  matrix4 matrix4::operator*(float val) const
  {
    float data[16] = {};

    for (int row = 0; row < 4; row++)
      for (int col = 0; col < 4; col++)
        data[col * 4 + row] = data_[col * 4 + row] * val;

    return matrix4(data);
  }

  std::ostream& operator<<(std::ostream& out, const matrix4& mat)
  {
    const float* data = mat.data();

    for (int row = 0; row < 3; row++)
    {
      for (int col = 0; col < 3; col++)
        out << data[col * 4 + row] << " ";
      out << data[12 + row] << "\n";
    }

    for (int col = 0; col < 3; col++)
      out << data[col * 4 + 3] << " ";
    out << data[15];

    return out;
  }
} // namespace math
