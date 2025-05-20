#include <vector>

#include <GL/glew.h>

#include <math/vector3.hh>
#include <scene/grid.hh>

using namespace math;

static constexpr auto vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 position;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 transform;

void main()
{
  gl_Position = projection * view * transform * vec4(position, 1.0f);
}
)";

static constexpr auto fragmentShaderSource = R"(
#version 430 core
out vec4 fragColor;

void main()
{
  fragColor = vec4(0.5f, 0.5f, 0.5f, 1.0f);
}
)";

namespace scene
{
  namespace
  {
    std::vector<vector3> generateVertices(int size)
    {
      std::vector<vector3> vertices;
      float range = 0.5f * (size / 2);

      for (int i = 0; i < size; i++)
      {
        float value = 0.5f * (i - size / 2);

        vertices.push_back({ value, 0.0f, range });
        vertices.push_back({ value, 0.0f, -range });
        vertices.push_back({ range, 0.0f, value });
        vertices.push_back({ -range, 0.0f, value });
      }

      return vertices;
    }

    std::vector<unsigned int> generateEdges(int size)
    {
      std::vector<unsigned int> edges;

      for (int i = 0; i < size * 2; i++)
      {
        edges.push_back(i * 2);
        edges.push_back(i * 2 + 1);
      }

      return edges;
    }
  } // namespace

  Grid::Grid(const std::string& name)
    : Object(name)
    , material_(
          std::make_shared<gfx::UniformMaterial>(color3(0.5f, 0.5f, 0.5f)))
  {
    // TODO: add size as an argument
    int size = 7;
    auto vertices = generateVertices(size);
    auto edges = generateEdges(size);

    edges_count_ = edges.size();

    glGenVertexArrays(1, &vao_id_);
    glGenBuffers(1, &vbo_id_);
    glGenBuffers(1, &ebo_id_);

    glBindVertexArray(vao_id_);

    // VBO
    glBindBuffer(GL_ARRAY_BUFFER, vbo_id_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(vector3),
                 vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vector3), nullptr);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, edges.size() * sizeof(unsigned int),
                 edges.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
  }

  Grid::~Grid()
  {
    glDeleteVertexArrays(1, &vao_id_);
    glDeleteBuffers(1, &vbo_id_);
    glDeleteBuffers(1, &ebo_id_);
  }

  void Grid::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
