#pragma once

#include <string>

#include <GL/glew.h>

#include <math/color3.hh>
#include <math/matrix4.hh>
#include <math/vector3.hh>

namespace gfx
{
  class Shader
  {
  public:
    Shader(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~Shader();

    void set_uniform(const std::string& name, const math::matrix4& value) const;
    void set_uniform(const std::string& name, const math::color3& value) const;
    void set_uniform(const std::string& name, const math::vector3& value) const;
    void set_uniform(const std::string& name, const int value) const;

    GLuint get_program_id() const;

  protected:
    GLuint program_id_;
  };
} // namespace gfx

#include <gfx/shader.hxx>
