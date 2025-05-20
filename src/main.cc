#include <iostream>

#include <imgui.h>

#include <core/engine.hh>
#include <core/task-scheduler.hh>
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

  Mesh* c1 = new Cube("RedCube");
  c1->transform = types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
  // c1->material = red;
  c1->size = vector3(1, 2, 1);
  c1->set_parent(&scene);

  Cube* c2 = make_cube("WhiteCube");
  c2->transform = types::Transform(matrix4::translate(vector3(-1, 0, 0)));
  // c2->material = blue;
  c2->set_parent(c1);

  Mesh* c3 = new Mesh("Sphere", "sphere.obj");
  c3->transform = types::Transform(matrix4::translate(vector3(-1, 1, 0)));
  // c3->material = red;
  c3->size = vector3(1, 1, 1);
  c3->set_parent(c2);

  DirectionalLight* dir = new DirectionalLight("DirectionnalLight");
  dir->direction = vector3(-0.2f, 1.0f, 0.5f);
  dir->color = math::color3(1.0f, 1.0f, 0.9f);
  dir->set_parent(&scene);
  scene.directionalLights.push_back(dir);

  Grid* grid = make_grid("Grid");
  grid->transform = types::Transform(matrix4::translate(vector3(0, 0, 0)));
  grid->set_parent(&scene);

  Camera* camera1 = make_camera("Cam1", 70);
  camera1->transform = types::Transform(vector3(2, 2, 2), vector3());
  // camera1->subject = grid;
  camera1->enable_input = true;
  camera1->set_parent(&scene);

  Camera* camera2 = make_camera("Cam2", 70);
  camera2->transform = types::Transform(vector3(0, 1, 3), vector3());
  camera2->set_parent(c1);

  Camera* camera3 = make_camera("Cam3", 70);
  camera3->transform = types::Transform(vector3(0, 1, 3), vector3());
  camera3->set_parent(c2);

  Camera* camera4 = make_camera("Cam4", 70);
  camera4->transform = types::Transform(vector3(0, 1, 3), vector3());
  camera4->set_parent(c3);

  core::TaskScheduler& task = core::TaskScheduler::instance();

  task.add_frame(camera1);
  task.add_frame(camera2);
  task.add_frame(camera3);
  task.add_frame(camera4);
}

int main(void)
{
  if (!core::engine.initialize("3D Rendering Engine", 1280, 960, init_scene))
    return 1;

  core::engine.run();
  core::engine.shutdown();

  return 0;
}
