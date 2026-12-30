#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "formats/uniforms.hpp"

#include "engine/scene/scene.h"
#include "engine/runtime/framepacer.h"
#include "window/window.h"

#include <vector>

class RenderInterface {
public:
    RenderInterface(const Scene& scene);

    void Update(const Framepacer& framepacer, const Window& window);
private:
    ProgressR::Uniform::Window windowUniforms;
    ProgressR::Uniform::Camera cameraUniforms;
};

#endif