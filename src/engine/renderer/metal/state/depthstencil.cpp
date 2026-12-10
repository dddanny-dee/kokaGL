#include "depthstencil.h"

DepthStencil::DepthStencil(MTL::Device& device)
{
    auto dsd = MTL::DepthStencilDescriptor::alloc()->init();
    dsd->setDepthCompareFunction(MTL::CompareFunction::CompareFunctionLess);
    dsd->setDepthWriteEnabled(true);
    
    state = device.newDepthStencilState(dsd);
}

DepthStencil::~DepthStencil()
{
    state->release();
}