#pragma once

#include <gfx/shader.hh>
#include <math/matrix4.hh>
#include <scene/visitor.hh>

namespace render
{
  class Renderer : public scene::Visitor
  {
  public:
    using Visitor::operator();

    Renderer(scene::Camera& camera, int width, int height);

    void operator()(scene::Scene& scene) override;
    void operator()(scene::Mesh& mesh) override;
    void operator()(scene::Grid& grid) override;

  private:
    std::vector<scene::DirectionalLight*> directionalLights_;
    math::matrix4 view_;
    math::matrix4 projection_;
    gfx::Shader* gridShader_;
  };
} // namespace render
