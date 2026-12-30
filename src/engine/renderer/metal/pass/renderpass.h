#ifndef METAL_RENDERPASS_H
#define METAL_RENDERPASS_H

#include "engine/renderer/metal/context/instance.h"

#include "engine/renderer/metal/resources/texture.h"

class Renderpass {
public:
    Renderpass(NS::UInteger colorAttachment, MTL::ClearColor color);
    
    Renderpass(const Renderpass&) = delete;
    Renderpass& operator=(const Renderpass&) = delete;
    Renderpass(Renderpass&&) = delete;
    Renderpass& operator=(Renderpass&&) = delete;
    ~Renderpass();

    void SetColor(MTL::ClearColor color);
    void SetDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad);
    void SetRenderTarget(NS::UInteger object, MTL::Texture* texture);
    
    MTL::RenderPassDescriptor* descriptor;
};

#endif