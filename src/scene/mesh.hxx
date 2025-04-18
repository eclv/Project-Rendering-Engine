#include <scene/mesh.hh>

namespace scene
{
  inline int Mesh::get_triangles_count() const
  {
    return triangles_count_;
  }

  inline int Mesh::get_edges_count() const
  {
    return edges_count_;
  }

  inline u32 Mesh::get_vao_id() const
  {
    return vao_id_;
  }

  inline u32 Mesh::get_vbo_id() const
  {
    return vbo_id_;
  }

  inline u32 Mesh::get_triangles_ebo_id() const
  {
    return triangles_ebo_id_;
  }

  inline u32 Mesh::get_edges_ebo_id() const
  {
    return edges_ebo_id_;
  }
} // namespace scene
