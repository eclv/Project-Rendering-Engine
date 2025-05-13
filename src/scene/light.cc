#include <scene/light.hh>

namespace scene
{
  Light::Light()
    : Light(math::color3(1.0f, 1.0f, 1.0f))
  {}

  Light::Light(const math::color3& color)
    : color(color)
  {}
} // namespace scene
