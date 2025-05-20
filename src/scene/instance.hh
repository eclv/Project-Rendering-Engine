#pragma once

#include <functional>
#include <set>
#include <string>

#include <scene/visitor.hh>

namespace scene
{
  class Instance
  {
  public:
    Instance(const std::string& name);
    virtual ~Instance();

    virtual void set_parent(Instance* parent);

    virtual Instance* get_parent();

    virtual std::set<Instance*> get_children() const;

    virtual void accept(Visitor& visitor) = 0;

    std::string name;

  protected:
    Instance* parent_ = nullptr;
    std::set<Instance*> children_;
  };
} // namespace scene

#include <scene/instance.hxx>
