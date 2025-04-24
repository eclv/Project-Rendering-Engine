#include <gfx/shader.hh>

namespace gfx
{
  inline GLuint Shader::get_program_id() const
  {
    return program_id_;
  }
} // namespace gfx
