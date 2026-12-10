#ifndef METAL_ATTACHMENT_H
#define METAL_ATTACHMENT_H

#include "engine/renderer/metal/context/instance.h"

class Attachment {
public:
    Attachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format);
    virtual ~Attachment();

    MTL::Texture* texture;
};

class DepthAttachment : public Attachment {
public:
    DepthAttachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format);
    ~DepthAttachment();
    MTL::RenderPassDepthAttachmentDescriptor* descriptor;
};

#endif