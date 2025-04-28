#include <GL/glew.h>

#include <core/engine.hh>
#include <core/task-scheduler.hh>
#include <render/renderer.hh>

using namespace render;

namespace core
{
  // TODO: Replace these anonymous functions with dedicated Task
  // implementations.
  namespace
  {
    bool process_input()
    {
      SDL_Event event;

      while (SDL_PollEvent(&event))
      {
        if (event.type == SDL_QUIT)
          return true;

        // TODO: Process the input.
      }

      return false;
    }

    void render()
    {
      Engine& engine = Engine::instance();

      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      Renderer renderer;
      renderer(engine.get_scene());

      SDL_GL_SwapWindow(engine.get_window());
    }
  } // namespace

  TaskScheduler& TaskScheduler::instance()
  {
    static TaskScheduler taskScheduler;

    return taskScheduler;
  }

  void TaskScheduler::execute_tasks()
  {
    Uint64 ticks = SDL_GetTicks64();

    should_exit_ = process_input();
    render();

    execution_time_ = SDL_GetTicks64() - ticks;
  }
} // namespace core
