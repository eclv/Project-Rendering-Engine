#pragma once

#include <SDL2/SDL.h>

#include <scene/scene.hh>

namespace core
{
  using SceneInitializer = void (*)(scene::Scene&, int);

  class Engine
  {
    // Make it non-copyable.
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

  private:
    /// The constructor is private so we can implement the Singleton design
    /// pattern.
    Engine() = default;

  public:
    /// @brief Access to the unique engine instance.
    /// @return The unique `Engine` instance.
    static Engine& instance();

    /// @brief Initialize SDL, create the window and load the scene.
    /// @param title
    /// @param width
    /// @param height
    /// @return `true` if the engine was successfully initialized.
    bool initialize(const char* title, int width, int height,
                    SceneInitializer init, int count);

    /// @brief Start the main loop of the engine.
    void run();

    /// @brief Destroy the window, the scene and quit SDL.
    void shutdown();

    SDL_Window* get_window() const;
    SDL_GLContext get_context() const;
    scene::Scene& get_scene();

    int current_scene;
    int scene_count;

    /// @brief Frame cap duration in milliseconds (e.g., 16 for ~60 FPS).
    Uint64 frame_time_;

  private:
    /// @brief The SDL window and OpenGL context.
    SDL_Window* window_;
    SDL_GLContext context_;

    // TODO: Support multiple scenes by replacing this scene with a list and
    // handling scene switching.
    /// @brief The scene to render.
    std::vector<scene::Scene*> scenes_;
  };

  extern Engine& engine;
} // namespace core

#include <core/engine.hxx>
