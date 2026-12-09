#ifndef METAL_RENDERPASS_H
#define METAL_RENDERPASS_H

#include "engine/renderer/metal/context/instance.h"

class Renderpass {
public:
    Renderpass(MTL::ClearColor color);
    ~Renderpass();

    MTL::RenderPassDescriptor* descriptor;
};

#endif