#include <GL/glew.h>

#include <gfx/material.hh>
#include <gfx/uniform-material.hh>
#include <scene/mesh.hh>

using namespace gfx;

namespace scene
{
  namespace
  {
    std::vector<u32> build_edges(const std::vector<u32>& triangles)
    {
      std::vector<u32> edges;

      for (size_t i = 0; i < triangles.size(); i += 3)
      {
        u32 v0 = triangles[i];
        u32 v1 = triangles[i + 1];
        u32 v2 = triangles[i + 2];

        edges.push_back(v0);
        edges.push_back(v1);
        edges.push_back(v1);
        edges.push_back(v2);
        edges.push_back(v2);
        edges.push_back(v0);
      }

      return edges;
    }
  } // namespace

  Mesh::Mesh(std::vector<Vertex> vertices, std::vector<u32> triangles)
    : triangles_count_(triangles.size())
    , material(std::make_shared<gfx::UniformMaterial>())
  {
    std::vector<u32> edges = build_edges(triangles);
    edges_count_ = edges.size();

    glGenVertexArrays(1, &vao_id_);
    glGenBuffers(1, &vbo_id_);
    glGenBuffers(1, &triangles_ebo_id_);
    glGenBuffers(1, &edges_ebo_id_);

    glBindVertexArray(vao_id_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_id_);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex),
                 vertices.data(), GL_STATIC_DRAW);

    auto stride = 6 * sizeof(float);
    auto offset = reinterpret_cast<void*>(3 * sizeof(float));

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, triangles_ebo_id_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 triangles.size() * sizeof(unsigned int), triangles.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, edges_ebo_id_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, edges.size() * sizeof(unsigned int),
                 edges.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
  }

  Mesh::~Mesh()
  {
    glDeleteVertexArrays(1, &vao_id_);
    glDeleteBuffers(1, &vbo_id_);
    glDeleteBuffers(1, &triangles_ebo_id_);
    glDeleteBuffers(1, &edges_ebo_id_);
  }

  void Mesh::accept(ConstVisitor& visitor) { visitor(*this); }
} // namespace scene
