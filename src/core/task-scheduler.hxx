#include <core/task-scheduler.hh>

namespace core
{
  inline Uint64 TaskScheduler::get_execution_time() const
  {
    return execution_time_;
  }

  inline bool TaskScheduler::get_should_exit() const
  {
    return should_exit_;
  }
} // namespace core
