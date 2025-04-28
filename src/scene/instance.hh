#pragma once

#include <set>

#include <scene/const-visitor.hh>

namespace scene
{
  class Instance
  {
  public:
    virtual ~Instance();

    /// @brief Set the parent of this instance.
    virtual void set_parent(Instance* parent);

    /// @brief Get the parent of this instance.
    virtual Instance* get_parent();

    /// @brief Get all children of this instance.
    ///
    /// @return A set containing all children instances.
    virtual std::set<Instance*> get_children() const;

    virtual void accept(ConstVisitor& visitor) = 0;

  protected:
    Instance* parent_ = nullptr;
    std::set<Instance*> children_;
  };
} // namespace scene

#include <scene/instance.hxx>
