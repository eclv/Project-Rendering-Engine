#include <scene/scene.hh>

namespace scene
{
  Scene::Scene()
    : Instance("Scene")
  {}

  void Scene::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
