#pragma once

#include <math/vector3.hh>

namespace core
{
  class Input
  {
  public:
    enum KeyCode
    {
      A,
      B,
      C,
      D,
      E,
      F,
      G,
      H,
      I,
      J,
      K,
      L,
      M,
      N,
      O,
      P,
      Q,
      R,
      S,
      T,
      U,
      V,
      W,
      X,
      Y,
      Z,
      Mouse0,
      Mouse2,
      Mouse1,
    };

    math::vector3 get_mouse_motion() const;
    
    float get_delta_time() const;
    bool get_key(KeyCode key) const;
    void lock_mouse();
    void unlock_mouse();

    int x = 0;
    int y = 0;
    math::vector3 mouse_motion;
    bool mouse_locked = false;
    int key_status[32] = {};
    float delta_time = 0.0f;
  };

  extern Input input;
} // namespace core

#include <core/input.hxx>
