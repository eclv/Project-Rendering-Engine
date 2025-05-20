#include <imgui.h>

#include <editor/properties.hh>
#include <gfx/material.hh>
#include <math/vector3.hh>
#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/mesh.hh>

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
    vector3 pos = mesh.transform.get_position();
    ImGui::DragFloat3("Position", pos.data());
    ImGui::ColorEdit3("Color", mesh.material->color.data());

    mesh.transform += -mesh.transform.get_position();
    mesh.transform += pos;
  }

} // namespace editor
