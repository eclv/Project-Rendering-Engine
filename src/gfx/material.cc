#include <gfx/material.hh>

using namespace scene;

namespace gfx
{
  Material::Material(std::shared_ptr<Shader> shader, const math::color3& color)
    : shader_(shader)
    , color(color)
  {}
} // namespace gfx
