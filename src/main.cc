#include <iostream>

#include <core/engine.hh>
#include <math/color3.hh>
#include <scene/factory.hh>

using namespace scene;

void init_scene(Scene& scene)
{
  Cube* cube = make_cube();
  cube->set_parent(&scene);

  Grid* grid = make_grid();
  grid->set_parent(&scene);

  Camera* camera = make_camera(70);
  camera->set_parent(&scene);
  camera->transform = types::Transform({3, 3, 3});
  camera->subject = cube;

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
