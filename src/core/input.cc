#include <SDL2/SDL.h>

#include <core/engine.hh>
#include <core/input.hh>

namespace core
{
  void Input::lock_mouse()
  {
    if (!mouse_locked)
    {
      SDL_GetMouseState(&x, &y);
      mouse_locked = true;
    }
    else
      SDL_SetRelativeMouseMode(SDL_TRUE);
  }

  void Input::unlock_mouse()
  {
    if (mouse_locked)
    {
      mouse_locked = false;
      SDL_SetRelativeMouseMode(SDL_FALSE);
      SDL_WarpMouseInWindow(engine.get_window(), x, y);
    }
  }

  Input input;
} // namespace core
