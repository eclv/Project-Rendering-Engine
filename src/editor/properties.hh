#pragma once

#include <scene/visitor.hh>

namespace editor
{
  class Properties : public scene::Visitor
  {
  public:
    void operator()(scene::Scene& scene);
    void operator()(scene::Camera& camera);
    void operator()(scene::DirectionalLight& directionalLight);
    void operator()(scene::Grid& grid);
    void operator()(scene::Mesh& mesh);
  };
} // namespace editor
