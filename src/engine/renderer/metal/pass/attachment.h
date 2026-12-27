#ifndef METAL_ATTACHMENT_H
#define METAL_ATTACHMENT_H

#include "engine/renderer/metal/context/instance.h"

#include "engine/renderer/metal/resources/texture.h"

class DepthAttachment : public Texture {
public:
    DepthAttachment(MTL::Device &device, MTL::PixelFormat depthFormat, NS::UInteger width, NS::UInteger height);

    void Resize(MTL::Device &device, NS::UInteger width, NS::UInteger height);

    DepthAttachment(const DepthAttachment&) = delete;
    DepthAttachment operator=(const DepthAttachment&) = delete;
    DepthAttachment(DepthAttachment&&) = delete;
    DepthAttachment& operator=(DepthAttachment&&) = delete;
    ~DepthAttachment();

    MTL::RenderPassDepthAttachmentDescriptor* descriptor;
    MTL::PixelFormat depthFormat;
};

#endif