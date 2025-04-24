#pragma once

#include <memory>

#include <gfx/shader.hh>
#include <math/matrix4.hh>
#include <scene/fwd.hh>

namespace gfx
{
  class Material
  {
  public:
    Material(std::shared_ptr<gfx::Shader> shader);

    virtual void apply(const scene::Mesh& mesh, math::matrix4 view,
                       math::matrix4 projection) = 0;

  protected:
    std::shared_ptr<Shader> shader_;
  };
} // namespace gfx
