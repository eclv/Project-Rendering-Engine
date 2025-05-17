#pragma once

#include <scene/instance.hh>
#include <math/matrix4.hh>

namespace scene
{
  class Object : public Instance
  {
  public:
    void accept(Visitor& visitor) override = 0;

    void set_parent(Instance* parent) override;

    math::matrix4 transform;
  };
} // namespace scene
