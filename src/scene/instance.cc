#include <algorithm>

#include <scene/instance.hh>

namespace scene
{
  Instance::Instance(const std::string& name)
    : name(name)
  {}

  Instance::~Instance()
  {
    for (auto instance : children_)
      delete instance;
  }

  void Instance::set_parent(Instance* instance)
  {
    if (parent_)
      parent_->children_.erase(this);

    parent_ = instance;

    if (parent_)
      parent_->children_.emplace(this);
  }
} // namespace scene
