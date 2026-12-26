#ifndef UI_H
#define UI_H

#include "imgui.h"
#include "imgui_impl_sdl3.h"

#include "window/event.h"
#include "window/window.h"
#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include <fstream>

class DearUI {
public:
    void SetFont(std::filesystem::path path);
    virtual void NewFrame(Event& event) = 0;
    virtual void Begin(Window& window, Framepacer& framepacer, Scene& scene) = 0;
    virtual void EndFrame() = 0;
protected:
    DearUI();
    DearUI(const DearUI&) = delete;
    DearUI& operator=(DearUI&) = delete;
    virtual ~DearUI();

    // Helper bridges for friend to inheritance.
    SDL_Window* GetWindow(Window& window);
    // Helper bridges for friend to inheritance.
    SDL_Event* GetEvent(Event& event);
};

#if(__APPLE__)
    #include "imgui_impl_metal.h"
    #include "engine/renderer/metal/metalrenderer.h"

    class MetalRenderer;
    class DearUIMetal : public DearUI {
    public:
        DearUIMetal(Window& window, MetalRenderer& renderer);
        void NewFrame(Event& event) override;
        void Begin(Window& window, Framepacer& framepacer, Scene& scene) override;
        void EndFrame() override;
        ~DearUIMetal();
    private:
        MetalRenderer* renderer;
        MTL::CommandBuffer* cmdb = nullptr;
        MTL::RenderPassDescriptor* rpd = nullptr;
        MTL::RenderCommandEncoder* encoder = nullptr;
    };
#else
    #include "imgui_impl_opengl3.h"
    #include "engine/renderer/opengl/openglrenderer.h"
    class DearUIOpenGL {
        DearUIOpenGL(WindowOpenGL& window, OpenGLRenderer& renderer);
        void NewFrame(Event& event) override;
        void Begin(Window& window, Framepacer& framepacer, Scene& scene) override;
        void EndFrame() override;
        ~DearUIOpenGL();
    };
#endif

#endif