#include <iostream>

#include <core/engine.hh>
#include <scene/camera.hh>

using namespace scene;

void init_scene(Scene& scene)
{
  Camera* camera = new Camera(70);

  camera->set_parent(&scene);
  scene.set_current_camera(camera);
}

int main(void)
{
  if (!core::engine.initialize("3D Rendering Engine", 800, 600, init_scene))
    return 1;

  core::engine.run();
  core::engine.shutdown();

  return 0;
}
