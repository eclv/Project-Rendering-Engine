#include <iostream>

#include <scene/camera.hh>
#include <scene/const-visitor.hh>
#include <scene/directional-light.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>

namespace scene
{
  void ConstVisitor::operator()(const Scene& scene)
  {
    for (auto child : scene.get_children())
      child->accept(*this);
  }

  void ConstVisitor::operator()(const Camera& camera)
  {
    for (auto child : camera.get_children())
      child->accept(*this);
  }

  void ConstVisitor::operator()(const DirectionalLight& directionalLight)
  {
    for (auto child : directionalLight.get_children())
      child->accept(*this);
  }

  void ConstVisitor::operator()(const Grid& grid)
  {
    for (auto child : grid.get_children())
      child->accept(*this);
  }

  void ConstVisitor::operator()(const Mesh& mesh)
  {
    for (auto child : mesh.get_children())
      child->accept(*this);
  }
} // namespace scene
