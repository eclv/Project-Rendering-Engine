#include <cmath>

#include <math/quaternion.hh>

namespace math
{
  quaternion::quaternion()
    : w(1.0f)
    , x(0.0f)
    , y(0.0f)
    , z(0.0f)
  {}

  quaternion::quaternion(float w, float x, float y, float z)
    : w(w)
    , x(x)
    , y(y)
    , z(z)
  {}

  quaternion quaternion::fromAxis(const vector3& axis, float angle)
  {
    auto halfAngle = angle * 0.5f;
    auto sinHalfAngle = std::sin(halfAngle);

    auto normalizedAxis = axis.normalize();

    float w = std::cos(halfAngle);
    float x = normalizedAxis.x * sinHalfAngle;
    float y = normalizedAxis.y * sinHalfAngle;
    float z = normalizedAxis.z * sinHalfAngle;

    return quaternion(w, x, y, z);
  }

  quaternion quaternion::fromEulerAngles(float pitch, float yaw, float roll)
  {
    float cp = cos(pitch * 0.5);
    float sp = sin(pitch * 0.5);
    float cy = cos(yaw * 0.5);
    float sy = sin(yaw * 0.5);
    float cr = cos(roll * 0.5);
    float sr = sin(roll * 0.5);

    float w = cr * cp * cy + sr * sp * sy;
    float x = sr * cp * cy - cr * sp * sy;
    float y = cr * sp * cy + sr * cp * sy;
    float z = cr * cp * sy - sr * sp * cy;

    return quaternion(w, x, y, z);
  }

  vector3 quaternion::toEulerAngles() const
  {
    float sinr_cosp = 2.0f * (w * x + y * z);
    float cosr_cosp = 1.0f - 2.0f * (x * x + y * y);
    float roll = std::atan2(sinr_cosp, cosr_cosp);
    float pitch;

    float sinp = 2.0f * (w * y - z * x);
    if (std::abs(sinp) >= 1.0f)
    {
      pitch = std::copysign(M_PI / 2.0f, sinp);
    }
    else
    {
      pitch = std::asin(sinp);
    }

    float siny_cosp = 2.0f * (w * z + x * y);
    float cosy_cosp = 1.0f - 2.0f * (y * y + z * z);
    float yaw = std::atan2(siny_cosp, cosy_cosp);

    return vector3(pitch, yaw, roll);
  }

  matrix4 quaternion::toRotationMatrix() const
  {
    float xx = x * x;
    float xy = x * y;
    float xz = x * z;
    float xw = x * w;

    float yy = y * y;
    float yz = y * z;
    float yw = y * w;

    float zz = z * z;
    float zw = z * w;

    float n = w * w + x * x + y * y + z * z;
    float s = n == 0 ? 0 : 2.0f / n;

    // clang-format off
    const float data[16] = {
      1.0f - s * (yy + zz), s * (xy + zw),        s * (xz - yw),        0.0f,
      s * (xy - zw),        1.0f - s * (xx + zz), s * (yz + xw),        0.0f,
      s * (xz + yw),        s * (yz - xw),        1.0f - s * (xx + yy), 0.0f,
      0.0f,                 0.0f,                 0.0f,                 1.0f,
    };
    // clang-format on

    return matrix4(data);
  }
} // namespace math
