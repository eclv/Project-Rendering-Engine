#include <core/engine.hh>

namespace core
{
  inline SDL_Window* Engine::get_window() const
  {
    return window_;
  }

  inline SDL_GLContext Engine::get_context() const
  {
    return context_;
  }
} // namespace core
