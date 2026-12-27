#include "attachment.h"

DepthAttachment::DepthAttachment(MTL::Device &device, MTL::PixelFormat depthFormat, NS::UInteger width, NS::UInteger height)
: Texture(device, depthFormat, width, height)
{
    this->depthFormat = depthFormat;
    descriptor = MTL::RenderPassDepthAttachmentDescriptor::alloc()->init();

    descriptor->setClearDepth(1.f);
    descriptor->setLoadAction(MTL::LoadActionClear);
    descriptor->setStoreAction(MTL::StoreActionDontCare);
    descriptor->setTexture(texture);
}

void DepthAttachment::Resize()
{
    descriptor->setTexture(texture);
}

DepthAttachment::~DepthAttachment()
{
    descriptor->release();
}
