#include <gfx/material.hh>
#include <render/renderer.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>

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

  void Renderer::operator()(const Mesh& mesh)
  {
    if (mesh.material)
      mesh.material->apply(mesh, view_, projection_);

    ConstVisitor::operator()(mesh);
  }
} // namespace render
