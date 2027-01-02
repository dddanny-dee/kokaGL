#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H


#include "engine/scene/scene.h"
#include "window/window.h"
#include "engine/runtime/framepacer.h"
#include "renderer/ui.h"
#include "metal-backend/src/metalrenderer.h"
#include "window/event.h"

#include "src/formats/uniforms.hpp"

#include <vector>
#include <array>

class RenderInterface {
public:
    RenderInterface(
        Scene& scene,
        WindowMetal& window,
        Framepacer& framepacer,
        DearUIMetal& ui,
        MetalRenderer& renderer
    );
    void AllocateDrawable();
    void UpdateUniforms();
    void Draw();
private:
    Scene* scene;
    WindowMetal* window;
    Framepacer* framepacer;
    DearUIMetal* ui;
    MetalRenderer* renderer;

    ProgressR::Uniform::Camera cameraUniform;
    ProgressR::Uniform::Window windowUniform;
    std::array<ProgressR::Uniform::Light,4> lights;

    std::vector<std::vector<DrawableHandles>> handles;
};

#endif