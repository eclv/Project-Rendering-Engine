#include <scene/directional-light.hh>

namespace scene
{
  DirectionalLight::DirectionalLight()
    : DirectionalLight(math::color3(1.0f, 1.0f, 1.0f),
                       math::vector3(-0.2f, 1.0f, 0.5f))
  {}

  DirectionalLight::DirectionalLight(const math::color3& color)
    : DirectionalLight(color, math::vector3(-0.2f, 1.0f, 0.5f))
  {}

  DirectionalLight::DirectionalLight(const math::vector3& direction)
    : DirectionalLight(math::color3(1.0f, 1.0f, 1.0f), direction)
  {}

  DirectionalLight::DirectionalLight(const math::color3& color,
                                     const math::vector3& direction)
    : Light(color)
    , direction(direction)
  {}

  void DirectionalLight::accept(ConstVisitor& visitor) { visitor(*this); }
} // namespace scene
