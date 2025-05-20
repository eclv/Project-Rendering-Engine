#include <algorithm>
#include <cmath>

#include <SDL2/SDL.h>
#include <imgui.h>

#include <core/input.hh>
#include <gfx/material.hh>
#include <math/color3.hh>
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
    if (camera.enable_input)
    {
      float dt = core::input.get_delta_time();

      auto look = camera.transform.get_look_vector();
      auto up = camera.transform.get_up_vector();
      auto right = camera.transform.get_right_vector();
      int speed = 2;

      if (core::input.get_key(core::Input::KeyCode::Z))
        camera.transform += look * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::Q))
        camera.transform += -right * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::S))
        camera.transform += -look * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::D))
        camera.transform += right * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::A))
        camera.transform += -up * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::E))
        camera.transform += up * speed * dt;
      if (core::input.get_key(core::Input::KeyCode::Mouse1))
        core::input.lock_mouse();
      else
        core::input.unlock_mouse();

      if (core::input.mouse_locked)
      {
        camera.transform = Transform(
            camera.transform.get_position()
                + camera.transform.get_right_vector()
                    * (std::clamp(core::input.mouse_motion.x, -100.0f, 100.0f) / 1000.0f)
            // + camera.transform.get_up_vector()
            // * (core::input.mouse_motion.y / 1000.0f)
            ,
            camera.transform.get_position()
                + camera.transform.get_look_vector() * 3);
        // std::cout << core::input.mouse_motion << "\n";
      }
    }

    if (camera.subject)
    {
      camera.transform = Transform(camera.transform.get_position(),
                                   camera.subject->transform.get_position());
    }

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
      float dt = core::input.get_delta_time();

      static int b = 0;

      static vector3 dir;

      if (b == 0)
      {
        auto rot =
            matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));

        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
        // mesh.transform += mesh.transform.get_look_vector() * 0.01f;
      }
      else if (b == 1)
      {
        auto rot =
            matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(1, 0, 0));
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
      }
      else
      {
        auto rot =
            matrix4::rotate(-60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
      }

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
      // mat.apply(context);
    }

    Visitor::operator()(mesh);
  }
} // namespace render
