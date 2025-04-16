#include <iostream>
#include <stdexcept>

#include <GL/glew.h>

#include <core/engine.hh>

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
      glDepthFunc(GL_LESS);

      glEnable(GL_CULL_FACE);
      glCullFace(GL_BACK);
    }
  } // namespace

  Engine& Engine::instance()
  {
    static Engine engine;

    return engine;
  }

  bool Engine::initialize(const char* title, int width, int height)
  {
    try
    {
      init_sdl();

      window_ = SDL_CreateWindow(title, 0, 0, width, height, SDL_WINDOW_OPENGL);
      if (!window_)
        throw std::runtime_error(SDL_GetError());

      context_ = SDL_GL_CreateContext(window_);
      if (!context_)
        throw std::runtime_error(SDL_GetError());

      init_gl();

      frame_time_ = 16;

      // TODO: Setup the scene.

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
    while (true)
    {
      Uint64 ticks = SDL_GetTicks64();

      // TODO: Use a class for managing the tasks to execute (input, update,
      // render, etc).
      SDL_Event event;
      while (SDL_PollEvent(&event))
      {
        if (event.type == SDL_QUIT)
          return;
      }

      Uint64 execution_time = SDL_GetTicks64() - ticks;
      Uint64 remaining_time;
      if (!__builtin_usubl_overflow(frame_time_, execution_time,
                                    &remaining_time))
        SDL_Delay(remaining_time);
    }
  }

  void Engine::shutdown()
  {
    if (window_)
      SDL_DestroyWindow(window_);

    if (context_)
      SDL_GL_DeleteContext(context_);

    SDL_Quit();
  }

  Engine& engine = Engine::instance();
} // namespace core
