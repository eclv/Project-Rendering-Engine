#include <list>

#include <imgui.h>

#include <anim/animation.hh>
#include <editor/properties.hh>
#include <gfx/material.hh>
#include <math/vector3.hh>
#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/mesh.hh>
#include <types/transform.hh>
#include <cmath>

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
    vector3 pos = camera.transform.get_position();
    ImGui::InputFloat3("Position", pos.data());

    camera.transform += -camera.transform.get_position();
    camera.transform += pos;
  }

  void Properties::operator()(scene::DirectionalLight& directionalLight)
  {
    ImGui::ColorEdit3("LightColor", directionalLight.color.data());
    ImGui::DragFloat3("LightDirection", directionalLight.direction.data());
  }

  void Properties::operator()(scene::Grid& grid) {}

  void Properties::operator()(scene::Mesh& mesh)
  {
    static bool has_started = false;
    static bool t_button = false;
    static std::list<std::tuple<int, math::matrix4>> event;
    static anim::Animation animat(0, false, event); 

    if (!has_started && !t_button)
    {
      event = { std::make_tuple(0, mesh.transform.matrix),
                std::make_tuple(
                    5, types::Transform(vector3(), vector3(1, 1, 1)).matrix),
                std::make_tuple(
                    10, types::Transform(vector3(), vector3(0, 1, 0)).matrix) };
      animat = anim::Animation(4, false, event);
    }

    static float a = 0.0f;
    vector3 pos = mesh.transform.get_position();
    ImGui::DragFloat3("Position", pos.data());
    ImGui::ColorEdit3("Color", mesh.material->color.data());

    mesh.transform += -mesh.transform.get_position();
    mesh.transform += pos;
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
    else
    {
      has_started = false;
    }
    if (ImGui::Checkbox("t mode", &t_button))
    {
      if (!t_button && !has_started)
      {
        auto t = animat.Set_time(0);
        mesh.transform = types::Transform(t);
      }
    }
    if (ImGui::SliderFloat("t", &a, 0.0f, 15.0f) && !has_started && t_button)
    {
      auto t = animat.Set_time(a);
      mesh.transform = types::Transform(t);
    }
  }

} // namespace editor
