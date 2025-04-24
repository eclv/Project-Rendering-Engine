#pragma once

#include <string>

#include <GL/glew.h>

namespace gfx
{
  class Shader
  {
  public:
    Shader(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~Shader();

    template <class T>
    void set_uniform(const std::string& name, const T& value) const;

    GLuint get_program_id() const;

  protected:
    GLuint program_id_;
  };
} // namespace gfx

#include <gfx/shader.hxx>
