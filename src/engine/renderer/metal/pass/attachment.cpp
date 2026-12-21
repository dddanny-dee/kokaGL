#include "attachment.h"

Attachment::Attachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format)
{
    auto dad = MTL::TextureDescriptor::alloc()->init();
    dad->setWidth(width);
    dad->setHeight(height);
    dad->setPixelFormat(format);
    dad->setStorageMode(MTL::StorageMode::StorageModePrivate);
    dad->setUsage(MTL::TextureUsageRenderTarget);
    texture = device.newTexture(dad);
    dad->release();
}

Attachment::~Attachment()
{
    texture->release();
}

DepthAttachment::DepthAttachment(MTL::Device &device, NS::UInteger width, NS::UInteger height, MTL::PixelFormat format)
: Attachment(device, width, height, format)
{
    descriptor = MTL::RenderPassDepthAttachmentDescriptor::alloc()->init();
    descriptor->setClearDepth(1.f);
    descriptor->setLoadAction(MTL::LoadActionClear);
    descriptor->setStoreAction(MTL::StoreActionDontCare);
    descriptor->setTexture(texture);
}

DepthAttachment::~DepthAttachment()
{
    descriptor->release();
}
