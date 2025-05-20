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
    vector3 up = abs(f.y) == 1 ? vector3(0, 0, 1) : vector3(0, 1, 0);

    vector3 s = f.cross(up);
    vector3 u = s.cross(f);

    // clang-format off
    const float rot[16] = {
      s.x,  s.y,  s.z,  0,
      u.x,  u.y,  u.z,  0,
      -f.x, -f.y, -f.z, 0,
      0,    0,    0,    1,
    };
    // clang-format on

    return matrix4(rot) * translate(-eye);
  }

  matrix4 matrix4::frustum(float l, float r, float b, float t, float n, float f)
  {
    float v0 = (2 * n);
    float v1 = (r - l);
    float v2 = (t - b);
    float v3 = (f - n);

    // clang-format off
    const float data[16] = {
      v0 / v1, 0,       (r + l) / v1,  0,
      0,       v0 / v2, (t + b) / v2,  0,
      0,       0,       -(f + n) / v3, -(2 * f * n) / v3,
      0,       0,       -1,            0,
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::translate(const vector3& vec)
  {
    // clang-format off
    const float data[16] = {
      1, 0, 0, vec.x,
      0, 1, 0, vec.y,
      0, 0, 1, vec.z,
      0, 0, 0, 1
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::rotate(float angle, const vector3& axis)
  {
    float len = axis.magnitude();

    float c = std::cos(angle);
    float s = std::sin(angle);
    float t = 1.0f - c;

    float x = axis.x / len;
    float y = axis.y / len;
    float z = axis.z / len;

    // clang-format off
    float data[16] = {
      x * x * t + c,     x * y * t - z * s, x * z * t + y * s, 0,
      x * y * t + z * s, y * y * t + c,     y * z * t - x * s, 0,
      x * z * t - y * s, y * z * t + x * s, z * z * t + c,     0,
      0,                 0,                 0,                 1,
    };
    // clang-format on

    return matrix4(data);
  }

  matrix4 matrix4::operator*(const matrix4& mat) const
  {
    matrix4 result;

    for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++)
        for (int k = 0; k < 4; k++)
          result[i][j] += (*this)[i][k] * mat[k][j];

    return result;
  }

  matrix4 matrix4::operator*(float val) const
  {
    float data[16] = {};

    for (int i = 0; i < 16; i++)
      data[i] = data_[i] * val;

    return matrix4(data);
  }

  matrix4 matrix4::operator+(const matrix4& mat) const
  {
    matrix4 result;
    for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++)
        result[i][j] = (*this)[i][j] + mat[i][j];
    
    return result;
  }

  bool matrix4::isInvertible() const
  {
    // A matrix is invertible if its determinant is not zero
    return std::abs(determinant()) > 1e-6f;
  }

  float matrix4::determinant() const
  {
    // For a 4x4 matrix, calculating the determinant directly is complex
    // Using the cofactor expansion method
    const float* m = data_;

    float det = m[0]
            * (m[5] * (m[10] * m[15] - m[11] * m[14])
               - m[9] * (m[6] * m[15] - m[7] * m[14])
               + m[13] * (m[6] * m[11] - m[7] * m[10]))
        -

        m[4]
            * (m[1] * (m[10] * m[15] - m[11] * m[14])
               - m[9] * (m[2] * m[15] - m[3] * m[14])
               + m[13] * (m[2] * m[11] - m[3] * m[10]))
        +

        m[8]
            * (m[1] * (m[6] * m[15] - m[7] * m[14])
               - m[5] * (m[2] * m[15] - m[3] * m[14])
               + m[13] * (m[2] * m[7] - m[3] * m[6]))
        -

        m[12]
            * (m[1] * (m[6] * m[11] - m[7] * m[10])
               - m[5] * (m[2] * m[11] - m[3] * m[10])
               + m[9] * (m[2] * m[7] - m[3] * m[6]));

    return det;
  }

  matrix4 matrix4::invert() const
  {
    if (!isInvertible())
    {
      throw std::runtime_error("Matrix is not invertible");
    }

    const float* m = data_;
    float inv[16];

    inv[0] = m[5] * (m[10] * m[15] - m[11] * m[14])
        - m[9] * (m[6] * m[15] - m[7] * m[14])
        + m[13] * (m[6] * m[11] - m[7] * m[10]);

    inv[1] = -m[1] * (m[10] * m[15] - m[11] * m[14])
        + m[9] * (m[2] * m[15] - m[3] * m[14])
        - m[13] * (m[2] * m[11] - m[3] * m[10]);

    inv[2] = m[1] * (m[6] * m[15] - m[7] * m[14])
        - m[5] * (m[2] * m[15] - m[3] * m[14])
        + m[13] * (m[2] * m[7] - m[3] * m[6]);

    inv[3] = -m[1] * (m[6] * m[11] - m[7] * m[10])
        + m[5] * (m[2] * m[11] - m[3] * m[10])
        - m[9] * (m[2] * m[7] - m[3] * m[6]);

    inv[4] = -m[4] * (m[10] * m[15] - m[11] * m[14])
        + m[8] * (m[6] * m[15] - m[7] * m[14])
        - m[12] * (m[6] * m[11] - m[7] * m[10]);

    inv[5] = m[0] * (m[10] * m[15] - m[11] * m[14])
        - m[8] * (m[2] * m[15] - m[3] * m[14])
        + m[12] * (m[2] * m[11] - m[3] * m[10]);

    inv[6] = -m[0] * (m[6] * m[15] - m[7] * m[14])
        + m[4] * (m[2] * m[15] - m[3] * m[14])
        - m[12] * (m[2] * m[7] - m[3] * m[6]);

    inv[7] = m[0] * (m[6] * m[11] - m[7] * m[10])
        - m[4] * (m[2] * m[11] - m[3] * m[10])
        + m[8] * (m[2] * m[7] - m[3] * m[6]);

    inv[8] = m[4] * (m[9] * m[15] - m[11] * m[13])
        - m[8] * (m[5] * m[15] - m[7] * m[13])
        + m[12] * (m[5] * m[11] - m[7] * m[9]);

    inv[9] = -m[0] * (m[9] * m[15] - m[11] * m[13])
        + m[8] * (m[1] * m[15] - m[3] * m[13])
        - m[12] * (m[1] * m[11] - m[3] * m[9]);

    inv[10] = m[0] * (m[5] * m[15] - m[7] * m[13])
        - m[4] * (m[1] * m[15] - m[3] * m[13])
        + m[12] * (m[1] * m[7] - m[3] * m[5]);

    inv[11] = -m[0] * (m[5] * m[11] - m[7] * m[9])
        + m[4] * (m[1] * m[11] - m[3] * m[9])
        - m[8] * (m[1] * m[7] - m[3] * m[5]);

    inv[12] = -m[4] * (m[9] * m[14] - m[10] * m[13])
        + m[8] * (m[5] * m[14] - m[6] * m[13])
        - m[12] * (m[5] * m[10] - m[6] * m[9]);

    inv[13] = m[0] * (m[9] * m[14] - m[10] * m[13])
        - m[8] * (m[1] * m[14] - m[2] * m[13])
        + m[12] * (m[1] * m[10] - m[2] * m[9]);

    inv[14] = -m[0] * (m[5] * m[14] - m[6] * m[13])
        + m[4] * (m[1] * m[14] - m[2] * m[13])
        - m[12] * (m[1] * m[6] - m[2] * m[5]);

    inv[15] = m[0] * (m[5] * m[10] - m[6] * m[9])
        - m[4] * (m[1] * m[10] - m[2] * m[9])
        + m[8] * (m[1] * m[6] - m[2] * m[5]);

    // Calculate determinant
    float det = m[0] * inv[0] + m[4] * inv[1] + m[8] * inv[2] + m[12] * inv[3];

    // Check if determinant is zero
    if (std::abs(det) < 1e-6f)
    {
      throw std::runtime_error("Matrix is not invertible");
    }

    // Calculate the inverse by dividing all elements by determinant
    det = 1.0f / det;
    for (int i = 0; i < 16; ++i)
    {
      inv[i] *= det;
    }

    return matrix4(inv);
  }

  std::ostream& operator<<(std::ostream& out, const matrix4& mat)
  {
    out << mat[0][0] << " " << mat[0][1] << " " << mat[0][2] << " " << mat[0][3]
        << "\n"
        << mat[1][0] << " " << mat[1][1] << " " << mat[1][2] << " " << mat[1][3]
        << "\n"
        << mat[2][0] << " " << mat[2][1] << " " << mat[2][2] << " " << mat[2][3]
        << "\n"
        << mat[3][0] << " " << mat[3][1] << " " << mat[3][2] << " "
        << mat[3][3];

    return out;
  }
} // namespace math
