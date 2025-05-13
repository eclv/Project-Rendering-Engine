#pragma once

#include <gfx/material.hh>
#include <math/color3.hh>
#include <scene/fwd.hh>

namespace gfx
{
  class UniformMaterial : public Material
  {
  public:
    UniformMaterial();
    UniformMaterial(const math::color3& baseColor);

    void apply(const RenderContext& context) const override;

  private:
    math::color3 baseColor_;
  };
} // namespace gfx
