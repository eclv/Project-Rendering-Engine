#include <gfx/material.hh>

using namespace scene;

namespace gfx
{
  Material::Material(std::shared_ptr<Shader> shader)
    : shader_(shader)
  {}
} // namespace gfx
