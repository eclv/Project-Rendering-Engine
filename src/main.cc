#include <iostream>

#include <core/engine.hh>
#include <math/color3.hh>
#include <scene/factory.hh>
#include <scene/directional-light.hh>

using namespace scene;

void init_scene(Scene& scene)
{
  

  Cube* cube = make_cube();
  cube->set_parent(&scene);

  DirectionalLight* dir = new DirectionalLight();
  dir->color = math::color3(1.0f, 1.0f, 0.9f);
  dir->set_parent(&scene);

  scene.directionalLights.push_back(dir);

  // Cube* floor = make_cube();
  // floor->set_parent(&scene);

  Grid* grid = make_grid();
  grid->set_parent(&scene);

  Camera* camera = make_camera(70);
  camera->set_parent(&scene);
  camera->transform = types::Transform({1, 1, 3});
  // camera->subject = cube;

  scene.set_current_camera(camera);
}

int main(void)
{
  if (!core::engine.initialize("3D Rendering Engine", 1000, 800, init_scene))
    return 1;

  core::engine.run();
  core::engine.shutdown();

  return 0;
}
