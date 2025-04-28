cmake_minimum_required(VERSION 3.21.2)
project(rendering-engine)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(SDL2 REQUIRED)

add_executable(${PROJECT_NAME}
  lib/math/color3.cc
  lib/math/matrix4.cc
  lib/math/quaternion.cc
  lib/math/vector3.cc

  lib/types/transform.cc

  src/core/engine.cc
  src/core/task-scheduler.cc

  src/gfx/material.cc
  src/gfx/shader.cc
  src/gfx/uniform-material.cc

  src/render/renderer.cc

  src/scene/camera.cc
  src/scene/const-visitor.cc
  src/scene/cube.cc
  src/scene/instance.cc
  src/scene/mesh.cc
  src/scene/scene.cc

  src/main.cc
)

include_directories(
  src/
  lib/
)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
  OpenGL::GL
  GLEW::glew
  SDL2::SDL2
)

target_compile_options(${PROJECT_NAME}
  PRIVATE
  -Wall -Wextra -Wold-style-cast -pedantic -std=c++20
)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(${PROJECT_NAME}
    PRIVATE
    -g -fsanitize=leak
  )

  target_link_options(${PROJECT_NAME}
    PRIVATE
    -fsanitize=leak
  )
endif()
