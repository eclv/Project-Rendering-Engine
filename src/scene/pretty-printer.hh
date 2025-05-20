#pragma once

#include <scene/visitor.hh>

namespace scene
{
  class PrettyPrinter : public Visitor
  {
  public:
    void operator()(Scene& scene);
    void operator()(Camera& camera);
    void operator()(DirectionalLight& directionalLight);
    void operator()(Grid& grid);
    void operator()(Mesh& mesh);

  private:
    Instance* current_ = nullptr;
    int depth_;
    int size_;
  };
}