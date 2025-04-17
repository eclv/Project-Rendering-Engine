#include <scene/instance.hh>

namespace scene
{
  inline Instance* Instance::get_parent()
  {
    return parent_;
  }

  inline std::set<Instance*> Instance::get_children() const
  {
    return children_;
  }
} // namespace scene
