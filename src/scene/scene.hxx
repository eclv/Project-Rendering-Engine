#include <scene/scene.hh>

namespace scene
{
  inline void Scene::set_parent(Instance*)
  {
    std::cerr << "Cannot set the parent of a scene\n";
  }

  inline void Scene::set_current_camera(Camera* camera)
  {
    current_camera_ = camera;
  }

  inline const Camera* Scene::get_current_camera() const
  {
    return current_camera_;
  }
} // namespace scene
