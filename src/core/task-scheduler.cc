#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

#include <core/engine.hh>
#include <core/task-scheduler.hh>
#include <render/renderer.hh>
#include <scene/grid.hh>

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

        ImGui_ImplSDL2_ProcessEvent(&event);

        // TODO: Process the input.
      }

      return false;
    }

    void render(Renderer& renderer)
    {
      Engine& engine = Engine::instance();

      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      renderer(engine.get_scene());

      ImGui::Render();
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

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
    render(renderer_);

    execution_time_ = SDL_GetTicks64() - ticks;
  }
} // namespace core
