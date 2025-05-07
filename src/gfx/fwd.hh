/// @file fwd.hh
/// @brief Forward declarations for gfx module classes.
///
/// This header provides forward declarations of all core classes in the `gfx`
/// namespace. It is intended to reduce coupling and improve compile times by
/// avoiding full header inclusions when only pointers or references are used.
///
/// Include this header when you only need to reference types (e.g.,
/// `gfx::Material*`) without requiring the full class definitions.
///
/// @note When you need to use the actual class members or constructors,
///       include the corresponding full header instead.

namespace gfx
{
  class Material;
  class Shader;
  class UniformMaterial;
  class GridMaterial;
} // namespace gfx
