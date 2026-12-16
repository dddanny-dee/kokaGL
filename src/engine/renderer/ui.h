#ifndef UI_H
#define UI_H

#include "imgui.h"
#include "imgui_impl_sdl3.h"

#include "window/window.h"

#include <fstream>

class DearUI {
public:
    DearUI(Window& window, std::filesystem::path fontPath);
    virtual ~DearUI();
protected:
    Window* window;
};

#if(__APPLE__)
    #include "imgui_impl_metal.h"
    #include "engine/renderer/metal/metalrenderer.h"

    class MetalRenderer;
    class DearUIMetal : public DearUI {
    public:
        DearUIMetal(Window& window, std::filesystem::path fontPath, MetalRenderer& renderer);
        void NewFrame();
        void Begin();
        void EndFrame();
        ImDrawData* DrawData();
        ~DearUIMetal();

        MTL::RenderPassDescriptor* rpd;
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