#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

#include <core/engine.hh>
#include <core/input.hh>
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
        else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP)
        {
          if (event.key.keysym.sym >= 'a' && event.key.keysym.sym <= 'z')
            input.key_status[event.key.keysym.sym - 97] =
                event.key.state == SDL_PRESSED;
        }

        ImGui_ImplSDL2_ProcessEvent(&event);
      }

      return false;
    }

    void render()
    {
      Engine& engine = Engine::instance();

      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      scene::Camera* camera = engine.get_scene().current_camera;

      if (camera)
      {
        Renderer renderer(*camera);
        renderer(engine.get_scene());
      }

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
    should_exit_ = process_input();
    render();
  }
} // namespace core
