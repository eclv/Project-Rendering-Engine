#include <scene/scene.hh>

namespace scene
{
  void Scene::accept(Visitor& visitor)
  {
    visitor(*this);
  }
} // namespace scene
