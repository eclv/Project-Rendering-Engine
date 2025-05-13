#pragma once

#include <gfx/shader.hh>
#include <math/matrix4.hh>
#include <scene/const-visitor.hh>

namespace render
{
  class Renderer : public scene::ConstVisitor
  {
  public:
    using ConstVisitor::operator();

    void operator()(const scene::Scene& scene) override;
    void operator()(const scene::Mesh& mesh) override;
    void operator()(const scene::Grid& grid) override;

  private:
    std::vector<scene::DirectionalLight*> directionalLights_;
    math::matrix4 view_;
    math::matrix4 projection_;
    gfx::Shader* gridShader_;
  };
} // namespace render
