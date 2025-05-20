#pragma once

#include <scene/instance.hh>
#include <math/color3.hh>

#include <scene/visitor.hh>

namespace scene
{
  class Light : public Instance
  {
  public:
    Light(const std::string& name);
    Light(const std::string& name, const math::color3& color);

    void accept(Visitor& visitor) override = 0;

    math::color3 color;
  };
} // namespace scene
