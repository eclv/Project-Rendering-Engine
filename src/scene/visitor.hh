#pragma once

#include <scene/fwd.hh>

namespace scene
{
  class Visitor
  {
  public:
    virtual ~Visitor() = default;

    virtual void operator()(Scene& scene);
    virtual void operator()(Camera& camera);
    virtual void operator()(DirectionalLight& directionalLight);
    virtual void operator()(Grid& grid);
    virtual void operator()(Mesh& mesh);
  };
} // namespace scene
