#include <scene/light.hh>

namespace scene
{
  Light::Light(const std::string& name)
    : Light(name, math::color3(1.0f, 1.0f, 1.0f))
  {}

  Light::Light(const std::string& name, const math::color3& color)
    : Instance(name)
    , color(color)
  {}
} // namespace scene
