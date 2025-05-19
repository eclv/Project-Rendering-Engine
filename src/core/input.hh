#pragma once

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
    };

    float get_delta_time() const;
    bool get_key(KeyCode key) const;

    int key_status[26] = {};
    float delta_time = 0.0f;
  };

  extern Input input;
} // namespace core

#include <core/input.hxx>
