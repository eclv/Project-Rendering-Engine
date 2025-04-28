#pragma once

#include <math/matrix4.hh>
#include <scene/const-visitor.hh>

namespace render
{
  class Renderer : public scene::ConstVisitor
  {
  public:
    using ConstVisitor::operator();

    ~Renderer() = default;

    void operator()(const scene::Scene& scene) override;
    void operator()(const scene::Mesh& mesh) override;

  private:
    math::matrix4 view_;
    math::matrix4 projection_;
  };
} // namespace render
