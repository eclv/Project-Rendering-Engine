#pragma once

#include <scene/instance.hh>
#include <math/color3.hh>

#include <scene/const-visitor.hh>

namespace scene
{
  class Light : public Instance
  {
  public:
    Light();
    Light(const math::color3& color);

    void accept(ConstVisitor& visitor) override = 0;

    math::color3 color;
  };
} // namespace scene
