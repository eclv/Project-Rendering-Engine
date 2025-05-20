#include <cmath>

#include <scene/camera.hh>

using namespace math;

namespace scene
{
  Camera::Camera(float field_of_view)
    : field_of_view(field_of_view)
    , enable_input(false)
    , subject(nullptr)
  {}

  Camera::Camera(float field_of_view, Object* subject)
    : field_of_view(field_of_view)
    , enable_input(false)
    , subject(subject)
  {}

  math::matrix4 Camera::compute_view() const
  {
    return transform.get_matrix().invert();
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

  void Camera::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
