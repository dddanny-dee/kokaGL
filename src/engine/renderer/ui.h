#ifndef UI_H
#define UI_H

#include "imgui.h"
#include "imgui_impl_sdl3.h"

#include "window/window.h"

class DearUI {
public:
    DearUI() = default;
    virtual void NewFrame() = 0;
    virtual void Draw() = 0;
    ~DearUI() = default;
protected:
    Window* window = nullptr;
};

#if(__APPLE__)
#include "imgui_impl_metal.h"
#include "engine/renderer/metal/metalrenderer.h"
class DearUIMetal : public DearUI {
public:
    DearUIMetal(Window& window, MetalInstance& instance);
    void NewFrame();
    void Draw();
    ~DearUIMetal();
};
#elif
// OpenGl here
#endif

#endif