#include <cmath>

#include <math/vector3.hh>

namespace math
{
  vector3::vector3(float x, float y, float z)
    : x(x)
    , y(y)
    , z(z)
  {}

  float vector3::magnitude() const
  {
    return sqrt(x * x + y * y + z * z);
  }

  vector3 vector3::normalize() const
  {
    return (*this) / magnitude();
  }

  vector3 vector3::cross(const vector3& vec) const
  {
    return vector3(y * vec.z - z * vec.y, z * vec.x - x * vec.z,
                   x * vec.y - y * vec.x);
  }

  vector3 vector3::operator+(const vector3& vec) const
  {
    return vector3(x + vec.x, y + vec.y, z + vec.z);
  }

  vector3 vector3::operator-(const vector3& vec) const
  {
    return vector3(x - vec.x, y - vec.y, z - vec.z);
  }

  vector3 vector3::operator-() const
  {
    return vector3(-x, -y, -z);
  }

  vector3 vector3::operator*(float val) const
  {
    return vector3(x * val, y * val, z * val);
  }

  vector3 vector3::operator/(float val) const
  {
    return vector3(x / val, y / val, z / val);
  }

  std::ostream& operator<<(std::ostream& out, const vector3& vec)
  {
    return out << vec.x << " " << vec.y << " " << vec.z;
  }
} // namespace math
