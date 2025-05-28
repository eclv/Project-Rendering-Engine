#include <cmath>
#include <list>

#include <imgui.h>

#include <anim/animation.hh>
#include <core/engine.hh>
#include <core/task-scheduler.hh>
#include <editor/properties.hh>
#include <gfx/material.hh>
#include <math/vector3.hh>
#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/mesh.hh>
#include <types/transform.hh>

using namespace types;
using namespace math;
using namespace scene;

namespace editor
{
  void Properties::operator()(scene::Scene& scene)
  {
    // FIXME
  }

  void Properties::operator()(scene::Camera& camera)
  {
    vector3 rot = camera.transform.get_euler_angles();
    vector3 pos = camera.transform.get_position();

    ImGui::DragFloat3("Position", pos.data(), 0.01f);
    ImGui::DragFloat3("Rotation", rot.data(), 1.0f, -180.0f, 180.0f);
    ImGui::DragFloat("FOV", &camera.field_of_view, 1, 10.0f, 270.0f);
    if (ImGui::Button("Subject"))
      core::engine.get_scene().p.subject = &camera;

    rot = rot - camera.transform.get_euler_angles();

    auto x = matrix4::rotate(rot.x * M_PI / 180.0f, vector3(1, 0, 0));
    auto y = matrix4::rotate(0 * rot.y * M_PI / 180.0f, vector3(0, 1, 0));
    auto z = matrix4::rotate(rot.z * M_PI / 180.0f, vector3(0, 0, 1));
    auto tr = matrix4::translate(pos - camera.transform.get_position());

    camera.transform = Transform(camera.transform.matrix * tr * x * y * z);

    camera.transform += -camera.transform.get_position();
    camera.transform += pos;
  }

  void Properties::operator()(scene::DirectionalLight& directionalLight)
  {
    ImGui::ColorEdit3("LightColor", directionalLight.color.data());
    ImGui::DragFloat3("LightDirection", directionalLight.direction.data(),
                      0.1f);
    directionalLight.direction = directionalLight.direction.normalize();
  }

  void Properties::operator()(scene::Grid& grid) {}

  void Properties::operator()(scene::Mesh& mesh)
  {
    static bool has_started = false;
    static bool t_button = false;
    static std::list<std::tuple<int, math::matrix4>> event;
    static anim::Animation animat(0, false, event);
    static float a = 0.0f;

    if (!has_started && !t_button)
    {
      event = {
        std::make_tuple(0, mesh.transform.matrix),
        std::make_tuple(
            1, types::Transform(vector3(0, 0.5f, 0), vector3(0, 1, 3)).matrix),
        std::make_tuple(
            1,
            types::Transform(vector3(1, 0.5f, -1), vector3(-2, -2, 2)).matrix),
        std::make_tuple(
            1,
            types::Transform(vector3(0, 0.5f, 0), vector3(0, 0.5f, 1)).matrix)
      };
      animat = anim::Animation(4, false, event);
    }

    vector3 rot = mesh.transform.get_euler_angles();
    vector3 pos = mesh.transform.get_position();

    ImGui::DragFloat3("Position", pos.data(), 0.01f);
    ImGui::DragFloat3("Rotation", rot.data(), 1.0f, -180.0f, 180.0f);
    ImGui::DragFloat3("Size", mesh.size.data(), 0.1f, 0.01f, 10.0f);
    ImGui::ColorEdit3("Color", mesh.material->color.data());

    rot = rot - mesh.transform.get_euler_angles();

    auto x = matrix4::rotate(rot.x * M_PI / 180.0f, vector3(1, 0, 0));
    auto y = matrix4::rotate(rot.y * M_PI / 180.0f, vector3(0, 1, 0));
    auto z = matrix4::rotate(rot.z * M_PI / 180.0f, vector3(0, 0, 1));
    auto tr = matrix4::translate(pos - mesh.transform.get_position());

    if (ImGui::Button("Play") && !t_button)
    {
      has_started = true;
      animat.Start();
      std::cout << "Play\n";
    }
    if (animat.start)
    {
      auto t = animat.Update();
      mesh.transform = types::Transform(t);
    }
    else if (!t_button)
    {
      auto t = animat.Set_time(0);
      mesh.transform = types::Transform(t);
      has_started = false;
    }
    if (ImGui::Checkbox("Controls", &t_button))
    {
      if (!t_button && !has_started)
      {
        auto t = animat.Set_time(0);
        mesh.transform = types::Transform(t);
      }
    }
    if (ImGui::SliderFloat("Time", &a, 0.0f, 3.0f) && !has_started && t_button)
    {
      auto t = animat.Set_time(a);
      mesh.transform = types::Transform(t);
    }

    ImGui::Checkbox("Wireframe", &mesh.wireframe);

    // mesh.transform += -mesh.transform.get_position();
    // mesh.transform += pos;

    mesh.transform = Transform(mesh.transform.matrix * tr * x * y * z);

    // mesh.transform += -mesh.transform.get_position();
    // mesh.transform += pos;
  }

} // namespace editor
