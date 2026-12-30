#include "depthattachment.h"

DepthAttachment::DepthAttachment(
    MTL::TextureUsage usage,
    MTL::StorageMode storageMode,
    MTL::PixelFormat depthFormat,
    NS::UInteger width,
    NS::UInteger height,
    MTL::Device &device
) : texture(
    usage,
    storageMode,
    depthFormat,
    width,
    height,
    device
)
{
    descriptor = MTL::RenderPassDepthAttachmentDescriptor::alloc()->init();

    switch (storageMode) {
        case MTL::StorageMode::StorageModeMemoryless: 
            descriptor->setStoreAction(MTL::StoreActionDontCare); 
            break;
        case MTL::StorageMode::StorageModePrivate:
            descriptor->setStoreAction(MTL::StoreActionStore);
            break;
        default:
            throw std::runtime_error("Shared storage modes on depth attatchments are not allowed on iOS");
    }
    descriptor->setTexture(texture.texture);
    descriptor->setClearDepth(1.f);
    descriptor->setLoadAction(MTL::LoadActionClear);
}

MTL::Texture *DepthAttachment::DepthTexture()
{
    if (texture.texture->storageMode() != MTL::StorageModePrivate) throw std::runtime_error("Tried to return a memoryless texture");
    return texture.texture;
}

void DepthAttachment::Resize(NS::UInteger width, NS::UInteger height)
{
    texture.Resize(width, height);
    descriptor->setTexture(texture.texture);
}

DepthAttachment::~DepthAttachment()
{
    descriptor->release();
}
