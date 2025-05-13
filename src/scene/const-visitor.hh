#pragma once

#include <scene/fwd.hh>

namespace scene
{
  class ConstVisitor
  {
  public:
    virtual ~ConstVisitor() = default;

    virtual void operator()(const Scene& scene);
    virtual void operator()(const Camera& camera);
    virtual void operator()(const DirectionalLight& directionalLight);
    virtual void operator()(const Grid& grid);
    virtual void operator()(const Mesh& mesh);
  };
} // namespace scene
