cmake_minimum_required(VERSION 3.21.2)
project(rendering-engine)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(SDL2 REQUIRED)
find_package(glm REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cc
)

include_directories(
    src/
)

target_link_libraries(${PROJECT_NAME}
    OpenGL::GL
    GLEW::GLEW
    SDL2::SDL2
    glm::glm
)

target_compile_options(${PROJECT_NAME}
    PRIVATE
    -Wall -Wextra -Wold-style-cast -pedantic -std=c++20 -g -fsanitize=leak
)

target_link_options(${PROJECT_NAME}
    PRIVATE
    -g -fsanitize=leak
)
