#include <iostream>

#include <gfx/shader.hh>
#include <math/color3.hh>
#include <math/matrix4.hh>
#include <types/transform.hh>

using namespace math;
using namespace types;

namespace gfx
{
  namespace
  {
    void check_shader(GLuint shader)
    {
      int success;
      char infoLog[512] = {};
      glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
      if (!success)
      {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);

        if (*infoLog)
          std::cerr << "Shader compilation failed:\n" << infoLog << "\n";
      }
    }

    void check_program(GLuint program)
    {
      int success;
      char infoLog[512] = {};
      glGetProgramiv(program, GL_COMPILE_STATUS, &success);
      if (!success)
      {
        glGetProgramInfoLog(program, 512, NULL, infoLog);

        if (*infoLog)
          std::cerr << "Program linking failed:\n" << infoLog << "\n";
      }
    }
  } // namespace

  Shader::Shader(const char* vertexShaderSource,
                 const char* fragmentShaderSource)
  {
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    check_shader(vertexShader);

    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    check_shader(fragmentShader);

    program_id_ = glCreateProgram();

    glAttachShader(program_id_, vertexShader);
    glAttachShader(program_id_, fragmentShader);
    glLinkProgram(program_id_);
    check_program(program_id_);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
  }

  Shader::~Shader() { glDeleteProgram(program_id_); }

  void Shader::set_uniform(const std::string& name,
                           const matrix4& transform) const
  {
    auto location = glGetUniformLocation(program_id_, name.data());
    glUniformMatrix4fv(location, 1, GL_FALSE, transform.data());
  }

  void Shader::set_uniform(const std::string& name, const color3& color) const
  {
    auto location = glGetUniformLocation(program_id_, name.data());
    glUniform3fv(location, 1, color.data());
  }

  void Shader::set_uniform(const std::string& name, const vector3& vector) const
  {
    auto location = glGetUniformLocation(program_id_, name.data());
    glUniform3fv(location, 1, vector.data());
  }

  void Shader::set_uniform(const std::string& name, int value) const
  {
    auto location = glGetUniformLocation(program_id_, name.data());
    glUniform1i(location, value);
  }
} // namespace gfx
