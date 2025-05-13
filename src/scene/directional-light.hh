#pragma once

#include <math/vector3.hh>
#include <scene/light.hh>

#include <scene/const-visitor.hh>

namespace scene
{
  class DirectionalLight : public Light
  {
  public:
    DirectionalLight();
    DirectionalLight(const math::color3& color);
    DirectionalLight(const math::vector3& direction);
    DirectionalLight(const math::color3& color, const math::vector3& direction);

    void accept(ConstVisitor& visitor) override;

    math::vector3 direction;
  };
} // namespace scene
