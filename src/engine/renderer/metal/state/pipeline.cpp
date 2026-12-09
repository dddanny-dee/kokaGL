#include "pipeline.h"

Pipeline::Pipeline(MTL::Device& device, MTL::PixelFormat pf, MTL::VertexDescriptor* vd, MTL::Function* vs, MTL::Function* fs, NS::Error** error)
{
    MTL::RenderPipelineDescriptor* rpds = MTL::RenderPipelineDescriptor::alloc()->init();
    rpds->colorAttachments()->object(0)->setPixelFormat(pf);
    rpds->setVertexDescriptor(vd);
    rpds->setVertexFunction(vs);
    rpds->setFragmentFunction(fs);
    
    state = device.newRenderPipelineState(rpds, error);

    rpds->release();
}

Pipeline::~Pipeline()
{
    state->release();
}
