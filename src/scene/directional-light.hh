#pragma once

#include <math/vector3.hh>
#include <scene/light.hh>

#include <scene/visitor.hh>

namespace scene
{
  class DirectionalLight : public Light
  {
  public:
    DirectionalLight(const std::string& name);

    void accept(Visitor& visitor) override;

    math::vector3 direction;
  };
} // namespace scene
