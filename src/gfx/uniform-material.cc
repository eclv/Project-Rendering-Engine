#include <gfx/uniform-material.hh>
#include <scene/mesh.hh>

using namespace math;
using namespace scene;

static constexpr auto vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 position;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 transform;

void main()
{
  gl_Position = projection * view * transform * vec4(position, 1.0f);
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
  UniformMaterial::UniformMaterial(const color3& baseColor)
    : Material(
          std::make_shared<Shader>(vertexShaderSource, fragmentShaderSource))
    , baseColor_(baseColor)
  {}

  void UniformMaterial::apply(const Mesh& mesh, math::matrix4 view,
                              math::matrix4 projection)
  {
    matrix4 transform = mesh.transform.compute_transform_matrix();

    glUseProgram(shader_->get_program_id());

    shader_->set_uniform<matrix4>("view", view);
    shader_->set_uniform<matrix4>("projection", projection);
    shader_->set_uniform<matrix4>("transform", transform);
    shader_->set_uniform<color3>("baseColor", baseColor_);

    glBindVertexArray(mesh.get_vao_id());
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.get_triangles_ebo_id());

    glDrawElements(GL_TRIANGLES, mesh.get_triangles_count(), GL_UNSIGNED_INT,
                   0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glUseProgram(0);
  }
} // namespace gfx
