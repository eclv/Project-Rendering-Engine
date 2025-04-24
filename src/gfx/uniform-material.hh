#pragma once

#include <gfx/material.hh>
#include <math/color3.hh>
#include <scene/fwd.hh>

namespace gfx
{
  class UniformMaterial : public Material
  {
  public:
    UniformMaterial(const math::color3& baseColor);

    void apply(const scene::Mesh& mesh, math::matrix4 view,
               math::matrix4 projection) override;

  private:
    math::color3 baseColor_;
    math::color3 ambient_ = math::color3(0.1f, 0.1f, 0.1f);

    float diffuse_ = 1;
    float specular_ = 1;
    float shininess_ = 50;
  };
} // namespace gfx
