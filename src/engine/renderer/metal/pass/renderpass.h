#ifndef METAL_RENDERPASS_H
#define METAL_RENDERPASS_H

#include "engine/renderer/metal/context/instance.h"

class Renderpass {
public:
    Renderpass(MTL::ClearColor color, MTL::RenderPassDepthAttachmentDescriptor* rpdad);

    Renderpass(const Renderpass&) = delete;
    Renderpass& operator=(const Renderpass&) = delete;
    Renderpass(Renderpass&&) = delete;
    Renderpass& operator=(Renderpass&&) = delete;
    ~Renderpass();

    void SetColor(MTL::ClearColor color);
    void SetDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad);
    void SetRenderTarget(CA::MetalDrawable* drawable);
    
    MTL::RenderPassDescriptor* descriptor;
};

#endif