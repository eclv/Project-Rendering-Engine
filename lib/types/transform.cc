#include <cstring>

#include <types/transform.hh>

using namespace math;

namespace types
{
  Transform::Transform()
    : matrix(math::matrix4::identity())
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
      // auto m = child->matrix * matrix;
      // child->matrix = m;

      auto local = matrix.invert() * child->matrix;

      *child = Transform(transform.matrix * local);

      // static auto diff = child->get_position() - get_position();
      // std::cout << diff.magnitude() << "\n";

      // auto xAxis = transform.get_right_vector().normalize();
      // auto yAxis = transform.get_up_vector().normalize();
      // auto zAxis = -transform.get_look_vector().normalize();

      // auto t_diff = xAxis * diff.x + yAxis * diff.y + zAxis * diff.z;
      // vector3 r = transform.get_position() + t_diff;

      // std::cout << r << "\n";
      // std::cout << t_diff.magnitude() << "\n\n";

      // child->matrix[0][3] = r.x;
      // child->matrix[1][3] = r.y;
      // child->matrix[2][3] = r.z;

      // auto diff2 = child->get_position() - transform.get_position();
      // std::cout << diff2 << "\n\n";

      // std::cout << xAxis << "\n" << yAxis << "\n" << zAxis << "\n\n";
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
