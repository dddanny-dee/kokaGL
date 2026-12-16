#ifndef METAL_RENDERPASS_H
#define METAL_RENDERPASS_H

#include "engine/renderer/metal/context/instance.h"

class Renderpass {
public:
    Renderpass(MTL::ClearColor color, MTL::RenderPassDepthAttachmentDescriptor* rpdad);
    void setColor(MTL::ClearColor color);
    void setDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad);
    void setRenderTarget(CA::MetalDrawable* drawable);
    ~Renderpass();

    MTL::RenderPassDescriptor* descriptor;
};

#endif