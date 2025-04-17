#include <cmath>

#include <scene/camera.hh>

using namespace types;
using namespace math;

namespace scene
{
  Camera::Camera(float field_of_view)
    : field_of_view(field_of_view)
  {}

  matrix4 Camera::compute_view() const
  {
    matrix4 tr = matrix4::translate(-transform.get_position());

    return transform.get_rotation().toRotationMatrix() * tr;
  }

  matrix4 Camera::compute_projection(int width, int height) const
  {
    float aspect_ratio = static_cast<float>(width) / static_cast<float>(height);
  
    float fov_y = field_of_view * (M_PI / 180.0f);
    float near_plane = 1.0f;
    float far_plane = 100.0f;

    float top = tan(fov_y * 0.5f) * near_plane;
    float bottom = -top;
    float right = top * aspect_ratio;
    float left = -right;

    return matrix4::frustum(left, right, bottom, top, near_plane, far_plane);
  }
} // namespace scene
