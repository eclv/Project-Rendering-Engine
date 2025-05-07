#pragma once

#include <memory>

#include <gfx/shader.hh>
#include <math/matrix4.hh>
#include <scene/fwd.hh>

namespace gfx
{
  struct RenderContext
  {
    GLuint vao_id;
    GLuint ebo_id;
    GLsizei elements_count;
    GLenum mode;

    math::vector3* lightDirections;
    math::matrix4 modelMatrix;
  };

  class Material
  {
  public:
    Material(std::shared_ptr<gfx::Shader> shader);

    virtual void apply(const RenderContext& context) const = 0;

  protected:
    std::shared_ptr<Shader> shader_;
  };
} // namespace gfx
