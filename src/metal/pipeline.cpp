#include "pipeline.h"

Pipeline::Pipeline(MTL::Device &device, MTL::Function *vs, MTL::Function *fs, MTL::PixelFormat pf, MTL::VertexDescriptor *vbld)
{
    rpds = MTL::RenderPipelineDescriptor::alloc()->init();

    rpds->colorAttachments()->object(0)->setPixelFormat(pf);

    rpds->setVertexDescriptor()

    rpds->setFragmentFunction(fragmentShader);
    rpds->setVertexFunction(vertexShader);

    device.newRenderPipelineState()
}

MTL::RenderPipelineState *Pipeline::Get()
{
    return rps;
}

Pipeline::~Pipeline()
{
    rps->release();
    rpds->release();
}
