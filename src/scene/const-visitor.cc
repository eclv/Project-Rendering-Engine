#include <iostream>

#include <scene/camera.hh>
#include <scene/const-visitor.hh>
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

  void ConstVisitor::operator()(const Mesh& mesh)
  {
    for (auto child : mesh.get_children())
      child->accept(*this);
  }
} // namespace scene
