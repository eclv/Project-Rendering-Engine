#pragma once

#include <vector>

#include <GL/glew.h>
#include <SDL2/SDL.h>

#include <render/renderer.hh>
#include <scene/camera.hh>
#include <scene/pretty-printer.hh>

namespace core
{
  struct Frame
  {
    GLuint fbo_id;
    GLuint texture_id;
    GLuint rbo_id;

    int width;
    int height;

    scene::Camera* camera;
  };

  class TaskScheduler
  {
    // Make it non-copyable.
    TaskScheduler(const TaskScheduler&) = delete;
    TaskScheduler& operator=(const TaskScheduler&) = delete;

  private:
    /// @brief Private constructor to enforce the Singleton pattern.
    TaskScheduler() = default;

  public:
    /// @brief Get access to the unique TaskScheduler instance.
    /// @return The unique `TaskScheduler` instance.
    static TaskScheduler& instance();

    /// @brief Execute all the scheduled tasks for the current frame
    ///        (e.g., input, update, render, etc.).
    void execute_tasks();

    Uint64 get_execution_time() const;
    bool get_should_exit() const;
    int add_frame(scene::Camera* camera);

  private:
    /// @brief Time (in milliseconds) taken to execute all tasks during
    ///        the last call to `execute_tasks()`.
    Uint64 execution_time_;

    /// @brief Flag indicating whether the engine should exit.
    ///        Set by one of the scheduled tasks (e.g., input).
    bool should_exit_;

    std::vector<Frame> frames_;

    scene::PrettyPrinter printer_;
  };
} // namespace core

#include <core/task-scheduler.hxx>
