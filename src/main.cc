#include <iostream>

#include <core/engine.hh>
#include <gfx/phong-material.hh>
#include <math/color3.hh>
#include <scene/directional-light.hh>
#include <scene/factory.hh>

using namespace math;
using namespace scene;

void init_scene(Scene& scene)
{
  auto red = std::make_shared<gfx::PhongMaterial>(color3(0.7f, 0.2f, 0.2f));
  Cube* c1 = make_cube();
  c1->transform = matrix4::identity();
  c1->material = red;
  c1->set_parent(&scene);

  // Cube* c2 = make_cube();
  // c2->transform.position = vector3(0, 1, 1);
  // c2->set_parent(&scene);

  DirectionalLight* dir = new DirectionalLight();
  dir->color = math::color3(1.0f, 1.0f, 0.9f);
  dir->set_parent(&scene);
  scene.directionalLights.push_back(dir);

  Grid* grid = make_grid();
  grid->transform = matrix4::identity();
  grid->set_parent(&scene);

  Camera* camera = make_camera(70);
  camera->set_parent(&scene);
  camera->transform = matrix4::lookAt(vector3(2, 2, 2), vector3());
  camera->subject = grid;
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
