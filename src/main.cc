#include <iostream>

#include <core/engine.hh>

int main(void)
{
  if (!core::engine.initialize("3D Rendering Engine", 800, 600))
    return 1;

  core::engine.run();
  core::engine.shutdown();

  return 0;
}
