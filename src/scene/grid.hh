#pragma once

#include <GL/glew.h>

#include <gfx/uniform-material.hh>
#include <scene/object.hh>

namespace scene
{
  class Grid : public Object
  {
  public:
    Grid(const std::string& name);
    ~Grid();

    void accept(Visitor& visitor) override;

    GLuint get_vao_id() const;
    GLuint get_vbo_id() const;
    GLuint get_ebo_id() const;
    GLsizei get_edges_count() const;

    const gfx::UniformMaterial& get_material() const;

  private:
    GLuint vao_id_;
    GLuint vbo_id_;
    GLuint ebo_id_;

    GLsizei edges_count_;

    std::shared_ptr<gfx::UniformMaterial> material_;
  };
} // namespace scene

#include <scene/grid.hxx>
