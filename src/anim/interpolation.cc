#include <anim/interpolation.hh>

#include <math/quaternion.hh>
#include <algorithm>

using namespace math;

namespace anim
{
  Interpolation::Interpolation(const math::matrix4 mat_start,
                               const math::matrix4 mat_end, float duration)
    : mat_start(mat_start)
    , mat_end(mat_end)
    , duration_(duration)
    , current_(0)
  {}

  math::matrix4 Interpolation::Update(float dt)
  {
    current_ = std::clamp(current_+ dt, 0.0f , duration_);
    float t = current_ / duration_;
    quaternion q = quaternion::RotationMatrixtoQuaternion(mat_start);
    quaternion q1 = quaternion::RotationMatrixtoQuaternion(mat_end);
    q = q.slerp(q1, t);
    math:matrix4 res = q.toRotationMatrix();
    //faire sur la position
    vector3 pos1 (mat_start[0][3], mat_start[1][3], mat_start[2][3]);
    vector3 pos2 (mat_end[0][3], mat_end[1][3], mat_end[2][3]);
    vector3 res_pos = pos1 * (1- t) + pos2 * t;
    res[0][3] = res_pos.x;
    res[1][3] = res_pos.y;
    res[2][3] = res_pos.z;
    return res;
  }

  math::matrix4 Interpolation::Reset()
  {
    current_ = 0;
    return mat_start;
  }

} // namespace anim
