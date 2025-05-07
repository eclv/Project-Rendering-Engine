#include <gfx/uniform-material.hh>
#include <scene/mesh.hh>

using namespace math;
using namespace scene;

static constexpr auto vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 position;

uniform mat4 model;

void main()
{
  gl_Position = model * vec4(position, 1.0f);
}
)";

static constexpr auto fragmentShaderSource = R"(
#version 430 core
out vec4 fragColor;

uniform vec3 baseColor;

void main()
{
  fragColor = vec4(baseColor, 1.0f);
}
)";

namespace gfx
{
  UniformMaterial::UniformMaterial()
    : UniformMaterial(color3(1.0f, 1.0f, 1.0f), color3(0.1f, 0.1f, 0.1f))
  {}

  UniformMaterial::UniformMaterial(const color3& baseColor)
    : UniformMaterial(baseColor, color3(0.1f, 0.1f, 0.1f))
  {}

  UniformMaterial::UniformMaterial(const color3& baseColor,
                                   const color3& ambient)
    : Material(
          std::make_shared<Shader>(vertexShaderSource, fragmentShaderSource))
    , baseColor_(baseColor)
    , ambient_(ambient)
  {}

  void UniformMaterial::apply(const RenderContext& context) const
  {
    glUseProgram(shader_->get_program_id());

    shader_->set_uniform<matrix4>("model", context.modelMatrix);
    shader_->set_uniform<color3>("baseColor", baseColor_);

    glBindVertexArray(context.vao_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, context.ebo_id);

    glDrawElements(context.mode, context.elements_count, GL_UNSIGNED_INT, 0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glUseProgram(0);
  }

} // namespace gfx
