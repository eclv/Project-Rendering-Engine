#include <gfx/uniform-material.hh>
#include <scene/mesh.hh>

using namespace math;
using namespace scene;

static constexpr auto vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 position;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

void main()
{
  gl_Position = projection * view * model * vec4(position, 1.0f);
}
)";

static constexpr auto fragmentShaderSource = R"(
#version 430 core
out vec4 fragColor;

uniform vec3 color;

void main()
{
  fragColor = vec4(color, 1.0f);
}
)";

namespace gfx
{
  namespace
  {
    std::shared_ptr<Shader> get_shader()
    {
      static auto shader =
          std::make_shared<Shader>(vertexShaderSource, fragmentShaderSource);

      return shader;
    }
  } // namespace

  UniformMaterial::UniformMaterial()
    : UniformMaterial(color3(1.0f, 1.0f, 1.0f))
  {}

  UniformMaterial::UniformMaterial(const color3& baseColor)
    : Material(get_shader())
    , baseColor_(baseColor)
  {}

  void UniformMaterial::apply(const RenderContext& context) const
  {
    glUseProgram(shader_->get_program_id());

    shader_->set_uniform("projection", context.projection);
    shader_->set_uniform("view", context.view);
    shader_->set_uniform("model", context.model);
    shader_->set_uniform("color", baseColor_);

    glBindVertexArray(context.vao_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, context.ebo_id);

    glDrawElements(context.mode, context.elements_count, GL_UNSIGNED_INT, 0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glUseProgram(0);
  }

} // namespace gfx
