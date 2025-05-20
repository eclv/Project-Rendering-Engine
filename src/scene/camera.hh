#pragma once

#include <math/matrix4.hh>
#include <scene/object.hh>

namespace scene
{
  class Camera : public Object
  {
  public:
    Camera(float field_of_view);
    Camera(float field_of_view, Object* subject);

    math::matrix4 compute_view() const;
    math::matrix4 compute_projection(int width, int height) const;

    void accept(Visitor& visitor) override;

    float field_of_view;
    bool enable_input;

    Object* subject;
  };
} // namespace scene
