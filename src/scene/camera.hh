#pragma once

#include <math/matrix4.hh>
#include <scene/object.hh>
#include <types/transform.hh>

namespace scene
{
  class Camera : public Object
  {
  public:
    /// @brief Construct a camera with a given field of view (in degrees).
    ///
    /// @param field_of_view The vertical field of view (FOV), in degrees.
    Camera(float field_of_view);
    Camera(float field_of_view, Object* subject);

    /// @brief Compute the view transformation matrix.
    ///
    /// This matrix transforms world coordinates into the camera's local space.
    /// It is usually the inverse of the camera's transform.
    ///
    /// @return The view matrix.
    math::matrix4 compute_view() const;

    /// @brief Compute the projection transformation matrix.
    ///
    /// This matrix defines how 3D points are projected onto the 2D screen.
    /// Typically returns a perspective projection matrix based on the FOV.
    ///
    /// @return The projection matrix.
    math::matrix4 compute_projection(int width, int height) const;

    void accept(ConstVisitor& visitor) override;

    /// @brief Vertical field of view of the camera, in degrees.
    float field_of_view;

    Object* subject;
  };
} // namespace scene
