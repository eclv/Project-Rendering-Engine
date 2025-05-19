#include <core/input.hh>

namespace core
{
  inline float Input::get_delta_time() const { return delta_time; }
  inline bool Input::get_key(Input::KeyCode key) const
  {
    return key_status[key];
  }
} // namespace core
