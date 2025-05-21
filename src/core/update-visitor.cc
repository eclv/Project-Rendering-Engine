#include <algorithm>
#include <cmath>
#include <string>

#include <anim/animation.hh>
#include <core/engine.hh>
#include <core/input.hh>
#include <core/update-visitor.hh>
#include <math/matrix4.hh>
#include <math/vector3.hh>
#include <scene/camera.hh>
#include <scene/mesh.hh>

using namespace math;
using namespace types;

namespace core
{
  void UpdateVisitor::operator()(scene::Scene& scene)
  {
    Visitor::operator()(scene);
  }

  void UpdateVisitor::operator()(scene::Camera& camera)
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
                    * (std::clamp(-core::input.mouse_motion.x / 100.0f, -100.0f,
                                  100.0f))
                + camera.transform.get_up_vector()
                    * (std::clamp(core::input.mouse_motion.y / 100.0f, -100.0f,
                                  100.0f)),
            camera.transform.get_position()
                + camera.transform.get_look_vector() * 2.5f);
        // std::cout << core::input.mouse_motion << "\n";
      }
    }

    if (camera.subject)
    {
      camera.transform = Transform(camera.transform.get_position(),
                                   camera.subject->transform.get_position());
    }

    Visitor::operator()(camera);
  }

  void UpdateVisitor::operator()(scene::DirectionalLight& directionalLight)
  {
    Visitor::operator()(directionalLight);
  }

  void UpdateVisitor::operator()(scene::Grid& grid)
  {
    Visitor::operator()(grid);
  }

  void UpdateVisitor::operator()(scene::Mesh& mesh)
  {
    float dt = core::input.get_delta_time();
    int id = core::engine.current_scene;

    if (id == 2)
    {
      auto rot = matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));
      if (mesh.name == std::string("RedCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
    }
    else if (id == 3)
    {
      auto rot = matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));
      if (mesh.name == std::string("RedCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);

      rot = matrix4::rotate(-60.0f * dt * M_PI / 180.0f, vector3(1, 0, 0));
      if (mesh.name == std::string("WhiteCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
    }
    else if (id == 4 || id == 8)
    {
      auto rot = matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));
      if (mesh.name == std::string("RedCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);

      rot = matrix4::rotate(-60.0f * dt * M_PI / 180.0f, vector3(1, 0, 0));
      if (mesh.name == std::string("WhiteCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);

      rot = matrix4::rotate(-60.0f * dt * M_PI / 180.0f, vector3(0, 1, 0));
      if (mesh.name == std::string("BlueCube"))
        mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
    }

    // static int b = 0;

    // static vector3 dir;

    // if (b == 0)
    // {
    //   auto rot = matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(0, 1,
    //   0));

    //   mesh.transform = types::Transform(mesh.transform.get_matrix() * rot);
    //   // mesh.transform += mesh.transform.get_look_vector() * 0.01f;
    // }
    // else if (b == 1)
    // {
    //   auto rot = matrix4::rotate(60.0f * dt * M_PI / 180.0f, vector3(1, 0,
    //   0)); mesh.transform = types::Transform(mesh.transform.get_matrix() *
    //   rot);
    // }
    // else
    // {
    //   auto rot = matrix4::rotate(-60.0f * dt * M_PI / 180.0f, vector3(0, 1,
    //   0)); mesh.transform = types::Transform(mesh.transform.get_matrix() *
    //   rot);
    // }

    // b = (b + 1) % 3;

    // b = (b + 1) % 3;
    //  static std::list<std::tuple<int, math::matrix4>> event
    //  {
    //    std::make_tuple(0, mesh.transform.matrix),
    //    std::make_tuple(2, Transform(vector3(), vector3(1,1,1)).matrix),
    //    std::make_tuple(2, Transform(vector3(), vector3(0,1,0)).matrix)
    //  };
    //  static anim::Animation animat(10, true, event);
    //  static bool tmp = false;
    //  if (animat.start == false && tmp == false)
    //  {
    //    animat.Start();
    //    tmp = true;
    //  }
    //  auto t = animat.Update();

    // mesh.transform.matrix = t;
    Visitor::operator()(mesh);
  }
} // namespace core
