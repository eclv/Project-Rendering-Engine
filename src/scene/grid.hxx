#include <scene/grid.hh>

namespace scene
{
  inline GLuint Grid::get_vao_id() const { return vao_id_; }
  inline GLuint Grid::get_vbo_id() const { return vbo_id_; }
  inline GLuint Grid::get_ebo_id() const { return ebo_id_; }
  inline GLsizei Grid::get_edges_count() const { return edges_count_; }

  inline const gfx::UniformMaterial& Grid::get_material() const
  {
    return *material_;
  }
} // namespace scene