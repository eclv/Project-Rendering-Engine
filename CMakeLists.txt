cmake_minimum_required(VERSION 3.21.2)
project(rendering-engine)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(SDL2 REQUIRED)

add_library(imgui SHARED
  imgui/backends/imgui_impl_sdl2.cpp
  imgui/backends/imgui_impl_opengl3.cpp

  imgui/imgui_widgets.cpp
  imgui/imgui_tables.cpp
  imgui/imgui_draw.cpp
  imgui/imgui_demo.cpp
  imgui/imgui.cpp
)

target_include_directories(imgui PRIVATE
  imgui/
)

add_executable(${PROJECT_NAME}
  lib/math/color3.cc
  lib/math/matrix4.cc
  lib/math/vector3.cc
  lib/math/quaternion.cc

  lib/types/transform.cc

  src/anim/interpolation.cc
  src/anim/animation.cc

  src/core/engine.cc
  src/core/input.cc
  src/core/task-scheduler.cc
  src/core/update-visitor.cc

  src/editor/properties.cc

  src/gfx/material.cc
  src/gfx/phong-material.cc
  src/gfx/shader.cc
  src/gfx/uniform-material.cc

  src/render/renderer.cc

  src/scene/camera.cc
  src/scene/cube.cc
  src/scene/directional-light.cc
  src/scene/grid.cc
  src/scene/instance.cc
  src/scene/light.cc
  src/scene/mesh.cc
  src/scene/object.cc
  src/scene/pretty-printer.cc
  src/scene/scene.cc
  src/scene/visitor.cc

  src/main.cc
)

target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE
  imgui/backends/
  imgui/
)

target_include_directories(${PROJECT_NAME} PRIVATE
  src/
  lib/
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  OpenGL::GL
  GLEW::glew
  SDL2::SDL2
  imgui
)

target_compile_options(${PROJECT_NAME} PRIVATE
  -Wall -Wextra -Wold-style-cast -pedantic -std=c++20
)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(${PROJECT_NAME} PRIVATE
    -g -fsanitize=leak
  )

  target_link_options(${PROJECT_NAME} PRIVATE
    -fsanitize=leak
  )
endif()
