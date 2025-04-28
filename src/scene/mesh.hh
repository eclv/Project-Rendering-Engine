#pragma once

#include <memory>
#include <vector>

#include <gfx/fwd.hh>
#include <math/vector3.hh>
#include <scene/instance.hh>
#include <scene/object.hh>
#include <types/transform.hh>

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
    /// @brief Construct a Mesh from vertex and triangle data.
    ///
    /// @param vertices A flat array of vertex positions (e.g., x1, y1, z1, x2,
    /// y2, z2, ...).
    /// @param triangles An array of indices defining each triangle (3 indices
    /// per triangle).
    ///
    /// This constructor sets up the necessary OpenGL buffers (VAO, VBO, EBO)
    /// to render the mesh.
    Mesh(std::vector<Vertex> vertices, std::vector<u32> triangles);

    /// @brief Destructor for the Mesh.
    ///
    /// Cleans up GPU resources (VAO, VBO, EBO) allocated during construction.
    virtual ~Mesh();

    void accept(ConstVisitor& visitor) override;

    int get_triangles_count() const;
    int get_edges_count() const;
    u32 get_vao_id() const;
    u32 get_vbo_id() const;
    u32 get_triangles_ebo_id() const;
    u32 get_edges_ebo_id() const;

    /// @brief The material used to render the mesh.
    std::shared_ptr<gfx::Material> material = nullptr;

  private:
    /// @brief Number of triangles to render.
    int triangles_count_;

    int edges_count_;

    /// @brief OpenGL Vertex Array Object.
    u32 vao_id_;

    /// @brief OpenGL Vertex Buffer Object (stores vertex data).
    u32 vbo_id_;

    /// @brief OpenGL Element Buffer Object (stores triangle indices).
    u32 triangles_ebo_id_;

    u32 edges_ebo_id_;
  };
} // namespace scene

#include <scene/mesh.hxx>
