#include <imgui.h>

#include <gfx/material.hh>
#include <math/color3.hh>
#include <render/renderer.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>

using namespace math;
using namespace scene;

namespace render
{
  void Renderer::operator()(const scene::Scene& scene)
  {
    auto camera = scene.get_current_camera();

    if (camera)
    {
      view_ = camera->compute_view();
      projection_ = camera->compute_projection(800, 600);

      ConstVisitor::operator()(scene);
    }
  }

  void Renderer::operator()(const scene::Grid& grid)
  {
    auto transform = grid.transform.compute_transform_matrix();

    gfx::RenderContext context;
    context.vao_id = grid.get_vao_id();
    context.ebo_id = grid.get_ebo_id();
    context.elements_count = grid.get_edges_count();
    context.mode = GL_LINES;
    context.modelMatrix = projection_ * view_ * transform;

    grid.get_material().apply(context);

    ConstVisitor::operator()(grid);
  }

  void Renderer::operator()(const Mesh& mesh)
  {
    if (mesh.material)
    {
      auto transform = mesh.transform.compute_transform_matrix();

      gfx::RenderContext context;
      context.vao_id = mesh.get_vao_id();
      context.ebo_id = mesh.get_triangles_ebo_id();
      context.elements_count = mesh.get_triangles_count();
      context.mode = GL_TRIANGLES;
      context.modelMatrix = projection_ * view_ * transform;

      mesh.material->apply(context);
    }

    ConstVisitor::operator()(mesh);
  }
} // namespace render
