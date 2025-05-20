#pragma once

#include <memory>
#include <vector>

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

    std::vector<scene::DirectionalLight*> directional_lights;
    math::matrix4 projection;
    math::matrix4 view;
    math::matrix4 model;
  };

  class Material
  {
  public:
    Material(std::shared_ptr<gfx::Shader> shader, const math::color3& color);

    virtual void apply(const RenderContext& context) const = 0;

    math::color3 color;

  protected:
    std::shared_ptr<Shader> shader_;
  };
} // namespace gfx
