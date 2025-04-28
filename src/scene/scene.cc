#include <scene/scene.hh>

namespace scene
{
  void Scene::accept(ConstVisitor& visitor)
  {
    visitor(*this);
  }
} // namespace scene
