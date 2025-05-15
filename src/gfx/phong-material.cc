#include <gfx/phong-material.hh>
#include <scene/directional-light.hh>

using namespace math;

static constexpr auto vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexNormal;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

out vec3 normal;

void main()
{
  gl_Position = projection * view * model * vec4(vertexPosition, 1.0f);
  normal = normalize(transpose(inverse(mat3(model))) * vertexNormal);
}
)";

static constexpr auto fragmentShaderSource = R"(
#version 430 core

#define MAX_DIRECTIONAL_LIGHTS 8

struct LightProperties
{
  vec3 color;
  vec3 direction;
};

uniform vec3 ambient;
uniform LightProperties directionalLights[MAX_DIRECTIONAL_LIGHTS];
uniform int directionalLightsCount;
uniform vec3 objectColor;

in vec3 normal;

out vec4 fragColor;

void main()
{
  vec3 scatteredLight = ambient;
  vec3 reflectedLight = vec3(0.0f);

  for (int i = 0; i < directionalLightsCount; i++)
  {
    vec3 light_dir = directionalLights[i].direction;

    float diffuse = max(0.0f, dot(normal, light_dir));

    scatteredLight += directionalLights[i].color * diffuse;
  }

  fragColor = vec4(objectColor.rgb * scatteredLight, 1.0f);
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

  PhongMaterial::PhongMaterial()
    : PhongMaterial(color3(1.0f, 1.0f, 1.0f), color3(0.25f, 0.25f, 0.25f))
  {}

  PhongMaterial::PhongMaterial(const math::color3& baseColor)
    : PhongMaterial(baseColor, color3(0.25f, 0.25f, 0.25f))
  {}

  PhongMaterial::PhongMaterial(const color3& baseColor, const color3& ambient)
    : Material(get_shader())
    , baseColor_(baseColor)
    , ambient_(ambient)
  {}

  void PhongMaterial::apply(const RenderContext& context) const
  {
    glUseProgram(shader_->get_program_id());

    shader_->set_uniform("projection", context.projection);
    shader_->set_uniform("view", context.view);
    shader_->set_uniform("model", context.model);
    shader_->set_uniform("ambient", ambient_);
    shader_->set_uniform("objectColor", baseColor_);

    auto directional_lights = context.directional_lights;
    auto directional_lights_count = directional_lights.size();

    shader_->set_uniform("directionalLightsCount", directional_lights_count);
    for (size_t i = 0; i < directional_lights_count; i++)
    {
      auto color = directional_lights[i]->color;
      auto direction = directional_lights[i]->direction;
      auto base = "directionalLights[" + std::to_string(i) + "]";

      shader_->set_uniform(base + ".color", color);
      shader_->set_uniform(base + ".direction", direction);
    }

    glBindVertexArray(context.vao_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, context.ebo_id);

    glDrawElements(context.mode, context.elements_count, GL_UNSIGNED_INT, 0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glUseProgram(0);
  }
} // namespace gfx
