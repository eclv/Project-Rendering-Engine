#include <scene/object.hh>

namespace scene
{
  Object::Object(const std::string& name)
    : Instance(name)
  {}

  void Object::set_parent(Instance* parent)
  {
    Instance* cur = parent;
    Object* object = nullptr;

    while (cur && !(object = dynamic_cast<Object*>(cur)))
      cur = cur->get_parent();

    if (object)
      transform.set_parent(&object->transform);

    Instance::set_parent(parent);
  }
} // namespace scene
