#ifndef METAL_DEPTHATTACHMENT_H
#define METAL_DEPTHATTACHMENT_H

#include "engine/renderer/metal/context/instance.h"
#include "engine/renderer/metal/resources/texture.h"

class DepthAttachment {
public:
    DepthAttachment(
        MTL::TextureUsage usage,
        MTL::StorageMode storageMode,
        MTL::PixelFormat depthFormat,
        NS::UInteger width,
        NS::UInteger height,
        MTL::Device& device
    );

    DepthAttachment(const DepthAttachment&) = delete;
    DepthAttachment operator=(const DepthAttachment&) = delete;
    DepthAttachment(DepthAttachment&&) = delete;
    DepthAttachment& operator=(DepthAttachment&&) = delete;
    ~DepthAttachment();

    MTL::Texture* DepthTexture();
    void Resize(NS::UInteger width, NS::UInteger height);

    MTL::RenderPassDepthAttachmentDescriptor* descriptor;
private:
    Texture texture;
};

#endif