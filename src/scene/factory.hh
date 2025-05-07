#pragma once

#include <scene/camera.hh>
#include <scene/cube.hh>
#include <scene/grid.hh>
#include <scene/mesh.hh>

namespace scene
{
  Camera* make_camera(int field_of_view);

  Grid* make_grid();

  Mesh* make_mesh(std::vector<Vertex> vertices, std::vector<u32> triangles);

  Cube* make_cube();
} // namespace scene

#include <scene/factory.hxx>
