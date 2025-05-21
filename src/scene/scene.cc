#include <scene/scene.hh>

#include <GL/glew.h>

namespace scene
{
  Scene::Scene()
    : Instance("Scene")
  {}

  int Scene::add_frame(Camera* camera)
  {
    Frame frame;
    frame.width = 700;
    frame.height = 500;
    frame.camera = camera;

    glGenFramebuffers(1, &frame.fbo_id);
    glBindFramebuffer(GL_FRAMEBUFFER, frame.fbo_id);

    glGenTextures(1, &frame.texture_id);
    glBindTexture(GL_TEXTURE_2D, frame.texture_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, frame.width, frame.height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           frame.texture_id, 0);

    glGenRenderbuffers(1, &frame.rbo_id);
    glBindRenderbuffer(GL_RENDERBUFFER, frame.rbo_id);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, frame.width,
                          frame.height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                              GL_RENDERBUFFER, frame.rbo_id);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
      std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!\n";

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    frames.push_back(frame);

    return frames.size() - 1;
  }

  void Scene::accept(Visitor& visitor) { visitor(*this); }
} // namespace scene
