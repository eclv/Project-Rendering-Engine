#include <cmath>

#include <imgui.h>

#include <anim/interpolation.hh>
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
using namespace anim;

namespace render
{
  void Renderer::operator()(scene::Scene& scene)
  {
    auto camera = scene.get_current_camera();

    if (camera)
    {
      view_ = camera->compute_view();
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
    context.model = transform.get_matrix();

    grid.get_material().apply(context);

    Visitor::operator()(grid);
  }

  void Renderer::operator()(Mesh& mesh)
  {
    if (mesh.material)
    {
      // test lerp
      static float t = 0.0f;
      static types::Transform transform1 = mesh.transform;
      static Interpolation interpol(
          mesh.transform.get_matrix(),
          mesh.transform.get_matrix()
              * matrix4::rotate(M_PI / 2, vector3(0, -1, 0))
              * matrix4::translate(vector3(1, 0,0)),
          5);
      static int b = 0;
      if (b == 0)
      {
        mesh.transform = types::Transform(interpol.Update(0.017f * 3.0f));
      }
      // static vector3 dir;

      // if (b == 0)
      // {
      //   auto rot = matrix4::rotate(1.0f * M_PI / 180.0f, vector3(1, 1, 1));
      //   mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
      // }
      // else if (b == 1)
      // {
      //   auto rot = matrix4::rotate(1.0f * M_PI / 180.0f, vector3(1, 0, 0));
      //   mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
      // }
      // else
      // {
      //   auto rot = matrix4::rotate(-1.0f * M_PI / 180.0f, vector3(0, 1, 0));
      //   mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
      // }

      b = (b + 1) % 3;

      gfx::RenderContext context;
      context.vao_id = mesh.get_vao_id();
      context.ebo_id = mesh.get_triangles_ebo_id();
      context.elements_count = mesh.get_triangles_count();
      context.mode = GL_TRIANGLES;
      context.projection = projection_;
      context.view = view_;
      context.model = mesh.transform.get_matrix();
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
      //   mat.apply(context);
    }

    Visitor::operator()(mesh);
  }
} // namespace render
