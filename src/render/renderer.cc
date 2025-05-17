#include <cmath>

#include <imgui.h>

#include <gfx/material.hh>
#include <math/color3.hh>
#include <render/renderer.hh>
#include <scene/directional-light.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>

using namespace math;
using namespace scene;

namespace render
{
  void Renderer::operator()(scene::Scene& scene)
  {
    auto camera = scene.get_current_camera();

    if (camera)
    {
      view_ = camera->transform;
      projection_ = camera->compute_projection(800, 600);
      directionalLights_ = scene.directionalLights;

      Visitor::operator()(scene);
    }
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
    context.model = transform;

    grid.get_material().apply(context);

    Visitor::operator()(grid);
  }

  void Renderer::operator()(Mesh& mesh)
  {
    if (mesh.material)
    {
      gfx::RenderContext context;
      context.vao_id = mesh.get_vao_id();
      context.ebo_id = mesh.get_triangles_ebo_id();
      context.elements_count = mesh.get_triangles_count();
      context.mode = GL_TRIANGLES;
      context.projection = projection_;
      context.view = view_;
      context.model = mesh.transform;
      context.directional_lights = directionalLights_;

      mesh.material->apply(context);

      // context.ebo_id = mesh.get_edges_ebo_id();
      // context.elements_count = mesh.get_edges_count();
      // context.mode = GL_LINES;
      // context.model = mesh.transform;

      // static auto mat = gfx::UniformMaterial(color3(0, 0, 0));

      // static bool b = false;

      // ImGui::Checkbox("Wireframe", &b);

      // if (b)
      //   mat.apply(context);
    }

    Visitor::operator()(mesh);
  }
} // namespace render
