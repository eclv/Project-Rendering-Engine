#pragma once

#include <scene/camera.hh>

namespace scene
{
  Camera* make_camera(int field_of_view);
} // namespace scene

#include <scene/factory.hxx>
