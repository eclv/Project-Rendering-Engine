#include <scene/factory.hh>

namespace scene
{
  inline Camera* make_camera(int field_of_view)
  {
    return new Camera(field_of_view);
  }
} // namespace scene
