#include "renderpass.h"

Renderpass::Renderpass(MTL::ClearColor color)
{
    descriptor = MTL::RenderPassDescriptor::alloc()->init();
    descriptor->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
    descriptor->colorAttachments()->object(0)->setClearColor(color);
}

Renderpass::~Renderpass()
{
    descriptor->release();
}
