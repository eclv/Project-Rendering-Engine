#include <cmath>
#include <cstring>

#include <types/transform.hh>

using namespace math;

namespace types
{
  Transform::Transform()
    : matrix(math::matrix4::identity())
  {}

  Transform::Transform(const math::vector3& pos, const math::vector3& lookAt)
    : matrix(matrix4::lookAt(pos, lookAt).invert())
  {}

  Transform::Transform(const math::matrix4& matrix)
    : matrix(matrix)
  {}

  Transform::Transform(const Transform& tr)
    : matrix(tr.matrix)
  {}

  Transform& Transform::operator=(const Transform& transform)
  {
    for (auto child : children_)
    {
      auto local = matrix.invert() * child->matrix;

      *child = Transform(transform.matrix * local);
    }

    matrix = transform.matrix;

    return *this;
  }

  Transform& Transform::operator+=(const math::vector3& vec)
  {
    matrix4 tmp(matrix.data());

    tmp[0][3] += vec.x;
    tmp[1][3] += vec.y;
    tmp[2][3] += vec.z;

    // TODO: Call a proper function instead
    *this = Transform(tmp);

    return *this;
  }

  // Transform& Transform::operator*(const Transform& transform) const
  // {

  // }

  void Transform::set_parent(Transform* parent)
  {
    if (parent_)
      parent_->children_.erase(this);

    parent_ = parent;

    if (parent_)
      parent_->children_.emplace(this);
  }

  vector3 Transform::get_euler_angles() const
  {
    return vector3(std::atan2(matrix[2][1], matrix[2][2]),
                   std::asin(-matrix[2][0]),
                   std::atan2(matrix[1][0], matrix[0][0]));
  }

  vector3 Transform::get_position() const
  {
    return vector3(matrix[0][3], matrix[1][3], matrix[2][3]);
  }

  vector3 Transform::get_look_vector() const
  {
    return -vector3(matrix[0][2], matrix[1][2], matrix[2][2]);
  }

  vector3 Transform::get_up_vector() const
  {
    return vector3(matrix[0][1], matrix[1][1], matrix[2][1]);
  }

  vector3 Transform::get_right_vector() const
  {
    return vector3(matrix[0][0], matrix[1][0], matrix[2][0]);
  }
} // namespace types
