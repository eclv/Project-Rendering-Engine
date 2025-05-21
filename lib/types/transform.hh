#pragma once

#include <set>

#include <math/matrix4.hh>

namespace types
{
  class Transform
  {
  public:
    Transform();
    Transform(const math::vector3& pos, const math::vector3& lookAt);
    Transform(const math::matrix4& matrix);
    Transform(const Transform& tr);

    Transform& operator=(const Transform& transform);
    Transform& operator+=(const math::vector3& vec);
    Transform& operator*(const Transform& transform) const;

    const math::matrix4& get_matrix() const;
    void set_parent(Transform* parent);

    math::vector3 get_euler_angles() const;
    math::vector3 get_position() const;
    math::vector3 get_look_vector() const;
    math::vector3 get_up_vector() const;
    math::vector3 get_right_vector() const;

    math::matrix4 matrix;

  private:
    Transform* parent_ = nullptr;
    std::set<Transform*> children_;
  };
}

#include <types/transform.hxx>
