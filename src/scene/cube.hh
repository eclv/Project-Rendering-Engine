#pragma once

#include <memory>

#include <scene/mesh.hh>

namespace scene
{
  class Cube : public Mesh
  {
  public:
    Cube(const std::string& name);
  };
} // namespace scene
