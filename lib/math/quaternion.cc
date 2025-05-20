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

  quaternion quaternion::normalize()
  {
    float sum = sqrtf(w * w + x *x + y *y + z *z);
    return quaternion(w / sum, x / sum, y / sum, z / sum);
  }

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
      1.0f - s * (yy + zz), s * (xy - zw),        s * (xz + yw),        0.0f,
      s * (xy + zw),        1.0f - s * (xx + zz), s * (yz - xw),        0.0f,
      s * (xz - yw),        s * (yz + xw),        1.0f - s * (xx + yy), 0.0f,
      0.0f,                 0.0f,                 0.0f,                 1.0f,
    };
    // clang-format on

    return matrix4(data);
  }

  quaternion quaternion::RotationMatrixtoQuaternion(const matrix4& mat)
  {
    float w, x, y, z, S;
    float trace = mat[0][0] + mat[1][1] + mat[2][2];

    if (trace > 0)
    {
      S = sqrt(trace + 1.0f) * 2;
      w = 0.25f * S;
      x = (mat[2][1] - mat[1][2]) / S;
      y = (mat[0][2] - mat[2][0]) / S;
      z = (mat[1][0] - mat[0][1]) / S;
    }
    else if (mat[0][0] > mat[1][1] && mat[0][0] > mat[2][2])
    {
      S = sqrt(mat[0][0] - mat[1][1] - mat[2][2] + 1.0f) * 2;
      w = (mat[2][1] - mat[1][2]) / S;
      x = 0.25f * S;
      y = (mat[0][1] + mat[1][0]) / S;
      z = (mat[0][2] + mat[2][0]) / S;
    }
    else if (mat[1][1] > mat[2][2])
    {
      S = sqrt(mat[1][1] - mat[0][0] - mat[2][2] + 1.0f) * 2;
      w = (mat[0][2] - mat[2][0]) / S;
      x = (mat[0][1] + mat[1][0]) / S;
      y = 0.25f * S;
      z = (mat[1][2] + mat[2][1]) / S;
    }
    else
    {
      S = sqrt(mat[2][2] - mat[0][0] - mat[1][1] + 1.0f) * 2;
      w = (mat[1][0] - mat[0][1]) / S;
      x = (mat[0][2] + mat[2][0]) / S;
      y = (mat[1][2] + mat[2][1]) / S;
      z = 0.25f * S;
    }
    return quaternion(w, x, y, z);
  }

  quaternion quaternion::slerp(const quaternion q1, float t)
  {
    quaternion q1_bis = q1;
    float cosTheta = w * q1.w + x * q1.x + y * q1.y + z * q1.z;

    if (cosTheta < 0.0f)
    {
      cosTheta = -cosTheta;
      q1_bis.w = -q1.w;
      q1_bis.x = -q1.x;
      q1_bis.y = -q1.y;
      q1_bis.z = -q1.z;
    }
    quaternion res;
    if (cosTheta > 1 - 0.99f)
    {
      res.w = w * (1.0f - t) + t  * q1_bis.w;
      res.x = x * (1.0f - t) + t  * q1_bis.x;
      res.y = y * (1.0f - t) + t  * q1_bis.y;
      res.z = z * (1.0f - t) + t  * q1_bis.z;
      res = res.normalize();
    }
    else
    {
      float theta = acosf(cosTheta);
      float sin_theta = sinf(theta);

      float s1 = sin((1.0f - t) * theta) / sin_theta;
      float s2 = sin(t * theta) / sin_theta;


      res.w = w * s1 + q1_bis.w * s2;
      res.x = x * s1 + q1_bis.x * s2;
      res.y = y * s1 + q1_bis.y * s2;
      res.z = z * s1 + q1_bis.z * s2;
      res = res.normalize();
    }
    return res;
  }

  std::ostream& operator<<(std::ostream& out, const quaternion& q)
  {
    out << "w : " << q.w << " x : " << q.x << " y : " << q.y
        << " z : " << q.z << "\n";
    return out;  
  }

} // namespace math
