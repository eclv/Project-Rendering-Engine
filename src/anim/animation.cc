#include <anim/animation.hh>
#include <core/input.hh>

using namespace anim;

namespace anim
{
  Animation::Animation(float duration, bool start,
                       std::list<std::tuple<int, math::matrix4>> event)
    : duration(duration)
    , start(start)
    , interpolation(Interpolation(math::matrix4(), math::matrix4(), -1))
    , event(event) {

    };
  void Animation::Start()
  {
    if (start == true)
    {
      return;
    }
    pos_matrix4 = 1;
    start = true;
    time = 0.0f;
  }

  math::matrix4 Animation::Update()
  {
    
    float frame = core::input.get_delta_time();
    time += frame;
    auto step_now = std::next(event.begin(), pos_matrix4 - 1);
    auto next_step = std::next(event.begin(), pos_matrix4);

    float tmp = std::get<0>(*next_step);
    if (time >=  tmp)
    {
        
      step_now = next_step;
      pos_matrix4++;

      // time >= duration
      if (pos_matrix4 >= event.size())
      {
        start = false;
        interpolation.duration_ = -1;
        auto mat1 = std::get<1>(*step_now);
        return mat1;
      }
      else
      {
        next_step = std::next(event.begin(), pos_matrix4);
        time = 0;
        auto mat1 = std::get<1>(*step_now);
        auto mat2 = std::get<1>(*next_step);
        auto duration = std::get<0>(*next_step);
        interpolation = Interpolation(mat1, mat2, duration);
      }
    }
    if (interpolation.duration_ == -1)
    {
        time = 0;
        auto mat1 = std::get<1>(*step_now);
        auto mat2 = std::get<1>(*next_step);
        auto duration = std::get<0>(*next_step);
        interpolation = Interpolation(mat1, mat2, duration);
    }
    auto res = interpolation.Update(frame);
    return res;
  }

  math::matrix4 Animation::Set_time(float t)
  {
    if (t == 0)
    {
      return std::get<1>(*event.begin());
    }
    bool end = true;
    math::matrix4 back_mat;
    math::matrix4 now_mat;
    float durate;
    for(auto it = event.begin(); it != event.end(); it++)
    {
      durate = std::get<0>(*it);
      if (t - std::get<0>(*it) <= 0)
      {
        now_mat = std::get<1>(*it);
        end = false;
        break;
      }
      t -= std::get<0>(*it);
      back_mat = std::get<1>(*it);
    }

    if (end)
    {
      return back_mat;
    }
    else
    {
      interpolation = Interpolation(back_mat, now_mat, durate);
      return interpolation.Update(t);
    }
  }

} // namespace name
