#include <cmath>

#include <scene/camera.hh>

using namespace types;
using namespace math;

namespace scene
{
  Camera::Camera(float field_of_view)
    : field_of_view(field_of_view)
    , subject(nullptr)
  {}

  Camera::Camera(float field_of_view, Object* subject)
    : field_of_view(field_of_view)
    , subject(subject)
  {}

  matrix4 Camera::compute_view() const
  {
    auto position = transform.get_position();

    if (subject)
    {
      auto up = vector3(0, 1, 0);

      return matrix4::lookAt(position, subject->transform.get_position(), up);
    }
    else
    {
      matrix4 tr = matrix4::translate(-position);

      return transform.get_rotation().toRotationMatrix() * tr;
    }
  }

  matrix4 Camera::compute_projection(int width, int height) const
  {
    float aspect_ratio = static_cast<float>(width) / static_cast<float>(height);

    float fov_y = field_of_view * (M_PI / 180.0f);
    float near_plane = 0.1f;
    float far_plane = 100.0f;

    float top = tan(fov_y * 0.5f) * near_plane;
    float bottom = -top;
    float right = top * aspect_ratio;
    float left = -right;

    return matrix4::frustum(left, right, bottom, top, near_plane, far_plane);
  }

  void Camera::accept(ConstVisitor& visitor)
  {
    visitor(*this);
  }
} // namespace scene
