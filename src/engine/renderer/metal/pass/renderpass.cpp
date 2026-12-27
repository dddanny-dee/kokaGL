#include "renderpass.h"

Renderpass::Renderpass(MTL::ClearColor color, MTL::RenderPassDepthAttachmentDescriptor* rpdad)
{
    descriptor = MTL::RenderPassDescriptor::alloc()->init();
    descriptor->colorAttachments()->object(0)->setStoreAction(MTL::StoreActionStore);
    descriptor->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
    descriptor->colorAttachments()->object(0)->setClearColor(color);
    descriptor->setDepthAttachment(rpdad);
}

void Renderpass::SetColor(MTL::ClearColor color)
{
    descriptor->colorAttachments()->object(0)->setClearColor(color);
}

void Renderpass::SetDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad)
{
    descriptor->setDepthAttachment(rpdad);
}

void Renderpass::SetRenderTarget(CA::MetalDrawable *drawable)
{
    descriptor->colorAttachments()->object(0)->setTexture(drawable->texture());
}

Renderpass::~Renderpass()
{
    descriptor->release();
}
