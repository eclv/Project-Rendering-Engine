#pragma once

#include <gfx/material.hh>
#include <math/color3.hh>

namespace gfx
{
  class PhongMaterial : public Material
  {
  public:
    PhongMaterial();
    PhongMaterial(const math::color3& baseColor);
    PhongMaterial(const math::color3& baseColor, const math::color3& ambient);

    void apply(const RenderContext& context) const override;

  private:
    math::color3 baseColor_;
    math::color3 ambient_;

    float diffuse_ = 1.0f;
    float specular_ = 1.0f;
    float shininess_ = 50.0f;
  };
} // namespace gfx
