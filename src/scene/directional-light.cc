#include <scene/directional-light.hh>

namespace scene
{
  DirectionalLight::DirectionalLight(const std::string& name)
    : Light(name, math::color3(1.0f, 1.0f, 1.0f))
    , direction(direction)
  {}

  void DirectionalLight::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
