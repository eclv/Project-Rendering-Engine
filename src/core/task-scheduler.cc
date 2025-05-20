#include <string>

#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

#include <core/engine.hh>
#include <core/input.hh>
#include <core/task-scheduler.hh>
#include <render/renderer.hh>
#include <scene/grid.hh>
#include <scene/pretty-printer.hh>
#include <core/update-visitor.hh>

using namespace render;

namespace core
{
  // TODO: Replace these anonymous functions with dedicated Task
  // implementations.
  namespace
  {
    bool process_input()
    {
      SDL_Event event;

      while (SDL_PollEvent(&event))
      {
        if (event.type == SDL_QUIT)
          return true;
        else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP)
        {
          if (event.key.keysym.sym >= 'a' && event.key.keysym.sym <= 'z')
            input.key_status[event.key.keysym.sym - 97] =
                event.key.state == SDL_PRESSED;
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN
                 || event.type == SDL_MOUSEBUTTONUP)
        {
          input.key_status[25 + event.button.button] =
              event.type == SDL_MOUSEBUTTONDOWN;
        }
        else if (event.type == SDL_MOUSEMOTION)
        {
          input.mouse_motion.x = event.motion.xrel;
          input.mouse_motion.y = event.motion.yrel;
        }

        ImGui_ImplSDL2_ProcessEvent(&event);
      }

      return false;
    }

    void update()
    {
      Engine& engine = Engine::instance();

      UpdateVisitor updateVisitor;
      updateVisitor(engine.get_scene());
    }

    void render(std::vector<Frame> frames, scene::PrettyPrinter& p)
    {
      Engine& engine = Engine::instance();
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      int w, h;
      SDL_GetWindowSize(engine.get_window(), &w, &h);

      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      float dt = core::input.get_delta_time();

      ImGui::SetNextWindowPos(ImVec2(0, h - 30), ImGuiCond_Always);
      ImGui::SetNextWindowSize(ImVec2(w, 30), ImGuiCond_Always);
      ImGui::Begin("Stats", nullptr,
                   ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize);
      // ImGui::Text(std::string("FPS ").data());
      ImGui::Text("FPS %f", 1.0f / dt);
      ImGui::End();

      int side = sqrt(frames.size());

      float width = static_cast<float>(w - 300)
          / static_cast<float>(frames.size() / side);
      float height = static_cast<float>(h - 30) / side;

      int index = 0;
      for (auto& frame : frames)
      {
        ImGui::SetNextWindowPos(
            ImVec2(300 + (index % side) * width, (index / side) * height),
            ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
        ImGui::Begin((std::string("Cam ") + std::to_string(++index)).data(),
                     nullptr, ImGuiWindowFlags_NoCollapse);
        ImGui::Button("Close");

        glBindFramebuffer(GL_FRAMEBUFFER, frame.fbo_id);

        const float window_width = ImGui::GetContentRegionAvail().x;
        const float window_height = ImGui::GetContentRegionAvail().y;

        glBindTexture(GL_TEXTURE_2D, frame.texture_id);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, window_width, window_height, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glBindRenderbuffer(GL_RENDERBUFFER, frame.rbo_id);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8,
                              window_width, window_height);

        GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE)
        {
          std::cerr << "Framebuffer not complete!" << std::endl;
          continue;
        }

        glViewport(0, 0, window_width, window_height);

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddImage(
            static_cast<intptr_t>(frame.texture_id), ImVec2(pos.x, pos.y),
            ImVec2(pos.x + window_width, pos.y + window_height), ImVec2(0, 1),
            ImVec2(1, 0));
        ImGui::End();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        scene::Camera* camera = frame.camera;
        if (camera)
        {
          Renderer renderer(*camera, window_width, window_height);
          renderer(engine.get_scene());
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
      }

      ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
      ImGui::SetNextWindowSize(ImVec2(300, h - 30), ImGuiCond_Always);
      p(engine.get_scene());

      ImGui::Render();
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

      SDL_GL_SwapWindow(engine.get_window());
    }
  } // namespace

  TaskScheduler& TaskScheduler::instance()
  {
    static TaskScheduler taskScheduler;

    return taskScheduler;
  }

  void TaskScheduler::execute_tasks()
  {
    should_exit_ = process_input();
    update();
    render(frames_, printer_);
  }

  int TaskScheduler::add_frame(scene::Camera* camera)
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

    frames_.push_back(frame);

    return frames_.size() - 1;
  }
} // namespace core
