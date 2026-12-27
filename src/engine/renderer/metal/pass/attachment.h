#ifndef METAL_ATTACHMENT_H
#define METAL_ATTACHMENT_H

#include "engine/renderer/metal/context/instance.h"

class Attachment {
public:
    Attachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format);

    Attachment(const Attachment&) = delete;
    Attachment& operator=(const Attachment&) = delete;
    Attachment(Attachment&&) = delete;
    Attachment& operator=(Attachment&&) = delete;
    virtual ~Attachment();

    MTL::Texture* texture;
};

class DepthAttachment : public Attachment {
public:
    DepthAttachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format);

    DepthAttachment(const DepthAttachment&) = delete;
    DepthAttachment operator=(const DepthAttachment&) = delete;
    DepthAttachment(DepthAttachment&&) = delete;
    DepthAttachment& operator=(DepthAttachment&&) = delete;
    ~DepthAttachment();

    MTL::RenderPassDepthAttachmentDescriptor* descriptor;
};

#endif