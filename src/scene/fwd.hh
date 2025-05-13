/// @file fwd.hh
/// @brief Forward declarations for scene module classes.
///
/// This header provides forward declarations of all core classes in the `scene`
/// namespace. It is intended to reduce coupling and improve compile times by
/// avoiding full header inclusions when only pointers or references are used.
///
/// Include this header when you only need to reference types (e.g.,
/// `scene::Camera*`) without requiring the full class definitions.
///
/// @note When you need to use the actual class members or constructors,
///       include the corresponding full header instead.

namespace scene
{
  class Camera;
  class Cube;
  class DirectionalLight;
  class Grid;
  class Instance;
  class Light;
  class Mesh;
  class Object;
  class Scene;
} // namespace scene
