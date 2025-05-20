#include <iostream>

#include <core/engine.hh>
#include <gfx/phong-material.hh>
#include <math/color3.hh>
#include <scene/directional-light.hh>
#include <scene/factory.hh>
#include <types/transform.hh>

using namespace math;
using namespace scene;

void init_scene(Scene& scene)
{
  auto red = std::make_shared<gfx::PhongMaterial>(color3(0.7f, 0.2f, 0.2f));
  auto blue = std::make_shared<gfx::UniformMaterial>(color3(0.2f, 0.5f, 0.8f));

  Mesh* c1 = new Cube();
  c1->transform = types::Transform(matrix4::translate(vector3(0, 0, 0)));
  c1->material = red;
  c1->set_parent(&scene);

  Cube* c2 = make_cube();
  c2->transform = types::Transform(matrix4::translate(vector3(-1, 0, 0)));
  c2->set_parent(c1);

  Mesh* c3 = new Mesh("suzanne.obj");
  c3->transform = types::Transform(matrix4::translate(vector3(-1, 1, 0)));
  c3->material = red;
  c3->set_parent(c2);

  DirectionalLight* dir = new DirectionalLight();
  dir->color = math::color3(1.0f, 1.0f, 0.9f);
  dir->set_parent(&scene);
  scene.directionalLights.push_back(dir);

  Grid* grid = make_grid();
  grid->transform = types::Transform(matrix4::translate(vector3(0, 0, 0)));
  grid->set_parent(&scene);

  Camera* camera = make_camera(70);
  camera->transform = types::Transform(matrix4::translate(vector3(2, 2, 2))
                                       * matrix4::rotate(45 * M_PI / 180.0f, vector3(0, 1, 0))
                                      * matrix4::rotate(-45 * M_PI / 180.0f, vector3(1, 0, 0)));
  camera->subject = grid;
  camera->set_parent(c1);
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
