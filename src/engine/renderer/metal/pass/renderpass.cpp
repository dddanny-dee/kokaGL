#include "renderpass.h"

Renderpass::Renderpass(NS::UInteger colorAttachment)
{
    descriptor = MTL::RenderPassDescriptor::alloc()->init();
    
    descriptor->colorAttachments()->object(colorAttachment)->setStoreAction(MTL::StoreActionStore);
    descriptor->colorAttachments()->object(colorAttachment)->setLoadAction(MTL::LoadActionClear);
    descriptor->colorAttachments()->object(colorAttachment)->setClearColor(MTL::ClearColor(0,0,0,0));
}

void Renderpass::SetColor(MTL::ClearColor color)
{
    descriptor->colorAttachments()->object(0)->setClearColor(color);
}

void Renderpass::SetDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad)
{
    descriptor->setDepthAttachment(rpdad);
}

void Renderpass::SetRenderTarget(NS::UInteger object, MTL::Texture* texture)
{
    descriptor->colorAttachments()->object(object)->setTexture(texture);
}

Renderpass::~Renderpass()
{
    descriptor->release();
}
