#include <algorithm>
#include <cmath>

#include <SDL2/SDL.h>
#include <imgui.h>

#include <core/input.hh>
#include <gfx/material.hh>
#include <math/color3.hh>
#include <math/quaternion.hh>
#include <render/renderer.hh>
#include <scene/directional-light.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>

using namespace math;
using namespace scene;
using namespace types;

namespace render
{
  Renderer::Renderer(scene::Camera& camera, int width, int height)
  {
    view_ = camera.compute_view();
    projection_ = camera.compute_projection(width, height);
  }

  void Renderer::operator()(scene::Scene& scene)
  {
    directionalLights_ = scene.directionalLights;

    Visitor::operator()(scene);
  }

  void Renderer::operator()(scene::Grid& grid)
  {
    auto transform = grid.transform;

    gfx::RenderContext context;
    context.vao_id = grid.get_vao_id();
    context.ebo_id = grid.get_ebo_id();
    context.elements_count = grid.get_edges_count();
    context.mode = GL_LINES;
    context.projection = projection_;
    context.view = view_;
    context.model = transform.get_matrix();

    grid.get_material().apply(context);

    Visitor::operator()(grid);
  }

  void Renderer::operator()(Mesh& mesh)
  {
    if (mesh.material)
    {
      // clang-format off
      const float data[16] = {
        mesh.size.x, 0,           0,           0,
        0,           mesh.size.y, 0,           0,
        0,           0,           mesh.size.z, 0,
        0,           0,           0,           1,
      };
      // clang-format on

      gfx::RenderContext context;
      context.vao_id = mesh.get_vao_id();
      context.ebo_id = mesh.get_triangles_ebo_id();
      context.elements_count = mesh.get_triangles_count();
      context.mode = GL_TRIANGLES;
      context.projection = projection_;
      context.view = view_;
      context.model = mesh.transform.get_matrix() * matrix4(data);
      context.directional_lights = directionalLights_;

      mesh.material->apply(context);

      // context.ebo_id = mesh.get_edges_ebo_id();
      // context.elements_count = mesh.get_edges_count();
      // context.mode = GL_LINES;
      // context.model = mesh.transform.get_matrix();

      // static auto mat = gfx::UniformMaterial(color3(0, 0, 0));
      // static bool wireframe = false;

      // ImGui::Checkbox("Wireframe", &wireframe);

      // if (wireframe)
      // mat.apply(context);
    }

    Visitor::operator()(mesh);
  }
} // namespace render
