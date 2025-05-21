#pragma once

#include <memory>
#include <vector>

#include <gfx/fwd.hh>
#include <math/vector3.hh>
#include <scene/instance.hh>
#include <scene/object.hh>

namespace scene
{
  typedef unsigned int u32;

  struct Vertex
  {
    math::vector3 position;
    math::vector3 normal;
  };

  class Mesh : public Object
  {
  public:
    Mesh(const std::string& name, std::vector<Vertex> vertices,
         std::vector<u32> triangles);
    Mesh(const std::string& name, const std::string& filename);

    virtual ~Mesh();

    void accept(Visitor& visitor) override;

    int get_triangles_count() const;
    int get_edges_count() const;
    u32 get_vao_id() const;
    u32 get_vbo_id() const;
    u32 get_triangles_ebo_id() const;
    u32 get_edges_ebo_id() const;

    math::vector3 size;
    std::shared_ptr<gfx::Material> material;

    bool wireframe = false;

  private:
    int triangles_count_;
    int edges_count_;

    u32 vao_id_;
    u32 vbo_id_;
    u32 triangles_ebo_id_;
    u32 edges_ebo_id_;
  };
} // namespace scene

#include <scene/mesh.hxx>
