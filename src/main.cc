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

void init_scene(Scene& scene, int id)
{
  auto red = std::make_shared<gfx::PhongMaterial>(color3(0.7f, 0.2f, 0.2f));
  auto yellow = std::make_shared<gfx::PhongMaterial>(color3(0.7f, 0.6f, 0.2f));
  auto orange = std::make_shared<gfx::PhongMaterial>(color3(0.8f, 0.45f, 0.1f));
  auto blue = std::make_shared<gfx::PhongMaterial>(color3(0.2f, 0.3f, 0.8f));
  auto black = std::make_shared<gfx::PhongMaterial>(color3(0.1f, 0.1f, 0.1f));

  auto neon = std::make_shared<gfx::UniformMaterial>(color3(1, 1, 1));
  auto emerald = std::make_shared<gfx::PhongMaterial>(color3(0.1f, 1.0f, 0.1f));
  emerald->diffuse_ = 0;
  emerald->ambient_ = color3(1, 0, 0);

  auto brown = std::make_shared<gfx::UniformMaterial>(
      color3(82.0f / 255.0f, 42.0f / 255.0f, 0.0f / 255.0f));

  auto violet = std::make_shared<gfx::PhongMaterial>(
      color3(100.0f / 255.0f, 0.0f / 255.0f, 255.0f / 255.0f));
  violet->ambient_ = color3();

  auto pink = std::make_shared<gfx::UniformMaterial>(
      color3(255.0f / 255.0f, 192.0f / 255.0f, 203.0f / 255.0f));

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
  camera1->enable_input = true;
  camera1->set_parent(&scene);

  scene.add_frame(camera1);

  if (id == 0)
  {
    Mesh* blue1 = new Cube("BlueCube");
    blue1->transform =
        types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    blue1->material = blue;
    blue1->set_parent(&scene);
  }
  else if (id == 1 || id == 2 || id == 3)
  {
    Mesh* red1 = new Cube("RedCube");
    red1->transform = types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    red1->material = red;
    red1->set_parent(&scene);

    Mesh* white1 = new Cube("WhiteCube");
    white1->transform =
        types::Transform(matrix4::translate(vector3(1, 0.5f, 0)));
    white1->set_parent(red1);
  }
  else if (id == 4)
  {
    Mesh* red1 = new Cube("RedCube");
    red1->transform = types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    red1->material = red;
    red1->set_parent(&scene);

    Mesh* white1 = new Cube("WhiteCube");
    white1->transform =
        types::Transform(matrix4::translate(vector3(1, 0.5f, 0)));
    white1->set_parent(red1);

    Mesh* blue1 = new Cube("BlueCube");
    blue1->transform =
        types::Transform(matrix4::translate(vector3(1, 1.5f, 0)));
    blue1->material = blue;
    blue1->set_parent(white1);
  }
  else if (id == 5)
  {
    Mesh* blue1 = new Cube("BlueCube");
    blue1->transform =
        types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    blue1->material = blue;
    blue1->set_parent(&scene);

    Mesh* red1 = new Cube("RedCube");
    red1->transform =
        types::Transform(matrix4::translate(vector3(0, 1.6f, 0)));
    red1->material = red;
    red1->set_parent(blue1);

    // camera1->subject = blue1;
  }
  else if (id == 6)
  {
    Mesh* suzanne = new Mesh("Suzanne", "suzanne.obj");
    suzanne->transform =
        types::Transform(matrix4::translate(vector3(-1.1f, 0.5f, 1.1f)));
    suzanne->material = red;
    suzanne->set_parent(&scene);

    Mesh* torus = new Mesh("Torus", "torus.obj");
    torus->transform =
        types::Transform(matrix4::translate(vector3(1.1f, 0.5f, -1.1f)));
    torus->material = blue;
    torus->set_parent(&scene);

    auto brown2 = std::make_shared<gfx::PhongMaterial>(
      color3(82.0f / 255.0f, 42.0f / 255.0f, 0.0f / 255.0f));

    Mesh* cylinder1 = new Mesh("Cylinder", "cylinder.obj");
    cylinder1->transform =
        types::Transform(matrix4::translate(vector3(-0.4f, 0.0f, -0.4f)));
    cylinder1->size = vector3(0.5f, 2, 0.5f);
    cylinder1->material = brown2;
    cylinder1->set_parent(&scene);

    emerald->ambient_ = math::color3(0.3f, 0.3f, 0.3f);

    Mesh* cone1 = new Mesh("Cone", "cone.obj");
    cone1->transform =
        types::Transform(matrix4::translate(vector3(-0.4f, 1.5f, -0.4f)));
    cone1->size = vector3(0.5f, 1, 0.5f);
    cone1->material = emerald;
    cone1->set_parent(cylinder1);

    Mesh* cone2 = new Mesh("Cone2", "cone.obj");
    cone2->transform =
        types::Transform(matrix4::translate(vector3(-0.4f, 1.0f, -0.4f)));
    cone2->material = emerald;
    cone2->set_parent(cylinder1);
  }
  else if (id == 7)
  {
    Mesh* emerald1 = new Mesh("Emerald", "sphere.obj");
    emerald1->transform =
        types::Transform(matrix4::translate(vector3(-1.2f, 2, 1.2f)));
    emerald1->material = emerald;
    emerald1->set_parent(&scene);

    Mesh* white1 = new Mesh("Neon", "sphere.obj");
    white1->transform = types::Transform(matrix4::translate(vector3(0, 2, 0)));
    white1->material = neon;
    white1->set_parent(&scene);

    Mesh* white2 = new Mesh("Neon2", "sphere.obj");
    white2->transform =
        types::Transform(matrix4::translate(vector3(-0.1f, 3.6f, 0.1f)));
    white2->material = neon;
    white2->set_parent(&scene);

    Mesh* yellow1 = new Mesh("Yellow", "sphere.obj");
    yellow1->transform =
        types::Transform(matrix4::translate(vector3(1.2f, 2, -1.2f)));
    yellow1->material = yellow;
    yellow1->set_parent(&scene);

    Mesh* brown1 = new Mesh("Brown", "sphere.obj");
    brown1->transform =
        types::Transform(matrix4::translate(vector3(-1.2f, 0.5f, 1.2f)));
    brown1->material = brown;
    brown1->set_parent(&scene);

    Mesh* violet1 = new Mesh("Violet", "sphere.obj");
    violet1->transform =
        types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    violet1->material = violet;
    violet1->set_parent(&scene);

    Mesh* pink1 = new Mesh("Pink", "sphere.obj");
    pink1->transform =
        types::Transform(matrix4::translate(vector3(1.2f, 0.5f, -1.2f)));
    pink1->material = pink;
    pink1->set_parent(&scene);
  }
  else if (id == 8)
  {
    Mesh* red1 = new Cube("RedCube");
    red1->transform = types::Transform(matrix4::translate(vector3(0, 0.5f, 0)));
    red1->material = red;
    red1->set_parent(&scene);

    Mesh* white1 = new Cube("WhiteCube");
    white1->transform =
        types::Transform(matrix4::translate(vector3(1, 0.5f, 0)));
    white1->set_parent(red1);

    Mesh* blue1 = new Cube("BlueCube");
    blue1->transform =
        types::Transform(matrix4::translate(vector3(1, 1.5f, 0)));
    blue1->material = blue;
    blue1->set_parent(white1);

    Camera* camera2 = make_camera("Cam2", 70);
    camera2->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera2->set_parent(red1);

    Camera* camera3 = make_camera("Cam3", 70);
    camera3->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera3->set_parent(white1);

    Camera* camera4 = make_camera("Cam4", 70);
    camera4->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera4->set_parent(blue1);

    scene.add_frame(camera2);
    scene.add_frame(camera3);
    scene.add_frame(camera4);
  }
  // else if (id == 2)
  // {
  //   Mesh* red1 = new Cube("RedCube");
  //   red1->transform = types::Transform(matrix4::translate(vector3(0, 0.5f,
  //   0))); red1->material = red; red1->set_parent(&scene);

  //   Mesh* white1 = new Cube("WhiteCube");
  //   white1->transform =
  //       types::Transform(matrix4::translate(vector3(1, 0.5f, 0)));
  //   white1->set_parent(red1);
  // }
  else if (id == 9)
  {
    Mesh* red1 = new Cube("RedCube");
    red1->transform = types::Transform(matrix4::translate(vector3(1, 0.5f, 0)));
    red1->material = red;
    red1->set_parent(&scene);

    Camera* camera2 = make_camera("Cam2", 70);
    camera2->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera2->enable_input = true;
    camera2->set_parent(&scene);

    Camera* camera3 = make_camera("Cam3", 70);
    camera3->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera3->enable_input = true;
    camera3->set_parent(&scene);

    Camera* camera4 = make_camera("Cam3", 70);
    camera4->transform = types::Transform(vector3(2, 2, 2), vector3());
    camera4->enable_input = true;
    camera4->set_parent(&scene);

    scene.add_frame(camera2);
    scene.add_frame(camera3);
    scene.add_frame(camera4);
  }

  // std::vector<Mesh*> parts;

  // for (int i = 0; i < 3; i++)
  // {
  //   for (int j = 0; j < 3; j++)
  //   {
  //     for (int k = 0; k < 3; k++)
  //     {
  //       Mesh* blackCube = new Cube(std::string("BlackCube")
  //                                  + std::to_string(i * 9 + j * 3 + k));
  //       blackCube->transform = types::Transform(matrix4::translate(
  //           vector3((i - 1) * 0.3f, (j - 1) * 0.3f, (k - 1) * 0.3f)));
  //       blackCube->material = black;
  //       blackCube->size = vector3(0.29f, 0.29f, 0.29f);
  //       blackCube->set_parent(&scene);

  //       parts.push_back(blackCube);
  //     }
  //   }
  // }

  // for (auto part : parts)
  //   if (part != parts[13])
  //     part->set_parent(parts[13]);

  // for (int i = 0; i < 3; i++)
  // {
  //   for (int j = 0; j < 3; j++)
  //   {
  //     Mesh* redFace =
  //         new Cube(std::string("RedFace") + std::to_string(i * 9 + j * 3));
  //     redFace->transform = types::Transform(
  //         matrix4::translate(vector3((i - 1) * 0.3f, (j - 1) * 0.3f,
  //         0.31f)));
  //     redFace->material = red;
  //     redFace->size = vector3(0.28f, 0.28f, 0.28f);
  //     redFace->set_parent(parts[i * 9 + j * 3]);
  //     parts[12]->name = "RedCenter";
  //   }
  // }

  // for (int i = 0; i < 3; i++)
  // {
  //   for (int k = 0; k < 3; k++)
  //   {
  //     Mesh* redFace =
  //         new Cube(std::string("Yellow") + std::to_string(i * 9 + 3 + k));
  //     redFace->transform = types::Transform(
  //         matrix4::translate(vector3((i - 1) * 0.3f,  0.31f, (k - 1) *
  //         0.3f)));
  //     redFace->material = yellow;
  //     redFace->size = vector3(0.28f, 0.28f, 0.28f);
  //     redFace->set_parent(parts[i * 9 + 3 + k]);
  //     parts[13]->name = "YellowCenter";
  //   }
  // }

  // parts[13]->transform += vector3(0, 0.45f, 0);

  // Cube* c2 = make_cube("WhiteCube");
  // c2->transform = types::Transform(matrix4::translate(vector3(-1, 0, 0)));
  // // c2->material = blue;
  // c2->set_parent(c1);

  // Mesh* c3 = new Mesh("Sphere", "sphere.obj");
  // c3->transform = types::Transform(matrix4::translate(vector3(-1, 1, 0)));
  // // c3->material = red;
  // c3->size = vector3(1, 1, 1);
  // c3->set_parent(c2);
}

int main(void)
{
  if (!core::engine.initialize("3D Rendering Engine", 1280, 960, init_scene, 9))
    return 1;

  core::engine.run();
  core::engine.shutdown();

  return 0;
}
