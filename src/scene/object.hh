#pragma once

#include <scene/instance.hh>
#include <types/transform.hh>

namespace scene
{
  class Object : public Instance
  {
  public:
    Object(const std::string& name);

    void accept(Visitor& visitor) override = 0;

    void set_parent(Instance* parent) override;

    types::Transform transform;
  };
} // namespace scene
