#include <string>

#include <imgui.h>

#include <editor/properties.hh>
#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/pretty-printer.hh>
#include <scene/scene.hh>

#define WIDTH_OFFSET 5
#define WIDTH_SIZE 20
#define HEIGHT_OFFSET 25
#define HEIGHT_SIZE 20

namespace scene
{
  void PrettyPrinter::operator()(Scene& scene)
  {
    depth_ = 0;
    size_ = 0;

    ImGui::Begin("Scene Tree");

    ImGui::SetCursorPos(ImVec2(WIDTH_OFFSET + WIDTH_SIZE * depth_,
                               HEIGHT_OFFSET + HEIGHT_SIZE * size_++));
    if (ImGui::Button(scene.name.data()))
      current_ = &scene;

    depth_++;
    Visitor::operator()(scene);
    depth_--;

    if (current_)
    {
      editor::Properties p;
      current_->accept(p);

      Object* obj;
      if (subject && subject != current_)
      {
        if ((obj = dynamic_cast<Object*>(current_)))
          subject->subject = obj;
        else
          subject->subject = nullptr;
        subject = nullptr;
      }
    }

    ImGui::End();
  }

  void PrettyPrinter::operator()(Camera& camera)
  {
    ImGui::SetCursorPos(ImVec2(WIDTH_OFFSET + WIDTH_SIZE * depth_,
                               HEIGHT_OFFSET + HEIGHT_SIZE * size_++));
    if (ImGui::Button(camera.name.data()))
      current_ = &camera;

    depth_++;
    Visitor::operator()(camera);
    depth_--;
  }

  void PrettyPrinter::operator()(DirectionalLight& directionalLight)
  {
    ImGui::SetCursorPos(ImVec2(WIDTH_OFFSET + WIDTH_SIZE * depth_,
                               HEIGHT_OFFSET + HEIGHT_SIZE * size_++));
    if (ImGui::Button(directionalLight.name.data()))
      current_ = &directionalLight;

    depth_++;
    Visitor::operator()(directionalLight);
    depth_--;
  }

  void PrettyPrinter::operator()(Grid& grid)
  {
    ImGui::SetCursorPos(ImVec2(WIDTH_OFFSET + WIDTH_SIZE * depth_,
                               HEIGHT_OFFSET + HEIGHT_SIZE * size_++));
    if (ImGui::Button(grid.name.data()))
      current_ = &grid;

    depth_++;
    Visitor::operator()(grid);
    depth_--;
  }

  void PrettyPrinter::operator()(Mesh& mesh)
  {
    ImGui::SetCursorPos(ImVec2(WIDTH_OFFSET + WIDTH_SIZE * depth_,
                               HEIGHT_OFFSET + HEIGHT_SIZE * size_++));
    if (ImGui::Button(mesh.name.data()))
      current_ = &mesh;

    depth_++;
    Visitor::operator()(mesh);
    depth_--;
  }
} // namespace scene