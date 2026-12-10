#include "renderpass.h"

Renderpass::Renderpass(MTL::ClearColor color)
{
    descriptor = MTL::RenderPassDescriptor::alloc()->init();
    descriptor->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
}

void Renderpass::setColor(MTL::ClearColor color)
{
    descriptor->colorAttachments()->object(0)->setClearColor(color);
}

void Renderpass::setDepthAttatchment(MTL::RenderPassDepthAttachmentDescriptor* rpdad)
{
    descriptor->setDepthAttachment(rpdad);
}

Renderpass::~Renderpass()
{
    descriptor->release();
}
