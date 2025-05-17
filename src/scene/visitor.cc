#include <iostream>

#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>
#include <scene/scene.hh>
#include <scene/visitor.hh>

namespace scene
{
  void Visitor::operator()(Scene& scene)
  {
    for (auto child : scene.get_children())
      child->accept(*this);
  }

  void Visitor::operator()(Camera& camera)
  {
    for (auto child : camera.get_children())
      child->accept(*this);
  }

  void Visitor::operator()(DirectionalLight& directionalLight)
  {
    for (auto child : directionalLight.get_children())
      child->accept(*this);
  }

  void Visitor::operator()(Grid& grid)
  {
    for (auto child : grid.get_children())
      child->accept(*this);
  }

  void Visitor::operator()(Mesh& mesh)
  {
    for (auto child : mesh.get_children())
      child->accept(*this);
  }
} // namespace scene
