#ifndef UI_H
#define UI_H

#include "imgui.h"
#include "imgui_impl_sdl3.h"

#include "window/window.h"
#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include <fstream>

class DearUI {
public:
    DearUI(const DearUI&) = delete;
    DearUI& operator=(DearUI&) = delete;
protected:
    DearUI(Window& window);
    virtual ~DearUI();

    std::filesystem::path fontPath = "assets/fonts/Fredoka.ttf";
    Window& window;
};

#if(__APPLE__)
    #include "imgui_impl_metal.h"
    #include "engine/renderer/metal/metalrenderer.h"

    class MetalRenderer;
    class DearUIMetal : public DearUI {
    public:
        DearUIMetal(Window& window, MetalRenderer& renderer);

        void NewFrame();
        void Begin(Framepacer& framepacer, Scene& scene);
        void EndFrame();
        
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
        void NewFrame();
        void Begin();
        void EndFrame();
        ~DearUIOpenGL();
    };
#endif

#endif