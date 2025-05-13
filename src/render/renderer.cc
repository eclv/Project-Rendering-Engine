#include <cmath>

#include <imgui.h>

#include <gfx/material.hh>
#include <math/color3.hh>
#include <render/renderer.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>
#include <scene/directional-light.hh>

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
      directionalLights_ = scene.directionalLights;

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
    context.projection = projection_;
    context.view = view_;
    context.model = transform;

    grid.get_material().apply(context);

    ConstVisitor::operator()(grid);
  }

  void Renderer::operator()(const Mesh& mesh)
  {
    if (mesh.material)
    {
      auto transform = mesh.transform.compute_transform_matrix();

      // static float x = 0.0f;
      // static float y = 0.0f;
      // static float z = 0.0f;

      // ImGui::SliderFloat("X", &x, -180.0f, 180.0f);
      // ImGui::SliderFloat("Y", &y, -180.0f, 180.0f);
      // ImGui::SliderFloat("Z", &z, -180.0f, 180.0f);

      // quaternion q = quaternion::fromEulerAngles(
      //                 y * M_PI / 180.0f, z * M_PI / 180.0f, x * M_PI / 180.0f);

      // transform = types::Transform(vector3(), q).compute_transform_matrix();

      gfx::RenderContext context;
      context.vao_id = mesh.get_vao_id();
      context.ebo_id = mesh.get_triangles_ebo_id();
      context.elements_count = mesh.get_triangles_count();
      context.mode = GL_TRIANGLES;
      context.projection = projection_;
      context.view = view_;
      context.model = transform;
      context.directional_lights = directionalLights_;

      mesh.material->apply(context);

      // context.ebo_id = mesh.get_edges_ebo_id();
      // context.elements_count = mesh.get_edges_count();
      // context.mode = GL_LINES;
      // context.model = types::Transform(vector3(), q, vector3(1.001f, 1.001f, 1.001f)).compute_transform_matrix();

      // static auto mat = gfx::UniformMaterial(color3(0, 0, 0));

      // static bool b = false;

      // ImGui::Checkbox("Wireframe", &b);

      // if (b)
      //   mat.apply(context);
    }

    ConstVisitor::operator()(mesh);
  }
} // namespace render
