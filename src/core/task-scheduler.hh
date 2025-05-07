#pragma once

#include <SDL2/SDL.h>

#include <render/renderer.hh>

namespace core
{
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

  private:
    /// @brief Time (in milliseconds) taken to execute all tasks during
    ///        the last call to `execute_tasks()`.
    Uint64 execution_time_;

    /// @brief Flag indicating whether the engine should exit.
    ///        Set by one of the scheduled tasks (e.g., input).
    bool should_exit_;

    render::Renderer renderer_;
  };
} // namespace core

#include <core/task-scheduler.hxx>
