#include <scene/factory.hh>

namespace scene
{
  inline Camera* make_camera(int field_of_view)
  {
    return new Camera(field_of_view);
  }

  inline Grid* make_grid()
  {
    return new Grid();
  }

  inline Mesh* make_mesh(std::vector<Vertex> vertices,
                         std::vector<u32> triangles)
  {
    return new Mesh(vertices, triangles);
  }

  inline Cube* make_cube()
  {
    return new Cube();
  }
} // namespace scene
