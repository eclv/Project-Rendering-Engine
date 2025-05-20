#include <scene/factory.hh>

namespace scene
{
  inline Camera* make_camera(const std::string& name, int field_of_view)
  {
    return new Camera(name, field_of_view);
  }

  inline Grid* make_grid(const std::string& name) { return new Grid(name); }

  inline Mesh* make_mesh(const std::string& name, std::vector<Vertex> vertices,
                         std::vector<u32> triangles)
  {
    return new Mesh(name, vertices, triangles);
  }

  inline Cube* make_cube(const std::string& name) { return new Cube(name); }
} // namespace scene
