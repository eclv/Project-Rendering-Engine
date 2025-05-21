#include <iostream>
#include <memory>
#include <stdexcept>

#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

#include <core/engine.hh>
#include <core/input.hh>
#include <core/task-scheduler.hh>
#include <scene/camera.hh>

namespace core
{
  namespace
  {
    void init_sdl()
    {
      if (SDL_Init(SDL_INIT_VIDEO))
        throw std::runtime_error(SDL_GetError());

      SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                          SDL_GL_CONTEXT_PROFILE_CORE);
      SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
      SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

      SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
      SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);

      SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
      SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
      SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
      SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
    }

    void init_gl()
    {
      if (glewInit() != GLEW_OK)
        throw std::runtime_error("Failed to initialize glew");

      glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

      glEnable(GL_DEPTH_TEST);
      glDepthFunc(GL_LEQUAL);

      glEnable(GL_CULL_FACE);
      glCullFace(GL_BACK);
    }

    void setup_imgui_style()
    {
      ImGuiStyle& style = ImGui::GetStyle();
      ImVec4* colors = style.Colors;

      colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
      colors[ImGuiCol_TextDisabled] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_WindowBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_ChildBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_PopupBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_Border] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
      colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
      colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
      colors[ImGuiCol_FrameBgHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_FrameBgActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_TitleBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_TitleBgActive] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_MenuBarBg] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
      colors[ImGuiCol_ScrollbarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_ScrollbarGrabHovered] =
          ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_CheckMark] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_SliderGrabActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_Button] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
      colors[ImGuiCol_ButtonHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_ButtonActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_Header] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_HeaderHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_HeaderActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_Separator] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
      colors[ImGuiCol_SeparatorHovered] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
      colors[ImGuiCol_SeparatorActive] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
      colors[ImGuiCol_ResizeGrip] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_ResizeGripActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_Tab] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_TabHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_TabActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_TabUnfocused] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_PlotLines] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_PlotHistogram] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_PlotHistogramHovered] =
          ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_TextSelectedBg] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
      colors[ImGuiCol_DragDropTarget] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_NavHighlight] = ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_NavWindowingHighlight] =
          ImVec4(0.86f, 0.93f, 0.89f, 1.00f);
      colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
      colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);

      style.WindowRounding = 0.0f;
      style.FrameRounding = 0.0f;
      style.GrabRounding = 0.0f;
      style.ScrollbarRounding = 0.0f;
      style.TabRounding = 0.0f;
    }

    void int_imgui(SDL_Window* window, SDL_GLContext context)
    {
      IMGUI_CHECKVERSION();
      ImGui::CreateContext();
      ImGuiIO& io = ImGui::GetIO();
      io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
      io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

      setup_imgui_style();

      ImGui_ImplSDL2_InitForOpenGL(window, context);
      ImGui_ImplOpenGL3_Init();
    }
  } // namespace

  Engine& Engine::instance()
  {
    static Engine engine;

    return engine;
  }

  bool Engine::initialize(const char* title, int width, int height,
                          SceneInitializer init, int count)
  {
    try
    {
      init_sdl();

      window_ = SDL_CreateWindow(title, 0, 0, width, height,
                                 SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
                                     | SDL_WINDOW_UTILITY);
      if (!window_)
        throw std::runtime_error(SDL_GetError());

      context_ = SDL_GL_CreateContext(window_);
      if (!context_)
        throw std::runtime_error(SDL_GetError());

      init_gl();

      int_imgui(window_, context_);

      frame_time_ = 16;
      SDL_GL_SetSwapInterval(0);

      // TODO: Use argc and argv to create the scene.
      for (int i = 0; i < count; i++)
      {
        scene::Scene* scene = new scene::Scene();
        init(*scene, i);
        scenes_.push_back(scene);
      }

      current_scene = 0;
      scene_count = count;

      return true;
    }
    catch (const std::exception& e)
    {
      std::cerr << e.what() << '\n';

      return false;
    }
  }

  void Engine::run()
  {
    TaskScheduler& taskScheduler = TaskScheduler::instance();

    while (true)
    {
      Uint64 ticks = SDL_GetTicks64();

      taskScheduler.execute_tasks();
      if (taskScheduler.get_should_exit())
        break;

      Uint64 execution_time = SDL_GetTicks64() - ticks;
      Uint64 remaining_time;
      if (!__builtin_usubl_overflow(frame_time_, execution_time,
                                    &remaining_time))
      {
        execution_time += remaining_time;
        SDL_Delay(remaining_time);
      }

      input.delta_time = static_cast<float>(execution_time) / 1000.0f;
    }
  }

  void Engine::shutdown()
  {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    if (window_)
      SDL_DestroyWindow(window_);

    if (context_)
      SDL_GL_DeleteContext(context_);

    SDL_Quit();
  }

  Engine& engine = Engine::instance();
} // namespace core
