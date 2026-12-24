#include "pipeline.h"

Pipeline::Pipeline(
    MTL::Device& device,
    MTL::PixelFormat cpf,
    MTL::PixelFormat dpf,
    MTL::VertexDescriptor* vd,
    MTL::Function* vert,
    MTL::Function* frag,
    NS::Error** error
)
{
    MTL::RenderPipelineDescriptor* rpds = MTL::RenderPipelineDescriptor::alloc()->init();
    rpds->colorAttachments()->object(0)->setPixelFormat(cpf);
    rpds->setDepthAttachmentPixelFormat(dpf);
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
