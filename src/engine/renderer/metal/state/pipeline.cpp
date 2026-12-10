#include "pipeline.h"

Pipeline::Pipeline(MTL::Device& device, MTL::PixelFormat pf, MTL::PixelFormat dapf, MTL::VertexDescriptor* vd, MTL::Function* vert, MTL::Function* frag, NS::Error** error)
{
    MTL::RenderPipelineDescriptor* rpds = MTL::RenderPipelineDescriptor::alloc()->init();
    rpds->colorAttachments()->object(0)->setPixelFormat(pf);
    rpds->setDepthAttachmentPixelFormat(dapf);
    rpds->setVertexDescriptor(vd);
    rpds->setVertexFunction(vert);
    rpds->setFragmentFunction(frag);

    state = device.newRenderPipelineState(rpds, error);

    rpds->release();
}

Pipeline::~Pipeline()
{
    state->release();
}
