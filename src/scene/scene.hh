#pragma once

#include <memory>
#include <set>
#include <vector>

#include <GL/glew.h>

#include <scene/camera.hh>
#include <scene/directional-light.hh>
#include <scene/instance.hh>
#include <scene/pretty-printer.hh>

namespace scene
{
  struct Frame
  {
    GLuint fbo_id;
    GLuint texture_id;
    GLuint rbo_id;

    int width;
    int height;

    Camera* camera;
  };

  /// @brief Represents the root of a scene graph.
  ///
  /// A Scene acts as the container for all top-level instances and is
  /// responsible for rendering them from the perspective of a camera. It cannot
  /// have a parent and should be the root node in the hierarchy.
  class Scene : public Instance
  {
  public:
    Scene();

    void accept(Visitor& visitor) override;

    /// @brief Override the parent-setting behavior to prevent attaching a
    /// parent.
    ///
    /// A Scene must always be the root of the scene graph and cannot be a child
    /// of any other instance. This override enforces that constraint.
    ///
    /// @param instance Ignored. Will not be used.
    void set_parent(Instance* instance) override;

    void set_current_camera(Camera* camera);
    const Camera* get_current_camera() const;
    int add_frame(Camera* camera);

    std::vector<DirectionalLight*> directionalLights;

    /// @brief The camera used to render the scene.
    Camera* current_camera = nullptr;

    int current_frame;
    std::vector<Frame> frames;
    PrettyPrinter p;
  };
} // namespace scene

#include <scene/scene.hxx>
