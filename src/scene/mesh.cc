#include <array>
#include <fstream>
#include <sstream>

#include <GL/glew.h>

#include <gfx/material.hh>
#include <gfx/phong-material.hh>
#include <math/vector3.hh>
#include <scene/mesh.hh>

using namespace math;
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

  Mesh::Mesh(const std::string& name, const std::string& filename)
    : Object(name)
    , material(std::make_shared<gfx::PhongMaterial>())
    , size(vector3(1, 1, 1))
  {
    std::vector<Vertex> vertices;
    std::vector<u32> triangles;

    std::ifstream file(filename);
    if (file.is_open())
    {
      int start = 0;

      std::vector<vector3> positions;
      std::vector<vector3> normals;
      // std::set<Vertex> vertexToIndex;
      // std::map<Vertex, unsigned int> vertexToIndex;

      std::string line;
      while (std::getline(file, line))
      {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v")
        {
          vector3 pos;
          iss >> pos.x >> pos.y >> pos.z;
          positions.push_back(pos);
        }
        else if (prefix == "vn")
        {
          vector3 normal;
          iss >> normal.x >> normal.y >> normal.z;
          normals.push_back(normal);
        }
        else if (prefix == "f")
        {
          std::string v1, v2, v3, v4;
          iss >> v1 >> v2 >> v3 >> v4;

          auto faceData = v4.empty()
              ? std::vector<std::string>{ v1, v2, v3 }
              : std::vector<std::string>{ v1, v2, v3, v4 };

          for (const std::string& vert : faceData)
          {
            std::istringstream vstream(vert);
            std::string p, t, n;
            std::getline(vstream, p, '/');
            std::getline(vstream, t, '/');
            std::getline(vstream, n, '/');

            Vertex vertex = { positions[std::stoi(p) - 1],
                              normals[std::stoi(n) - 1] };

            vertices.push_back(vertex);
          }

          if (v4.empty())
          {
            triangles.push_back(start);
            triangles.push_back(start + 1);
            triangles.push_back(start + 2);

            start += 3;
          }
          else
          {
            triangles.push_back(start);
            triangles.push_back(start + 1);
            triangles.push_back(start + 2);
            triangles.push_back(start + 2);
            triangles.push_back(start + 3);
            triangles.push_back(start);

            start += 4;
          }
        }
      }
    }

    triangles_count_ = triangles.size();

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

  Mesh::Mesh(const std::string& name, std::vector<Vertex> vertices,
             std::vector<u32> triangles)
    : Object(name)
    , triangles_count_(triangles.size())
    , material(std::make_shared<gfx::PhongMaterial>())
    , size(vector3(1, 1, 1))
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

  void Mesh::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
